#include <IRremote.hpp>
#include <LiquidCrystal.h>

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
const uint16_t btnPlay = 0x40; // play
const uint16_t btnZero = 0x16; // 0
const uint16_t btnOne = 0x0C;  // 1

// settings
unsigned long maxTime = 60;
int maxDist = 70;

// live values
int dist = 999;
int lightVal = 0;
unsigned long timerSec = 0;
bool seated = false;
bool running = true;
bool muted = false;
uint16_t lastIr = 0;
String statusText = "IDLE";

// timers
unsigned long lastRead = 0;
unsigned long lastTick = 0;
unsigned long lastBlink = 0;
unsigned long lastUpdate = 0;
unsigned long lastSend = 0;
bool blinkOn = false;

String incomingText = "";

void setup() {
  Serial.begin(115200);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.begin(16, 2);
  lcd.print("FoMon starting..");

  IrReceiver.begin(irPin, DISABLE_LED_FEEDBACK);
  setLed(0, 0, 255);
}

void loop() {
  unsigned long now = millis();

  checkSerial();
  checkRemote();

  if (now - lastRead >= 120) {
    lastRead = now;
    dist = getDistance();
    lightVal = analogRead(ldrPin);
    bool wasSeated = seated;
    seated = (dist > 2 && dist < maxDist);

    if (seated != wasSeated) {
      updateState();
      updateOutputs();
      updateLcd();
      sendData();
    }
  }

  if (now - lastTick >= 1000) {
    lastTick = now;
    updateTimer();
    updateOutputs();
    updateLcd();
    sendData();
  }

  if (now - lastBlink >= 400) {
    lastBlink = now;
    blinkOn = !blinkOn;
    if (statusText == "ALARM") {
      updateOutputs();
    }
  }

  // refresh LCD every 250ms
  if (now - lastUpdate >= 250) {
    lastUpdate = now;
    updateLcd();
  }

  if (now - lastSend >= 200) {
    lastSend = now;
    sendData();
  }
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long echoTime = pulseIn(echoPin, HIGH, 12000);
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
          running = !running;
        } else if (code == btnZero) {
          muted = true;
        } else if (code == btnOne) {
          timerSec = 0;
          muted = false;
          running = true;
        }
        updateState();
        updateOutputs();
        updateLcd();
        sendData();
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
  }

  updateState();
}

void updateState() {
  if (!running) {
    statusText = "PAUSED";
  } else if (!seated) {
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
  if (statusText == "IDLE") {
    setLed(0, 0, 255);
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "FOCUS") {
    setLed(0, 255, 0);
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "WARN") {
    setLed(225, 255, 0);
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "PAUSED") {
    setLed(100, 0, 150);
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "ALARM") {
    if (muted) {
      setLed(255, 0, 0);
      digitalWrite(buzzerPin, LOW);
    } else if (blinkOn) {
      setLed(255, 0, 0);
      digitalWrite(buzzerPin, HIGH);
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
  // top row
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

  // bottom row
  lcd.setCursor(0, 1);
  lcd.print("T:");
  printTime(timerSec);
  lcd.print("|");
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

  updateState();
  updateOutputs();
  updateLcd();
  sendData();
}