Smart Greenhouse Temperature Control System (ESP32 + DHT11 + Bluetooth)

This project implements a temperature monitoring and control system for a smart greenhouse using an ESP32 microcontroller, DHT11 temperature sensor, fan (relay-controlled), buzzer, and indicator LED.

It continuously monitors temperature levels and automatically adjusts the fan, buzzer, and LED states based on environmental conditions. Data is sent in real time both to the Serial Monitor and via Bluetooth to a connected mobile device or computer.

🚀 Features

✅ Automatic temperature monitoring with DHT11
✅ Fan control using a relay when the greenhouse becomes too hot
✅ Buzzer alert when temperature exceeds critical levels
✅ Visual feedback with an LED indicator
✅ Bluetooth communication for real-time temperature data and system states
✅ Error detection when the sensor fails to read data

🧠 System Overview

The ESP32 reads the current temperature every 2 seconds from the DHT11 sensor.
Depending on the temperature, it performs the following actions:

Temperature (°C)	System State	Actions
< 21°C	❄️ Cold	Fan OFF, Buzzer OFF, LED OFF
21–28°C	🌱 Perfect	Fan OFF, Buzzer OFF, LED ON
> 28°C	🔥 Too Hot	Fan ON, LED ON
> 32°C	🚨 Critical	Fan ON, Buzzer ON, LED ON

Temperature data and system messages are sent simultaneously to:

Serial Monitor (USB connection)

Bluetooth device named ESP32-Smart-Greenhouse

⚙️ Hardware Components
Component	Description	Connection
ESP32	Main microcontroller	—
DHT11 Sensor	Measures temperature	Signal → GPIO4
Relay Module (Fan)	Controls fan ON/OFF	IN → GPIO2
Buzzer	Alerts at high temperature	Signal → GPIO5
LED	Indicates "Perfect" temperature	Signal → GPIO25
🔌 Circuit Diagram (Summary)
ESP32 GPIO Pins:

DHT11 Data  → GPIO4
Relay IN    → GPIO2
Buzzer      → GPIO5
LED         → GPIO25
VCC (DHT11, Relay, LED, Buzzer) → 3.3V / 5V (depending on module)
GND (All Components) → Common Ground

💻 Software Overview
1. Libraries Used
#include "DHT.h"               // For DHT11 sensor readings
#include "BluetoothSerial.h"   // For Bluetooth communication

2. Initialization

Pins are configured as outputs or inputs.

Fan, buzzer, and LED start in the OFF state.

The DHT11 sensor and Bluetooth serial connection are initialized:

SerialBT.begin("ESP32-Smart-Greenhouse");
dht.begin();

3. Main Loop (loop())

Every 2 seconds:

Temperature is read from DHT11.

If the reading is invalid → "Sensor error" message is displayed.

Temperature value is sent to both Serial Monitor and Bluetooth.

Fan, LED, and Buzzer states are updated according to temperature thresholds.

📱 Bluetooth Communication

Once powered on, the ESP32 appears as a Bluetooth device named:

ESP32-Smart-Greenhouse


You can connect using:

Mobile terminal apps (e.g., “Serial Bluetooth Terminal” for Android)

Bluetooth serial monitor tools on your PC

The system will send:

Real-time temperature (°C)

Current system state (Cold, Perfect, or Too Hot)

Example output:

Temp: 27.0 C
State: Perfect

🧩 Logic Flow Diagram
        ┌──────────────────┐
        │  Read Temp Data  │
        └───────┬──────────┘
                │
         ┌──────▼──────┐
         │ Temp < 21°C │────→ Cold → Fan OFF, LED OFF, Buzzer OFF
         └──────┬──────┘
                │
         ┌──────▼────────┐
         │ 21–28°C Range │────→ Perfect → LED ON, Fan OFF, Buzzer OFF
         └──────┬────────┘
                │
         ┌──────▼────────┐
         │ Temp > 28°C   │────→ Too Hot → Fan ON
                │
                │ Temp > 32°C
                ▼
           Critical → Buzzer ON

⚠️ Troubleshooting
Problem	Possible Cause	Solution
No temperature reading	Loose DHT11 connection	Check wiring on GPIO4
Bluetooth not visible	ESP32 Bluetooth not initialized	Reset board and re-upload code
Fan not turning on	Relay wiring issue	Verify relay IN pin on GPIO2
Buzzer not working	Pin mismatch or power issue	Check GPIO5 and GND
📚 Future Improvements

Add humidity monitoring via the DHT11 sensor.

Send data to a mobile app or web dashboard.

Integrate machine learning for predictive temperature control.

Include data logging to SD card or cloud service.
