#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <Servo.h>
#include <CO2Sensor.h>

const int tempPin = A0;
const int ammPin = A1;
const float R25 = 10000.0; 
const float beta = 3950.0; 
float A = 0.00;    // Adjusted calibration constant
float B = -85.7;    // Adjusted calibration constant
float kH = 3.4e-2;
const float supplyVoltage = 5.0; 
const float thresholdTemp = 26.0;
const float limit = 20.0;
const int servoPin = 3;
const int servoPin2 = 4;
const int lampPin = 1;
const int waterPumpPin = 2; 
const int Ammoniasensorpin = 0;
const int feederPin = 6;
const int fanPin = 5;

Servo servo;
Servo servo2;
LiquidCrystal_I2C lcd(0x27,16,2);
CO2Sensor co2Sensor(A0, 0.99, 100);
void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.init(); 
  lcd.backlight();
  servo.attach(servoPin);
  servo2.attach(servoPin2);
  pinMode(lampPin, OUTPUT);
  pinMode(waterPumpPin, OUTPUT);
  co2Sensor.calibrate();
   pinMode(Ammoniasensorpin, INPUT);
}

void loop() {
  float sensorVoltage = analogRead(tempPin) * supplyVoltage / 1023.0;
  float resistance = R25 * (supplyVoltage / sensorVoltage - 1);
  float temperature = 1 / (1 / (273.15 + 25) + log(resistance / R25) / beta) - 273.15;
  int val = co2Sensor.read();
  float c = kH * val;

   int sensorValue = analogRead(tempPin);
  float sensorRs = (1023.0 / sensorValue) - 1.0;
  float ammonia = pow(10, ((log10(sensorRs / R25) - A) / B)) - 1.0;  // Subtracting 1 ppm
  
   int digitalValue = digitalRead(ammPin);
  Serial.print("Co2 concentration:");
  Serial.print(c);
  
   if (c > 20) {
    Serial.println("Exceeded safe concentration of 20 ppm!");
  }
   if (c < 0) {
    c = 13.74;}

  Serial.println("PPM.");
  delay(1000);
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");
 Serial.print("Ammonia concentration: ");
  if (ammonia < 0.11) {
    Serial.println("undefined");
  } else {
    Serial.print(ammonia);
    Serial.println(" ppm");
  }
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature);
  lcd.print("C/");
  lcd.setCursor(5, 1);
    lcd.print("NH3:");

  if (ammonia < 0.11) {
    lcd.println("und");
  } else {
    lcd.print(ammonia);
    lcd.println("ppm ");
  }
     lcd.setCursor(9, 0);
    lcd.print("CO2ppm:");
    
    lcd.setCursor(0, 1);
    lcd.print(c);

if (c > limit) {
    servo.write(0);
    servo2.write(135);

  } else {
   servo.write(135);
    servo2.write(0);
 
  }
    
    
  if (temperature < thresholdTemp) {
    digitalWrite(lampPin, HIGH);
    digitalWrite(fanPin, LOW);

  } else {
   digitalWrite(lampPin, LOW);
    digitalWrite(fanPin, HIGH);
 
  }

  delay(1000);
   }
