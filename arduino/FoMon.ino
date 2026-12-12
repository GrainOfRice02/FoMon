// FoMon - v1: testing ultrasonic sensor and photoresistor first

const int trigPin = 7;
const int echoPin = 8;
const int ldrPin = A0;

int dist = 999;
int lightVal = 0;
unsigned long lastRead = 0;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.println("FoMon sensor test starting...");
}

void loop() {
  unsigned long now = millis();

  if (now - lastRead >= 500) {
    lastRead = now;
    dist = getDistance();
    lightVal = analogRead(ldrPin);

    Serial.print("DIST:");
    Serial.print(dist);
    Serial.print(",LDR:");
    Serial.println(lightVal);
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
