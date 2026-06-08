#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int mqPin = A0;
const int Ammoniasensorpin = 13;
float R25 = 10000;
float A = 0.00;    // Adjusted calibration constant
float B = -85.7;    // Adjusted calibration constant

void setup() {
  lcd.init();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Ammonia (ppm):");
  pinMode(Ammoniasensorpin, INPUT);
  Serial.begin(9600);
}

void loop() {
  int sensorValue = analogRead(mqPin);
  float sensorRs = (1023.0 / sensorValue) - 1.0;
  float ammonia = pow(10, ((log10(sensorRs / R25) - A) / B)) - 1.0;  // Subtracting 1 ppm
  
  lcd.setCursor(0, 1);
  if (ammonia < 0.10) {
    lcd.print("undefined");
  } else {
    lcd.print(ammonia);
  }
  
  int digitalValue = digitalRead(Ammoniasensorpin);
  Serial.print("Ammonia concentration: ");
  if (ammonia < 0.10) {
    Serial.println("undefined");
  } else {
    Serial.print(ammonia);
    Serial.println(" ppm");
  }
  
  delay(1000);
}
