# 🗑️ Smart Waste Management & Bin Level Detection System

An IoT system that monitors garbage bin fill levels with an ultrasonic sensor and alerts staff when a bin is nearly full, so collection can be scheduled **before** overflow. 🌍♻️

![ESP32](https://img.shields.io/badge/Board-ESP32-blue) ![MQTT](https://img.shields.io/badge/Protocol-MQTT-purple) ![Node-RED](https://img.shields.io/badge/Dashboard-Node--RED-red) ![Wokwi](https://img.shields.io/badge/Tested%20in-Wokwi-green)

---

## 📖 Table of Contents
- [Overview](#-overview) · [How it works](#-how-it-works) · [Features](#-features) · [Screenshots](#-screenshots)
- [Hardware](#-hardware) · [Wiring](#-wiring) · [Project structure](#-project-structure) · [Setup](#-setup)
- [Test results](#-test-results) · [Limitations](#-limitations) · [Future work](#-future-work) · [Author](#-author)

---

## 🎯 Overview
Fixed-schedule garbage collection wastes fuel and labour, and bins still overflow. This project measures how full each bin is, sends the data to a live dashboard, and notifies staff when a bin passes **80%**. It follows the approach used by smart-city waste systems and is aimed at campuses, corporate parks and municipal programmes.

## ⚙️ How it works
```
HC-SR04 sensor  →  ESP32  →  MQTT broker  →  Node-RED  →  Dashboard + Map + Email alert
```
1. 📏 The ultrasonic sensor in the bin lid measures the distance to the waste surface.
2. 🧠 The ESP32 converts it to a fill percentage: `level = (30 − distance) ÷ 25 × 100` (30 cm = empty, 5 cm = full).
3. 📡 It publishes JSON over MQTT every 5 seconds.
4. 📊 Node-RED shows gauges, a trend chart, a map and a time-to-full estimate.
5. 🚨 At 80% or more, an alert is raised, and a local LED and buzzer switch on.

## ✨ Features
- 📈 Live gauges for three bins, with a trend chart
- 🗺️ Map with markers coloured 🟢 below 50%, 🟡 50–80%, 🔴 above 80%
- 🔔 One alert per fill cycle, re-armed once the level drops below 70%
- ⏱️ Estimated time to full, from the recent fill rate
- 🛡️ Median filtering and fault detection, so a missed echo never causes a false "Bin Full"
- 🔋 Optional deep-sleep mode, DHT temperature/humidity, MQ-135 gas sensor and ThingSpeak upload
- 🧪 Simulator for testing without hardware

## 🖼️ Screenshots

### Dashboard
![Dashboard](screenshots/01-dashboard.png)

### Bin map
![Map](screenshots/02-map.png)

### Node-RED flow
![Flow](screenshots/03-flow.png)

### Wokwi circuit
![Wokwi circuit](screenshots/04-wokwi-circuit.png)

### Serial monitor output
![Serial monitor](screenshots/05-serial-monitor.png)

### LED on (bin at 80% or more)
![LED on](screenshots/06-led-on.png)

### LED off (bin below 80%)
![LED off](screenshots/07-led-off.png)

### Test table
![Test table](screenshots/08-test-table.png)

## 🔧 Hardware
| Part | Purpose |
|---|---|
| ESP32 DevKit | Microcontroller with Wi-Fi |
| HC-SR04 | Ultrasonic distance sensor |
| DHT11 / DHT22 | Temperature and humidity (optional) |
| MQ-135 | Gas/odour sensor (optional) |
| LED + 220 Ω, buzzer | Local full-bin indicator |
| 1 kΩ + 2 kΩ resistors | Voltage divider for the echo line |

## 🔌 Wiring
| Part | Pin | ESP32 |
|---|---|---|
| HC-SR04 | VCC / GND | VIN (5 V) / GND |
| HC-SR04 | TRIG | GPIO 5 |
| HC-SR04 | ECHO | GPIO 18 through a divider (1 kΩ in series, 2 kΩ to GND) |
| DHT module | VCC / DATA / GND | 3V3 / GPIO 4 / GND |
| MQ-135 (optional) | AO | GPIO 34 through a divider |
| LED + 220 Ω | anode | GPIO 2 |
| Buzzer | + | GPIO 23 |

⚠️ The HC-SR04 echo pin outputs 5 V, but ESP32 pins tolerate only 3.3 V. Always use the divider on real hardware. The Wokwi simulation does not need it.

## 📁 Project structure
```
├── firmware/smartbin/   ESP32 code (smartbin.ino, config.h)
├── nodered/flow.json    Node-RED dashboard flow
├── tools/
│   ├── simulate.py      Fake three bins, no hardware needed
│   └── time_to_full.m   ThingSpeak MATLAB analysis
└── screenshots/         Images used in this README
```

## 🚀 Setup

### ▶️ Option 1: Software only (no hardware)
1. Install Node.js, then run `npm install -g node-red` and `node-red`.
2. In Node-RED, open the menu → **Manage palette** and install `node-red-dashboard`, `node-red-node-email` and `node-red-contrib-web-worldmap`.
3. Import `nodered/flow.json` and click **Deploy**.
4. Run `pip install paho-mqtt`, then `python tools/simulate.py`.
5. Open the dashboard at http://localhost:1880/ui and the map at http://localhost:1880/worldmap.

### 🧪 Option 2: ESP32 in the Wokwi simulator
1. Create a new ESP32 (Arduino) project on wokwi.com.
2. Add `smartbin.ino` and `config.h`. List `PubSubClient`, `DHT sensor library` and `Adafruit Unified Sensor` in `libraries.txt`.
3. Set `WIFI_SSID` to `Wokwi-GUEST` with an empty password, and use `DHT22`.
4. Wire the parts as in the table above, then press **Start**.
5. Click the HC-SR04 and drag its distance slider. Bin 1 on the dashboard follows it.

### 🔩 Option 3: Real hardware
Install the ESP32 board package and the libraries above in the Arduino IDE, edit `config.h` with your Wi-Fi details, and upload `smartbin.ino`.

📌 Keep `TOPIC_ROOT` identical in `config.h`, `simulate.py` and the Node-RED flow. Change it to something unique, because the public broker is shared.

## ✅ Test results
Tested in the Wokwi simulation by moving the sensor slider and reading the serial output.

| Actual (cm) | Measured (cm) | Level (%) | Error (cm) | Pass (±2 cm) | LED / alert |
|---|---|---|---|---|---|
| 4 | 4.1 | 100.0 | +0.1 | ✅ | On |
| 9 | 9.1 | 83.6 | +0.1 | ✅ | On |
| 14 | 14.2 | 63.3 | +0.2 | ✅ | Off |
| 19 | 19.2 | 43.2 | +0.2 | ✅ | Off |
| 23 | 23.3 | 27.3 | +0.3 | ✅ | Off |
| 33 | 33.2 | 0.0 | +0.2 | ✅ | Off |

📏 Maximum distance error: **0.3 cm**. The 33 cm row is deeper than the 30 cm bin, so it reads as empty.

## ⚠️ Limitations
- Results come from simulation. Accuracy, false echoes on wet or angled waste, and battery life on real hardware are **not yet tested**.
- The public HiveMQ broker has no authentication, so anyone using the same topic can read the data. Use a private broker for real deployments.
- `node-red-dashboard` is deprecated. The flow could move to the newer Dashboard 2.0.
- Map coordinates in the flow are sample values and must be edited for your site.

## 🔮 Future work
- 🌐 Private MQTT broker with authentication and TLS
- ☁️ AWS IoT Core with DynamoDB and Lambda for route alerts
- 🚚 Route optimisation exported to GIS or Google Maps
- 🔋 Solar power with deep sleep, tested on real bins
- 📱 Mobile app notifications for collection staff

## 👤 Author
**Your Name**
🎓 Your course / college
📧 your.email@example.com
🔗 [GitHub](https://github.com/your-username) · [LinkedIn](https://www.linkedin.com/in/your-profile)

## 📄 License
Released under the MIT License. Add a `LICENSE` file if you want to publish it that way.

---
⭐ If this project helped you, consider giving the repository a star.
