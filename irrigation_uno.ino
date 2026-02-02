/**
 * Automatic Irrigation System - Arduino Uno Code
 * 
 * Reconstructed for BCA Project
 * 
 * Functionality:
 * 1. Reads Soil Moisture Sensor on Analog Pin A0.
 * 2. Controls Relay (Water Pump) on Digital Pin 8.
 * 3. Sends moisture percentage to NodeMCU via SoftwareSerial (Pin 2, 3) for Blynk IoT.
 * 
 * Connections:
 * - Moisture Sensor: A0
 * - Relay Module: 8
 * - NodeMCU RX: 3 (Arduino TX)
 * - NodeMCU TX: 2 (Arduino RX - optional)
 */

#include <SoftwareSerial.h>

// Pin Definitions
const int SENSOR_PIN = A0;
const int RELAY_PIN = 8;
const int RX_PIN = 2;
const int TX_PIN = 3;

// Calibration Values (Adjust based on your sensor)
const int DRY_VALUE = 1023; // Value in air
const int WET_VALUE = 300;  // Value in water
const int THRESHOLD = 40;   // Pump turns ON below this percentage

SoftwareSerial espSerial(RX_PIN, TX_PIN); // RX, TX

void setup() {
  Serial.begin(9600);      // Debugging
  espSerial.begin(9600);   // Communication with NodeMCU
  
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Relay is usually Active LOW, start properly
  
  Serial.println("Automatic Irrigation System Started...");
}

void loop() {
  // 1. Read Sensor
  int rawValue = analogRead(SENSOR_PIN);
  
  // 2. Map to Percentage (0-100%)
  // Constrain ensures we stay within 0-100 range
  int moisturePercent = map(rawValue, DRY_VALUE, WET_VALUE, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);
  
  // 3. Logic: Control Water Pump
  if (moisturePercent < THRESHOLD) {
    digitalWrite(RELAY_PIN, LOW); // Turn Relay ON (Active LOW usually)
    Serial.println("Details: Soil is DRY - Pump ON");
  } else {
    digitalWrite(RELAY_PIN, HIGH); // Turn Relay OFF
    Serial.println("Details: Soil is WET - Pump OFF");
  }

  // 4. Send Data to NodeMCU for Blynk
  // Format: "P<Percentage>" e.g., "P45"
  espSerial.print("P");
  espSerial.println(moisturePercent);
  
  // Debug Output
  Serial.print("Moisture: ");
  Serial.print(moisturePercent);
  Serial.println("%");
  
  delay(2000); // 2 Second delay
}
