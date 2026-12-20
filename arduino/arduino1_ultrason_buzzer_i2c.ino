#include <Wire.h>

#define SLAVE_ADDR 0x08
#define TRIG 2
#define ECHO 3
#define BUZZER 4
#define OUT_PIN 7
#define ANGLE_IN A0

volatile byte objectDetected = 0;
volatile byte servoAngle = 0;
volatile byte distanceCm = 0;
int closeCount = 0;

void setup() {
  Wire.begin(SLAVE_ADDR);
  Wire.onRequest(sendData);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(OUT_PIN, OUTPUT);
}

void sendData() {
  Wire.write(objectDetected);
  Wire.write(servoAngle);
  Wire.write(distanceCm);
}

void loop() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);
  int distance = duration * 0.034 / 2;
  if (distance < 0) distance = 0;
  if (distance > 255) distance = 255;
  distanceCm = (byte)distance;

  if (distance > 0 && distance < 50) {
    closeCount++;
    if (closeCount >= 3) objectDetected = 1;
  } else {
    closeCount = 0;
    objectDetected = 0;
  }

  digitalWrite(BUZZER, objectDetected ? HIGH : LOW);
  digitalWrite(OUT_PIN, objectDetected ? HIGH : LOW);

  int val = analogRead(ANGLE_IN);
  servoAngle = map(val, 0, 1023, 0, 180);
  delay(50);
}
