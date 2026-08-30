#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // LCD address, columns, rows

const int hallSensorPin = 2;         // Hall sensor connected to digital pin 2
const int voltagePin = A2;           // Voltage divider output connected here
const int ledPin = 13;               // LED pin
volatile int pulseCount = 0;         // Count pulses from the Hall sensor
unsigned long lastTime = 0;
const float wheelDiameter = 0.2;     // Diameter of the turbine blades (in meters)
const float calibrationFactor = 1.5; // Experimentally determined factor for wind speed

void setup() {
  pinMode(hallSensorPin, INPUT);  // Configure hall sensor pin as input
  pinMode(ledPin, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(hallSensorPin), countPulse, RISING);

  lcd.init();
  lcd.clear();     /*Clear LCD Display*/
  lcd.backlight();      /*Turn ON LCD Backlight*/
  lcd.setCursor(2,0);   /*Set cursor to Row 1*/
  lcd.print("Wind Turbine");
  delay(2000);
  lcd.clear();

  Serial.begin(9600); // Start serial communication at 9600 baud rate
  Serial.println("Wind Turbine Data Logger");
  Serial.println("========================");
}

void loop() {
  // Calculate time interval
  unsigned long currentTime = millis();
  unsigned long timeInterval = currentTime - lastTime;

  // Calculate RPM and wind speed
  float rpm = (pulseCount / 2.0) * (60000.0 / timeInterval);  // Pulses to RPM
  float windSpeed = (rpm * wheelDiameter * 3.14) / 60.0;      // Wind speed in m/s

  // Reset pulse count and lastTime
  pulseCount = 0;
  lastTime = currentTime;

  // Measure voltage
  int sensorValue = analogRead(voltagePin);
  float measuredVoltage = (sensorValue / 1023.0) * 5.0;  // ADC to voltage
  float motorVoltage = measuredVoltage * 3.0;           // Adjust based on voltage divider ratio

  // Display data on LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Speed: ");
  lcd.print(windSpeed, 2);
  lcd.print(" m/s");
  lcd.setCursor(0, 1);
  lcd.print("Voltage: ");
  lcd.print(motorVoltage, 2);
  lcd.print("V");

  // LED control based on wind speed or voltage
  if (windSpeed > 5.0 || motorVoltage > 3.0) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }

  // Send data to Serial Monitor
  Serial.print("Wind Speed: ");
  Serial.print(windSpeed, 2);
  Serial.print(" m/s, ");

  Serial.print("Motor Voltage: ");
  Serial.print(motorVoltage, 2);
  Serial.print(" V, ");

  Serial.print("RPM: ");
  Serial.println(rpm, 2);

  delay(1000);
}

// Interrupt Service Routine (ISR) for pulse counting
void countPulse() {
  pulseCount++;
}
