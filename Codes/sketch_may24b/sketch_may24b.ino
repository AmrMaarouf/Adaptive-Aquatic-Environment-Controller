#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <Servo.h>
#include <CO2Sensor.h>

const int tempammoniaPin = A0;

const float R25 = 10000.0; 
const float A = 0.00;    // Adjusted calibration constant
const float B = -85.7;    // Adjusted calibration constant
const float beta = 3950.0; 
const float seriesResistor = 10000.0;
const float supplyVoltage = 5.0; 
const float thresholdTemp = 26.0;
const int servoPin = 9;
const int servoPin2 = 10;
const int lampPin = 11;
const int waterPumpPin = 6; 
const int airPumpPin = 5; // Add the pin for the air pump
const int Ammoniasensorpin = 13;

Servo servo;
Servo servo2;
LiquidCrystal_I2C lcd(0x27, 16, 2);
CO2Sensor co2Sensor(A0, 0.99, 100);

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.init();
  lcd.backlight();
  co2Sensor.calibrate();

  servo.attach(servoPin);
  servo2.attach(servoPin2);
  pinMode(lampPin, OUTPUT);
  pinMode(waterPumpPin, OUTPUT);
  pinMode(airPumpPin, OUTPUT); // Set the air pump pin as an output
  pinMode(Ammoniasensorpin, INPUT);
}

void loop() {
      const int sensorValue = analogRead(tempammoniaPin);
      const int val = co2Sensor.read();
      int digitalValue = digitalRead(Ammoniasensorpin);
      int adjustedVal = val - 420;
      const float sensorRs = (1023.0 / sensorValue) - 1.0;
      float ammonia = pow(10, ((log10(sensorRs / R25) - A) / B)) - 1.0;  // Subtracting 1 ppm
      const float sensorVoltage = analogRead(tempammoniaPin) * supplyVoltage / 1023.0;
      const float resistance = seriesResistor * (supplyVoltage / sensorVoltage - 1);
      const float temperature = 1 / (1 / (273.15 + 25) + log(resistance / R25) / beta) - 273.15;
  
  if (temperature < thresholdTemp) {
    servo.write(180);
    servo2.write(0);
    digitalWrite(lampPin, HIGH);
    digitalWrite(waterPumpPin, HIGH);
    digitalWrite(airPumpPin, HIGH); // Turn on the air pump
  } else {
    servo.write(0);
    servo2.write(180);
    digitalWrite(lampPin, LOW);
    digitalWrite(waterPumpPin, LOW);
    digitalWrite(airPumpPin, HIGH); // Turn on the air pump
     if (adjustedVal < 0) {
    adjustedVal = 0;
  }
     if (adjustedVal > 1000) {
    Serial.println("Exceeded safe concentration of 1000 ppm!");
  }
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" C");
    Serial.print("ammonia: ");
    
    if (ammonia < 0.10) {
      Serial.print("undefined");
    } else {
      Serial.print(ammonia);
    }
    
    if (ammonia >= 0.10) {
  Serial.print(ammonia);
  Serial.print(" ppm");
} else {
  Serial.print("undefined");
  Serial.print("   ");
}
    Serial.print("CO2: ");
    Serial.print(val);
    Serial.print(" ppm");

    lcd.setCursor(0, 0);
    lcd.print("Temp:");
    lcd.print(temperature);
    lcd.print("C");
    lcd.setCursor(12, 0);
    lcd.print("NH3:");
    
    if (ammonia < 0.10) {
      lcd.print("und");
    } else {
      lcd.print(ammonia);
    }
    
    if (lcd.print(ammonia)) {
      lcd.print("ppm");
    } else if (lcd.print("und")) {
      lcd.print("   ");
    }

    lcd.setCursor(6, 1);
    lcd.print("CO2:");
    lcd.print(val);
    lcd.print("ppm");
  }
  
  delay(1000);
}
