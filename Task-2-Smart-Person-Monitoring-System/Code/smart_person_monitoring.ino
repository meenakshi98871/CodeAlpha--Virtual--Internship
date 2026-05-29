// Smart Person Monitoring System
// Arduino Uno, PIR Motion Sensor, DHT22 Sensor, LCD Display, Buzzer, Relay

#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 2
#define DHTTYPE DHT22
#define PIRPIN 3
#define BUZZER 9
#define RELAY 8

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  pinMode(PIRPIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RELAY, OUTPUT);
  lcd.init();
  lcd.backlight();
  dht.begin();
  lcd.print("Person Monitor");
  delay(2000);
}

void loop() {
  int personDetected = digitalRead(PIRPIN);
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(temperature) || isnan(humidity)) {
    lcd.clear();
    lcd.print("Sensor Error");
    delay(2000);
    return;
  }

  lcd.clear();
  if (personDetected == HIGH) {
    lcd.print("Person Detected");
    digitalWrite(BUZZER, HIGH);
    digitalWrite(RELAY, HIGH);
  } else {
    lcd.print("No Person");
    digitalWrite(BUZZER, LOW);
    digitalWrite(RELAY, LOW);
  }

  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(temperature);
  lcd.print("C ");
  lcd.print("H:");
  lcd.print(humidity);
  lcd.print("%");

  delay(2000);
}
