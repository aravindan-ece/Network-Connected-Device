#include <WiFi.h>
#include <PubSubClient.h>
#include <dhtESP32-rmt.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqttServer = "broker.hivemq.com";
const int mqttPort = 1883;
const char* mqttTopic =
  "upstartintern/networkdevice/temp";

#define DHT_PIN 15

WiFiClient espClient;
PubSubClient mqtt(espClient);

float temperature = 0;
float humidity = 0;

String readings[20];
int bufferStart = 0;
int bufferCount = 0;

unsigned long lastSensorRead = 0;
unsigned long lastWiFiAttempt = 0;
unsigned long lastMQTTAttempt = 0;

bool offlineMode = false;

// Save readings in buffer
void saveReading(String message) {
  if (bufferCount < 20) {
    int index = (bufferStart + bufferCount) % 20;
    readings[index] = message;
    bufferCount++;
  } else {
    readings[bufferStart] = message;
    bufferStart = (bufferStart + 1) % 20;
  }

  Serial.println("Reading saved in buffer");
}

// WiFi reconnect
void connectWiFi() {
  if (offlineMode) return;
  if (WiFi.status() == WL_CONNECTED) return;

  if (millis() - lastWiFiAttempt >= 5000) {
    lastWiFiAttempt = millis();
    Serial.println("Connecting to WiFi...");
    WiFi.begin(ssid, password);
  }
}

// MQTT reconnect
void connectMQTT() {
  if (offlineMode) return;
  if (WiFi.status() != WL_CONNECTED) return;
  if (mqtt.connected()) return;

  if (millis() - lastMQTTAttempt >= 5000) {
    lastMQTTAttempt = millis();

    if (mqtt.connect("UpstartIntern_ESP32_Device")) {
      Serial.println("MQTT connected!");
    } else {
      Serial.print("MQTT failed: ");
      Serial.println(mqtt.state());
    }
  }
}

// Send buffered readings
void sendBufferedReadings() {
  while (mqtt.connected() && bufferCount > 0) {
    String message = readings[bufferStart];

    if (mqtt.publish(mqttTopic, message.c_str())) {
      Serial.print("Buffered reading sent: ");
      Serial.println(message);

      bufferStart = (bufferStart + 1) % 20;
      bufferCount--;
    } else {
      break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  mqtt.setServer(mqttServer, mqttPort);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
}

void loop() {
  unsigned long now = millis();

  // Simulate outage from 30 to 60 seconds
  bool simulateOffline =
    (now >= 30000 && now < 60000);

  if (simulateOffline && !offlineMode) {
    offlineMode = true;
    mqtt.disconnect();
    WiFi.disconnect();
    Serial.println("SIMULATED OFFLINE");
  }

  if (!simulateOffline && offlineMode) {
    offlineMode = false;
    Serial.println("Reconnecting to network");
  }

  connectWiFi();
  connectMQTT();

  // Read sensor every 3 seconds
  if (now - lastSensorRead >= 3000) {
    lastSensorRead = now;

    uint8_t error = read_dht(
      temperature, humidity, DHT_PIN, DHT22
    );

    if (error == 0) {
      char message[100];

      snprintf(message, sizeof(message),
        "{\"temperature\":%.1f,\"humidity\":%.1f}",
        temperature, humidity);

      saveReading(String(message));
    }
  }

  if (!offlineMode && mqtt.connected()) {
    mqtt.loop();
    sendBufferedReadings();
  }

  delay(50);
}
