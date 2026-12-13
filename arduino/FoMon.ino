#include <IRremote.hpp>
#include <LiquidCrystal.h>


// pins
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int trigPin = 7;
const int echoPin = 8;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 6;
const int ldrPin = A0;
const int irPin = A1;
const int buzzerPin = A2;

// remote buttons
const uint16_t btnPlay = 0x40; // Play and pause
const uint16_t btnZero = 0x16; // 0 = Stop alarm
const uint16_t btnOne = 0x0C;  // 1 = Reset timer to 0

// settings
unsigned long maxTime = 60;
int maxDist = 70;

// live values
int dist = 999;
int lightVal = 0;
unsigned long timerSec = 0;
unsigned long awaySec = 0;
bool seated = false;
bool running = true;
bool muted = false;
uint16_t lastIr = 0;
String statusText = "IDLE";

// millis timers
unsigned long lastRead = 0;
unsigned long lastTick = 0;
unsigned long lastBlink = 0;
unsigned long lastUpdate = 0;
bool blinkOn = false;

String incomingText = "";

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.begin(16, 2);
  lcd.print("FoMon starting..");

  IrReceiver.begin(irPin, DISABLE_LED_FEEDBACK);
}

void loop() {
  unsigned long now = millis();

  checkSerial();
  checkRemote();

  // read sensors every 250ms
  if (now - lastRead >= 250) {
    lastRead = now;
    dist = getDistance();
    lightVal = analogRead(ldrPin);
    seated = (dist > 2 && dist < maxDist);
  }

  // count focus seconds every 1s
  if (now - lastTick >= 1000) {
    lastTick = now;
    updateTimer();
  }

  // update LED and buzzer every 400ms
  if (now - lastBlink >= 400) {
    lastBlink = now;
    blinkOn = !blinkOn;
    updateOutputs();
  }

  // update LCD and send data to Node red every 500ms
  if (now - lastUpdate >= 500) {
    lastUpdate = now;
    updateLcd();
    sendData();
  }
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long echoTime = pulseIn(echoPin, HIGH, 25000);
  if (echoTime == 0) {
    return 999;
  }
  return (int)(echoTime * 0.0343 / 2);
}

void checkRemote() {
  if (IrReceiver.decode()) {
    bool isRepeat = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;
    if (!isRepeat) {
      uint16_t code = IrReceiver.decodedIRData.command;
      if (code != 0) {
        lastIr = code;
        if (code == btnPlay) {
          running = !running; // Play = Start / Stop
        } else if (code == btnZero) {
          muted = true; // 0 = Stop alarm
        } else if (code == btnOne) {
          timerSec = 0; // 1 = Reset timer
          muted = false;
          running = true;
        }
      }
    }
    IrReceiver.resume();
  }
}

void updateTimer() {
  if (!running) {
    statusText = "PAUSED";
    return;
  }

  if (seated) {
    timerSec++;
    awaySec = 0;
  } else {
    awaySec++;
    // reset timer if away from desk for 15 seconds
    if (awaySec >= 15) {
      timerSec = 0;
      muted = false;
    }
  }

  if (!seated && timerSec == 0) {
    statusText = "IDLE";
  } else if (timerSec >= maxTime) {
    statusText = "ALARM";
  } else if (maxTime > 15 && timerSec >= maxTime - 15) {
    statusText = "WARN";
  } else {
    statusText = "FOCUS";
  }
}

void setLed(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}

void updateOutputs() {
  if (statusText == "PAUSED") {
    setLed(120, 0, 120); // purple = paused/stopped
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "IDLE") {
    setLed(0, 0, 120); // blue
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "FOCUS") {
    setLed(0, 255, 0); // green
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "WARN") {
    setLed(255, 160, 0); // yellow
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "ALARM") {
    if (blinkOn) {
      setLed(255, 0, 0);
      digitalWrite(buzzerPin, muted ? LOW : HIGH);
    } else {
      setLed(0, 0, 0);
      digitalWrite(buzzerPin, LOW);
    }
  }
}

void printTime(unsigned long totalSec) {
  int mins = totalSec / 60;
  int secs = totalSec % 60;
  if (mins < 10)
    lcd.print("0");
  lcd.print(mins);
  lcd.print(":");
  if (secs < 10)
    lcd.print("0");
  lcd.print(secs);
}

void updateLcd() {
  lcd.setCursor(0, 0);
  lcd.print(statusText);
  if (muted)
    lcd.print(" M");
  lcd.print(" D:");
  if (dist == 999) {
    lcd.print("---");
  } else {
    lcd.print(dist);
    lcd.print("cm");
  }
  lcd.print("      ");

  lcd.setCursor(0, 1);
  lcd.print("T:");
  printTime(timerSec);
  lcd.print("/");
  printTime(maxTime);
  lcd.print("   ");
}

void sendData() {
  Serial.print("DIST:");
  Serial.print(dist);
  Serial.print(",LDR:");
  Serial.print(lightVal);
  Serial.print(",SEC:");
  Serial.print(timerSec);
  Serial.print(",LIMIT:");
  Serial.print(maxTime);
  Serial.print(",STATE:");
  Serial.print(statusText);
  Serial.print(",MUTE:");
  Serial.print(muted ? 1 : 0);
  Serial.print(",IR:");
  Serial.println(lastIr, HEX);

  lastIr = 0;
}

void checkSerial() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      incomingText.trim();
      handleCommand(incomingText);
      incomingText = "";
    } else if (c != '\r') {
      incomingText += c;
    }
  }
}

void handleCommand(String cmd) {
  int colon = cmd.indexOf(':');
  if (colon == -1)
    return;

  String name = cmd.substring(0, colon);
  int val = cmd.substring(colon + 1).toInt();

  if (name == "RUN") {
    running = (val == 1);
  } else if (name == "MUTE") {
    muted = (val == 1);
  } else if (name == "RESET" && val == 1) {
    timerSec = 0;
    muted = false;
    running = true;
  } else if (name == "LIMIT" && val >= 10 && val <= 14400) {
    maxTime = val;
  } else if (name == "DISTMAX" && val >= 15 && val <= 200) {
    maxDist = val;
  }
}