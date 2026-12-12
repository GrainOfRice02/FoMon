#include <LiquidCrystal.h>

// pins
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int trigPin = 7;
const int echoPin = 8;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 6;
const int ldrPin = A0;
const int buzzerPin = A2;

// settings
unsigned long maxTime = 60; // 60s for testing
int maxDist = 70;           // closer than 70cm = sitting at desk

// live values
int dist = 999;
int lightVal = 0;
unsigned long timerSec = 0;
unsigned long awaySec = 0;
bool seated = false;
String statusText = "IDLE";

// non-blocking timers
unsigned long lastRead = 0;
unsigned long lastTick = 0;
unsigned long lastBlink = 0;
unsigned long lastUpdate = 0;
bool blinkOn = false;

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
}

void loop() {
  unsigned long now = millis();

  // read sensors every 250ms
  if (now - lastRead >= 250) {
    lastRead = now;
    dist = getDistance();
    lightVal = analogRead(ldrPin);
    seated = (dist > 2 && dist < maxDist);
  }

  // count focus time every second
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

  // refresh LCD and serial every 500ms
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

void updateTimer() {
  if (seated) {
    timerSec++;
    awaySec = 0;
  } else {
    awaySec++;
    // reset if away for 15 seconds
    if (awaySec >= 15) {
      timerSec = 0;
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
  if (statusText == "IDLE") {
    setLed(0, 0, 120);
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "FOCUS") {
    setLed(0, 255, 0);
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "WARN") {
    setLed(255, 160, 0);
    digitalWrite(buzzerPin, LOW);
  } else if (statusText == "ALARM") {
    if (blinkOn) {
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
  if (mins < 10) lcd.print("0");
  lcd.print(mins);
  lcd.print(":");
  if (secs < 10) lcd.print("0");
  lcd.print(secs);
}

void updateLcd() {
  lcd.setCursor(0, 0);
  lcd.print(statusText);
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
  Serial.println(statusText);
}
