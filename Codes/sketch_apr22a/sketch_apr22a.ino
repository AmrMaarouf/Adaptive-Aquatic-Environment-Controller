#include <SoftwareSerialTX.h>


#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <Servo.h>



SoftwareSerialTX mySerial(10); // RX, TX
float getTemperature() {
float resistance;    // Resistance of the thermistor

float temperature = getTemperature();
  return temperature;
}
const int temperaturePin = A0;
const float R25 = 10000.0; 
const float beta = 3950.0; 
const float seriesResistor = 10000.0;
const float supplyVoltage = 5.0; 
float R0 = 10000.0;  // Resistance of the thermistor at 25 degrees Celsius
const float thresholdTemp = 26.0;
const int servoPin = 4;
const int servoPin2 = 5;
const int lampPin = 6;
const int waterPumpPin = 7; // Add the pin for the WaterPump
const int airPumpPin = 8; // Add the pin for the air pump
Servo servo;
Servo servo2;
LiquidCrystal_I2C lcd(0x27,16,2);
int initialDegree = 0;
int targetDegree = 135;
unsigned long previousMillis = 0;
const unsigned long interval = 15;
void setup() {
  SoftwareSerialTX.begin(9600);
   lcd.begin(16, 2);
  lcd.init();
  lcd.init(); 
  lcd.backlight();
  servo.attach(servoPin);
  servo2.attach(servoPin2);
  pinMode(temperaturePin, INPUT);
  pinMode(lampPin, OUTPUT);
  pinMode(waterPumpPin, OUTPUT); // Set the WaterPump pin as an output
  pinMode(airPumpPin, OUTPUT); // Set the air pump pin as an output
}
void loop() {
    unsigned long currentMillis = millis();
      if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    
 }
}


  int temperatureReading = analogRead(temperaturePin);
  float resistance = (1023.0 / temperatureReading) - 1.0;
  float temperature = 1 / (log(resistance / R25) / beta + 1 / 298.15) - 273.15;

  SoftwareSerialTX.print("Temperature: ");
  SoftwareSerialTX.print(temperature);
  SoftwareSerialTX.print(" °C");

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print(" C");
  lcd.setCursor(0, 1);
  lcd.print("Oxygen perc:");
  
  lcd.print(" %");

 int temperature = analogRead(temperaturePin);
 while(true)
  if (temperature < thresholdTemp) {
    servo.write(initialAngle);
    servo2.write(initialAngle);
    digitalWrite(lampPin, HIGH);
    digitalWrite(waterPumpPin, HIGH); // Turn on the WaterPump
     digitalWrite(airPumpPin, HIGH); // Turn on the air pump
      

    
  } else  if (temperature > 30){
    servo.write(targetAngle);
    servo2.write(targetAngle);
    digitalWrite(lampPin, LOW);
    digitalWrite(waterPumpPin, LOW); // Turn off the WaterPump
     digitalWrite(airPumpPin, HIGH); // Turn on the air pump
    lcd.setCursor(0, 1);
     
  delay(interval); 
  }

  delay(1000);
}
