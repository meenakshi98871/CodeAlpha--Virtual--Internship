// Smart Home System
// Arduino Uno, PIR Motion Sensor, LCD Display, and LED control

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int pirPin = 2;
const int ledPin = 13;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.print("Smart Home System");
  delay(2000);
}

void loop() {
  int motion = digitalRead(pirPin);
  if (motion == HIGH) {
    digitalWrite(ledPin, HIGH);
    lcd.clear();
    lcd.print("Motion Detected");
    lcd.setCursor(0, 1);
    lcd.print("LED ON");
  } else {
    digitalWrite(ledPin, LOW);
    lcd.clear();
    lcd.print("No Motion");
    lcd.setCursor(0, 1);
    lcd.print("LED OFF");
  }
  delay(500);
}
