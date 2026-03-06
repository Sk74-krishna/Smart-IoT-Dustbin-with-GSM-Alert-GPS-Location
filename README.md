**📦 Smart IoT Dustbin with GSM Alert & GPS Location**

A Smart Waste Management System using Arduino Nano, SIM800L GSM, GPS, Ultrasonic Sensor, IR Sensor, and Servo Motor that detects when a dustbin is full and sends an SMS alert with location.

🚀 Project Overview

The Smart IoT Dustbin automatically monitors the garbage level inside the bin and sends an SMS notification to the user when the dustbin is full.

The system also includes:

📍 GPS Location Tracking

📩 SMS Notification using SIM800L

🗑 Ultrasonic Garbage Level Detection

🚪 Automatic Lid Opening using Servo

🔔 Buzzer Alert

If GPS is not available, the system sends a default Google Maps location.

This project helps improve Smart City Waste Management Systems.

🎥 Project Demo

📸 Project Images
Hardware Setup

Dustbin Prototype

SMS Alert Example

⚙ System Architecture

Workflow:

1️⃣ Ultrasonic sensor measures garbage level
2️⃣ If bin becomes FULL, system triggers alert
3️⃣ GSM module sends SMS to user
4️⃣ GPS sends Google Maps location
5️⃣ IR sensor detects user → Servo opens lid

🧰 Components Used

Component                  	Quantity
Arduino Nano                 	1
SIM800L GSM Module          	1
GPS Module (Neo-6M)	          1
Ultrasonic Sensor HC-SR04   	1
IR Sensor	                    1
Servo Motor	                  1
Buzzer	                      1
Jumper Wires	As Required
Power Supply	5V / 3.7V

🔌 Circuit Diagram

🔗 Pin Connections

**Ultrasonic Sensor**
Sensor	Arduino
Trig	D2
Echo	D3
VCC	5V
GND	GND

**IR Sensor**
Sensor	Arduino
OUT	D7
VCC	5V
GND	GND

**Servo Motor**
Servo	Arduino
Signal	D5
VCC	5V
GND	GND

**Buzzer**
Buzzer	Arduino
Positive	D6
Negative	GND

**SIM800L GSM Module**
GSM	Arduino
TX	D8
RX	D9
GND	GND
VCC	3.7V External Battery

⚠ Important:
SIM800L requires 3.7V – 4.2V stable power supply.

**GPS Module**
GPS	Arduino
TX	D4
RX	D3
VCC	5V
GND	GND

**🧠 Working Principle
**Garbage Detection

The Ultrasonic Sensor measures the distance between the garbage and the sensor.

If distance < threshold
→ Dustbin FULL
SMS Notification

When the bin becomes full:

📩 SMS is sent to the user.

Example message:

Dustbin is FULL!

Location:
https://www.google.com/maps?q=20.8818647,77.747173
GPS System

Two cases:

Case 1 – GPS Working

📍 Real GPS coordinates are sent.

Case 2 – GPS Not Working

📍 Default location is sent.

Automatic Lid System

When a person approaches the dustbin:

1️⃣ IR sensor detects object
2️⃣ Servo motor opens lid
3️⃣ Wait 5 seconds
4️⃣ Lid closes automatically

💻 Arduino Code

The full code is available in:

smart_dustbin.ino

Required Libraries:

Servo

SoftwareSerial

TinyGPS++

Install from Arduino Library Manager.

📟 Serial Monitor Output

Example output:

SMART IOT DUSTBIN SYSTEM STARTED

Checking GSM Module...
OK

Distance: 2 cm

Dustbin FULL detected!

Preparing SMS...

Using LIVE GPS location

SMS Sent Successfully
🌍 Applications

🏙 Smart Cities
🏫 Schools
🏢 Offices
🏥 Hospitals
🏠 Home Automation
🗑 Smart Waste Management

🔮 Future Improvements

Possible upgrades:

📱 Mobile App Integration
☁ IoT Cloud Dashboard
📊 Garbage Level Monitoring System
📡 LoRa Communication
🔋 Solar Powered Dustbin
🚛 Smart Garbage Collection System

🧑‍💻 Author
ShriKrushna Raut
IoT & Embedded Systems Developer

Technologies:
Arduino
ESP32
IoT Systems
Embedded Programming
3D Printing
