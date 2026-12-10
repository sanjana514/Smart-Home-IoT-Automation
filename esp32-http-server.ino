#include <WiFi.h>
#include <PubSubClient.h>
#include "DHTesp.h"
#define PIR_PIN 5
#define DHTPIN 4
#define GAS_PIN 34
#define LDR_PIN 35
#define LED_PIN 21
const char* ssid = "Wokwi-GUEST";
const char* pass = "";

const char* mqtt_server = "mqtt.thingsboard.cloud";
const char* token = "H1hooTU2TwIJtopfHJLM";

DHTesp dht;
WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  Serial.begin(115200);
  dht.setup(DHTPIN, DHTesp::DHT22);
  pinMode(LED_PIN, OUTPUT);

  Serial.print("Connecting WiFi...");
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");

  client.setServer(mqtt_server, 1883);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting MQTT...");
    if (client.connect("ESP32", token, NULL)) {
      Serial.println("Connected!");
    } else {
      Serial.println("Retrying...");
      delay(2000);
    }
  }
}

void loop() {

  if (!client.connected()) reconnect();
  client.loop();

  // SIMULATED DATA
  float temp = dht.getTemperature();
  if (isnan(temp)) {
  temp = random(25, 35);  // backup
  }
  int gas = analogRead(GAS_PIN);
  int light = analogRead(LDR_PIN);
  int motion = digitalRead(PIR_PIN); 

  bool fan = temp > 30;
  bool buzzer = gas > 3500;
  bool lightON = (light > 2000 && motion == 1);
  
  digitalWrite(LED_PIN, lightON);
  String payload = "{";
  payload += "\"temp\":" + String(temp) + ",";
  payload += "\"gas\":" + String(gas) + ",";
  payload += "\"light\":" + String(light) + ",";
  payload += "\"motion\":" + String(motion) + ",";
  payload += "\"fan\":" + String(fan) + ",";
  payload += "\"buzzer\":" + String(buzzer);
  payload += "}";

  Serial.println(payload);

  client.publish("v1/devices/me/telemetry", payload.c_str());

  delay(2000);
}