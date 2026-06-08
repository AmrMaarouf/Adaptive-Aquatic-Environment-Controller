#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
#include <Servo.h>

// Define the analog input pin for the sensor
const int sensorPin = A0;

// Define the resistance at 25 degrees Celsius
const float R25 = 10000.0; 

// Define the beta coefficient of the thermistor
const float beta = 3950.0; 

// Define the value of the series resistor
const float seriesResistor = 10000.0;

// Define the supply voltage of the sensor
const float supplyVoltage = 5.0; 

// Define the threshold temperature in Celsius
const float thresholdTemp = 26.0;

// Define the first servo pin
const int servoPin = 9;

// Define the second servo pin
const int servoPin2 = 10;

// Create a servo object for the first servo
Servo servo;

// Create a servo object for the second servo
Servo servo2;

// Initialize the LCD screen
LiquidCrystal_I2C lcd(0x27,16,2);

void setup() {
  // Start serial communication
  Serial.begin(9600);

  // Initialize the LCD screen
  lcd.init();
  lcd.init(); 
  lcd.backlight();

  // Attach the first servo to its pin
  servo.attach(servoPin);

  // Attach the second servo to its pin
  servo2.attach(servoPin2);
}

void loop() {
  // Read the voltage across the sensor
  float sensorVoltage = analogRead(sensorPin) * supplyVoltage / 1023.0;

  // Calculate the resistance of the thermistor
  float resistance = seriesResistor * (supplyVoltage / sensorVoltage - 1);

  // Calculate the temperature in Celsius using the Steinhart-Hart equation
  float temperature = 1 / (1 / (273.15 + 25) + log(resistance / R25) / beta) - 273.15;

  // Print the temperature to the serial monitor
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  // Display the temperature on the LCD screen
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print(" C");

  // Check if the temperature is above the threshold
  if (temperature < thresholdTemp) {
    // Rotate the first servo 180 degrees and the second servo 0 degrees
    servo.write(180);
    servo2.write(0);
    lcd.setCursor(0, 1);
    lcd.print("Servo:ON");
  } else if (temperature > 30){
    // Rotate the first servo 0 degrees and the second servo 180 degrees
    servo.write(0);
    servo2.write(180);
    lcd.setCursor(0, 1);
    lcd.print("Servo:OFF");
  }

  // Wait for a short time before taking another reading
  delay(1000);
}
