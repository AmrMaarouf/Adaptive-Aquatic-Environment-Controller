#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
const int sensorPin = A0;
const float R25 = 10000.0; 
const float beta = 3950.0; 
const float seriesResistor = 10000.0;
const float supplyVoltage = 5.0;
LiquidCrystal_I2C lcd(0x27,16,2);
void setup() {
  Serial.begin(9600);
lcd.init();
  lcd.init(); 
  lcd.backlight();
  }
  void loop() {
     float sensorVoltage = analogRead(sensorPin) * supplyVoltage / 1023.0;
  float resistance = seriesResistor * (supplyVoltage / sensorVoltage - 1);
  float temperature = 1 / (1 / (273.15 + 25) + log(resistance / R25) / beta) - 273.15;
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");
  Serial.print("pH: ");
  
  Serial.println(" Unit");
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print(" C");
  lcd.setCursor(0, 1);
  lcd.print("pH: ");
  
  lcd.print(" Unit");
  delay(1000);
  }
  
