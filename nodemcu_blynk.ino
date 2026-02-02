/**
 * Automatic Irrigation System - NodeMCU Code (ESP8266)
 * 
 * Functionality:
 * 1. Connects to WiFi and Blynk Cloud.
 * 2. Receives moisture data from Arduino Uno via Serial.
 * 3. Updates Blynk App Widget (Virtual Pin V1).
 * 
 * Connections:
 * - Arduino TX (Pin 3) -> NodeMCU RX (D7/GPIO13 or Standard RX)
 *   *Note: Can use SoftwareSerial on NodeMCU D1/D2 if hardware serial is busy*
 */

#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <SoftwareSerial.h>

// BLYNK CONFIGURATION
// You get these via Email from the Blynk App
char auth[] = "Your_Blynk_Auth_Token";
char ssid[] = "Your_WiFi_SSID";
char pass[] = "Your_WiFi_Password";

// Software Serial to communicate with Arduino
// D1 (GPIO 5) -> RX (Connect to Arduino TX)
// D2 (GPIO 4) -> TX (Connect to Arduino RX)
SoftwareSerial arduinoSerial(D1, D2);

BlynkTimer timer;

void myTimerEvent() {
  // Check if data is available from Arduino
  if (arduinoSerial.available()) {
    char c = arduinoSerial.read();
    
    // Look for our start character 'P'
    if (c == 'P') {
      int moisture = arduinoSerial.parseInt(); // Read the number following 'P'
      
      Serial.print("Received from Arduino: ");
      Serial.println(moisture);
      
      // Update Blynk App
      Blynk.virtualWrite(V1, moisture); // Send to Virtual Pin V1
      
      // Optional: Add simple alert
      if (moisture < 20) {
        Blynk.logEvent("water_alert", "Warning: Soil is very dry!");
      }
    }
  }
}

void setup() {
  // Debug Console
  Serial.begin(9600);
  
  // Arduino Communication
  arduinoSerial.begin(9600);
  
  Blynk.begin(auth, ssid, pass);
  
  // Run function every 1 second
  timer.setInterval(1000L, myTimerEvent);
}

void loop() {
  Blynk.run();
  timer.run();
}
