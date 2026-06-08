#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <math.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // set the LCD address to 0x27 for a 16x2 display

double steinhart_hart(double R, double A, double B, double C) {
  double T = 1 / (A + B * log(R) + C * log(R) * log(R) * log(R));
  return T; 
}

void setup() {
  lcd.init(); // initialize the LCD
  lcd.backlight(); // turn on the backlight 
  lcd.setContrast(150); // set the contrast to 150 (adjust as needed)

  Serial.begin(9600); 
}

void loop() {
  int i = analogRead(A0);
  double R = 10000.0 / ((1024.0 / i) - 1.0);
  double temp = steinhart_hart(R, 0.001129148, 0.000234125, 0.0000000876741);
  temp = temp - 273.15; 
  lcd.clear(); // clear the LCD screen
  lcd.setCursor(0, 0); // set the cursor to the first column of the first row
  lcd.print("Temperature: "); // print the text on the LCD 
  lcd.setCursor(0,1);
  lcd.print(temp); // print the temperature value on the LCD
  lcd.setCursor(7,1);
  lcd.print(" C");
  lcd.setCursor(9,1);
  Serial.println(temp); // print the temperature value on the serial monitor 
  delay(1000); // wait for a second
}
