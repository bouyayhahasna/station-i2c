#include <Wire.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>

#define INPUT_PIN 7
#define SERVO_PIN 9
#define ANGLE_OUT 8

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myServo;

int angle = 0;
int direction = 1;
bool objectDetected = false;
unsigned long lastServoStep = 0;

void setup() {
  pinMode(INPUT_PIN, INPUT);
  pinMode(ANGLE_OUT, OUTPUT);
  myServo.attach(SERVO_PIN);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Arduino 2 pret");
  delay(1000);
  lcd.clear();
}

void loop() {
  objectDetected = (digitalRead(INPUT_PIN) == HIGH);
  if (!objectDetected) {
    if (millis() - lastServoStep >= 50) {
      lastServoStep = millis();
      myServo.write(angle);
      angle += direction * 5;
      if (angle >= 180) { angle = 180; direction = -1; }
      if (angle <= 0)   { angle = 0;   direction = 1; }
    }
  }
  int pwm = map(angle, 0, 180, 0, 255);
  analogWrite(ANGLE_OUT, pwm);

  lcd.setCursor(0, 0);
  if (objectDetected) {
    lcd.print("Careful, someone");
    lcd.setCursor(0, 1);
    lcd.print("is there!       ");
  } else {
    lcd.print("Scan en cours   ");
    lcd.setCursor(0, 1);
    lcd.print("Angle: ");
    lcd.print(angle);
    lcd.print(" deg   ");
  }
  delay(30);
}
