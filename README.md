# Automatic Irrigation System (IoT Based)

Use this code to reconstruct your **BCA Final Year Project**. This project monitors soil moisture and automatically activates a water pump when the soil is dry. It also sends live data to the **Blynk App** via an ESP8266 NodeMCU.

![Project Setup](project_setup.png)

## 📂 Project Structure

- **`irrigation_uno.ino`**: Code for **Arduino Uno**. Manages sensors and relay.
- **`nodemcu_blynk.ino`**: Code for **NodeMCU**. Connects to WiFi and sends data to Blynk.

## 🛠️ Hardware Requirements (Based on your photo)

1.  **Arduino Uno** (Microcontroller)
2.  **NodeMCU ESP8266** (WiFi Module)
3.  **Soil Moisture Sensor** (Resistive type)
4.  **Relay Module** (5V Single Channel)
5.  **DC Water Pump**
6.  **9V Battery** & Connector
7.  **Breadboard** & Jumper Wires

## 🔌 Wiring Guide

### 1. Arduino Uno Connections
| Component | Arduino Pin | Description |
| :--- | :--- | :--- |
| **Moisture Sensor** | **A0** | Analog Data |
| **Relay Signal** | **8** | Control Pin |
| **NodeMCU RX** | **3** | Software Serial TX |
| **NodeMCU TX** | **2** | Software Serial RX |
| **GND** | **GND** | Common Ground |
| **5V** | **5V** | Power Source |

### 2. NodeMCU (ESP8266) Connections
| Pin | Connected To | Description |
| :--- | :--- | :--- |
| **D1 (GPIO 5)** | **Arduino Pin 3** | RX (Receives Data) |
| **D2 (GPIO 4)** | **Arduino Pin 2** | TX (Sends Data) |
| **GND** | **Arduino GND** | **IMPORTANT**: Grounds must be shared |
| **Vin/USB** | **Power** | Power Source |

### 3. Relay & Pump
- **Relay VCC** -> Arduino 5V
- **Relay GND** -> Arduino GND
- **Relay IN** -> Arduino Pin 8
- **Pump**: Connect pump power series through Relay **COM** and **NO** (Normally Open) ports.

## 📱 Blynk App Setup

1.  Download **Blynk IoT** app on your phone.
2.  Create a **New Template** (Name: Irrigation, Hardware: ESP8266, Connection: WiFi).
3.  Add a **Gauge** Widget and set it to **Virtual Pin V1** (0-100).
4.  Copy the **Auth Token** sent to your email.
5.  Paste the Auth Token, SSID, and Password in `nodemcu_blynk.ino`.

## 🚀 How to Upload

1.  **Arduino Uno**:
    - Connect Uno to PC via USB.
    - Open `irrigation_uno.ino` in Arduino IDE.
    - Select Board: "Arduino Uno".
    - Click **Upload**.
2.  **NodeMCU**:
    - Connect NodeMCU to PC via USB.
    - Open `nodemcu_blynk.ino` in Arduino IDE.
    - Install "Blynk" library via Library Manager.
    - Select Board: "NodeMCU 1.0 (ESP-12E Module)".
    - Click **Upload**.

> **Note**: If you reconnect the boards, ensure the TX/RX wires are crossed (TX->RX, RX->TX) and grounds are common.
