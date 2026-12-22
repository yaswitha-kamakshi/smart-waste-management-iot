// Libraries: PubSubClient, DHT sensor library (Adafruit), Adafruit Unified Sensor
#include <WiFi.h>
#include <HTTPClient.h>
#include <PubSubClient.h>
#include <DHT.h>
#include "config.h"

const int TRIG = 5, ECHO = 18, DHTPIN = 4, GAS = 34, LED = 2, BUZZER = 23;
DHT dht(DHTPIN, DHT11);
WiFiClient net;
PubSubClient mqtt(net);
unsigned long lastTs = 0;

float readOnce() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 30000);
  return us * 0.0343f / 2;            // 0 = no echo
}

float readDistance() {                // median of valid samples, -1 = fault
  float v[7]; int n = 0;
  for (int i = 0; i < 7; i++) {
    float d = readOnce();
    if (d >= 2 && d <= EMPTY_CM + 10) {
      int j = n++;
      while (j > 0 && v[j-1] > d) { v[j] = v[j-1]; j--; }
      v[j] = d;
    }
    delay(60);
  }
  return n >= 4 ? v[n/2] : -1;
}

bool connectNet() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    for (int i = 0; i < 40 && WiFi.status() != WL_CONNECTED; i++) delay(500);
  }
  if (WiFi.status() != WL_CONNECTED) return false;
  if (!mqtt.connected()) {
    String id = "smartbin-" BIN_ID "-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    mqtt.connect(id.c_str());
  }
  return mqtt.connected();
}

void report() {
  float d = readDistance();
  float level = d < 0 ? -1 : constrain((EMPTY_CM - d) * 100 / (EMPTY_CM - FULL_CM), 0.0f, 100.0f);
  bool full = level >= ALERT_PCT;
  digitalWrite(LED, full);
  if (full) tone(BUZZER, 2000, 200);
  if (!connectNet()) return;

  float t = dht.readTemperature(), h = dht.readHumidity();
  String p = "{\"id\":\"" BIN_ID "\",\"level\":" + String(level, 1);
  p += ",\"temp\":" + (isnan(t) ? String("null") : String(t, 1));
  p += ",\"hum\":" + (isnan(h) ? String("null") : String(h, 1));
  if (USE_GAS) p += ",\"gas\":" + String(analogRead(GAS));
  p += "}";
  mqtt.publish(TOPIC_ROOT "/" BIN_ID "/data", p.c_str(), true);
  if (full) mqtt.publish(TOPIC_ROOT "/" BIN_ID "/alert", "Bin Full!");

  if (strlen(TS_API_KEY) && level >= 0 && (DEEP_SLEEP || !lastTs || millis() - lastTs > 20000)) {
    HTTPClient http;
    http.begin("http://api.thingspeak.com/update");
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");
    String body = "api_key=" TS_API_KEY "&field1=" + String(level, 1);
    if (!isnan(t)) body += "&field2=" + String(t, 1);
    if (!isnan(h)) body += "&field3=" + String(h, 1);
    http.POST(body);
    http.end();
    lastTs = millis();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(LED, OUTPUT);  pinMode(BUZZER, OUTPUT);
  dht.begin();
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  delay(2000);                        // DHT11 warm-up
  if (DEEP_SLEEP) {
    report();
    mqtt.disconnect(); delay(500);
    esp_sleep_enable_timer_wakeup(15ULL * 60 * 1000000);
    esp_deep_sleep_start();
  }
}

void loop() {
  report();
  for (int i = 0; i < 50; i++) { mqtt.loop(); delay(100); }
}
