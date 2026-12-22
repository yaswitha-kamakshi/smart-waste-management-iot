#pragma once
#define WIFI_SSID   "Your_SSID"
#define WIFI_PASS   "Your_Password"
#define MQTT_HOST   "broker.hivemq.com"   // public: demo only
#define MQTT_PORT   1883
#define TOPIC_ROOT  "smartbin-demo-7391"  // change to something unique
#define BIN_ID      "node1"
#define EMPTY_CM    30.0f   // sensor to bin floor
#define FULL_CM     5.0f    // sensor to waste when full
#define ALERT_PCT   80.0f
#define DEEP_SLEEP  0       // 1 = battery mode, wake every 15 min
#define USE_GAS     0       // 1 = MQ-135 fitted
#define TS_API_KEY  ""      // ThingSpeak write key, blank = off
