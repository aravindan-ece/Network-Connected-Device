# Network-Connected-Device
An ESP32-based IoT project that reads temperature and humidity using a DHT22 sensor and publishes data to HiveMQ through MQTT. It supports automatic reconnection and offline data buffering. Simulated using Wokwi.
# Network Connected Device

## Project Overview
An ESP32-based IoT project that publishes temperature and humidity readings to HiveMQ using MQTT.

## Features
- DHT22 sensor monitoring
- WiFi and MQTT communication
- Automatic reconnection
- Offline buffering of 20 readings
- Simulated network failure

## Tools Used
- ESP32
- DHT22
- Wokwi
- HiveMQ
- Arduino C++

## How to Run
1. Open the project in Wokwi.
2. Install the libraries listed in libraries.txt.
3. Start the simulation.
4. Connect to HiveMQ Web Client.
5. Subscribe to the topic:
   upstartintern/networkdevice/temp

## Offline Testing
The network disconnects at 30 seconds and reconnects after 60 seconds. Sensor readings are buffered during the outage and sent after reconnection.

## Expected Output
Temperature and humidity readings appear in HiveMQ.

## Author
Aravindan Y
