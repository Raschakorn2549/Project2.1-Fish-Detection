#include <WiFi.h>
#include <PubSubClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "secrets.h"


#define PH_PIN 36
#define TURBIDITY_PIN 34
#define ONEWIRE_BUS 4


const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;
const char* mqtt_server = "broker.mqtt.cool";     
const int mqtt_port = 1883;
const char* mqtt_username = MQTT_USERNAME;
const char* mqtt_password = MQTT_PASSWORD;

WiFiClient espClient;
PubSubClient client(espClient);


OneWire oneWire(ONEWIRE_BUS);
DallasTemperature sensors(&oneWire);

void setup_wifi() {
  delay(10);
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  int retries = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    retries++;
    if (retries > 60) { // timeout ~30s
      Serial.println("\nWiFi connect failed, restarting...");
      ESP.restart();
    }
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // ถ้าใช้ username/password ให้ใช้ client.connect("ESP32Client", "user", "pass")
    if (client.connect("ESP32Client", mqtt_username, mqtt_password)) {
      Serial.println("connected to MQTT");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  sensors.begin();
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  Serial.println("Setup done");
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);
  if (tempC == DEVICE_DISCONNECTED_C) tempC = -999.0;

  // read pH
  int adcVal_pH = analogRead(PH_PIN);
  float voltage_pH = adcVal_pH * (3.3 / 4095.0);
  float pH = -5.19 * voltage_pH + 20.22;

  
  int turbidityValue = analogRead(TURBIDITY_PIN);
  String status;
  if (turbidityValue > 3800) status = "น้ำใส";
  else if (turbidityValue > 3000) status = "น้ำขุ่น";
  else status = "น้ำขุ่นมาก";

  
  String payload = "{";
  payload += "\"temp_c\":" + String(tempC, 2) + ",";
  payload += "\"ph\":" + String(pH, 2) + ",";
  payload += "\"turb_ntu\":" + String(turbidityValue) + ",";
  payload += "\"status\":\"" + status + "\"";
  payload += "}";

  
  client.publish("sensors/data", payload.c_str());
  Serial.print("Published: ");
  Serial.println(payload);

  delay(3000);
}
