
#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <Servo.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001";

const int sensorPin = A0;
const float R25 = 10000.0; 
const float beta = 3950.0; 
const float seriesResistor = 10000.0;
const float supplyVoltage = 5.0; 
const float thresholdTemp = 26.0;
const int servoPin = 4;
const int servoPin2 = 5;
const int lampPin = 6;
const int waterPumpPin = 7; // Add the pin for the WaterPump
const int airPumpPin = 8; // Add the pin for the air pump
Servo servo;
Servo servo2;
LiquidCrystal_I2C lcd(0x27,16,2);

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.init(); 
  lcd.backlight();
  servo.attach(servoPin);
  servo2.attach(servoPin2);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.stopListening();
  pinMode(lampPin, OUTPUT);
  pinMode(waterPumpPin, OUTPUT); // Set the WaterPump pin as an output
  pinMode(airPumpPin, OUTPUT); // Set the air pump pin as an output
}

void loop() {
  float sensorVoltage = analogRead(sensorPin) * supplyVoltage / 1023.0;
  float resistance = seriesResistor * (supplyVoltage / sensorVoltage - 1);
  float temperature = 1 / (1 / (273.15 + 25) + log(resistance / R25) / beta) - 273.15;
  const char* message = "Hello World!";
  radio.write(message, strlen(message));

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");
  Serial.println("Sent message.");

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print(" C");
  lcd.setCursor(0, 1);
  lcd.print("Oxygen perc:");
  
  lcd.print(" %");
  

  if (temperature < thresholdTemp) {
    servo.write(90);
    servo2.write(0);
    digitalWrite(lampPin, HIGH);
    digitalWrite(waterPumpPin, HIGH); // Turn on the WaterPump
     digitalWrite(airPumpPin, HIGH); // Turn on the air pump

    
  } else if (temperature > 30){
    servo.write(0);
    servo2.write(90);
    digitalWrite(lampPin, LOW);
    digitalWrite(waterPumpPin, LOW); // Turn off the WaterPump
     digitalWrite(airPumpPin, HIGH); // Turn on the air pump
    lcd.setCursor(0, 1);
  
  }

  delay(1000);
}
