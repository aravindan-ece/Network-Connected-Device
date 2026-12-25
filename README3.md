# Network-Connected-Device
An ESP32-based IoT project that reads temperature and humidity using a DHT22 sensor and publishes data to HiveMQ through MQTT. It supports automatic reconnection and offline data buffering. Simulated using Wokwi.
# Network Connected Device


# Network Connected Device

## Project Description
An ESP32 IoT project that reads temperature and humidity from a DHT22 sensor and publishes readings to HiveMQ using MQTT.

## Features
- WiFi and MQTT communication
- Automatic reconnection
- Offline buffering of 20 readings
- Simulated network failure
- Buffered data transmission after reconnection

## Technologies Used
- ESP32
- DHT22
- Wokwi
- HiveMQ
- Arduino C++

## MQTT Configuration
- Broker: broker.hivemq.com
- Port: 1883
- Topic: upstartintern/networkdevice/temp

## How to Run
1. Open the project in Wokwi.
2. Install the required libraries.
3. Start the simulation.
4. Open HiveMQ Web Client.
5. Subscribe to the MQTT topic.

## Testing
The simulated network outage occurs between 30 and 60 seconds. During this period, readings are stored in memory and sent after reconnection.

## Evidence
Screenshots of MQTT data reception and offline buffering are included in this repository.

## Author
Aravindan Y
