"""Fake three bins, no hardware needed.  pip install paho-mqtt"""
import json, random, time
import paho.mqtt.publish as publish
ROOT = "smartbin-demo-7391"
levels = {"node1": 10.0, "node2": 45.0, "node3": 70.0}
while True:
    for i, v in levels.items():
        v = 0 if v >= 100 else min(100, v + random.uniform(1, 5))
        levels[i] = v
        data = {"id": i, "level": round(v, 1), "temp": 29.0, "hum": 60.0}
        publish.single(f"{ROOT}/{i}/data", json.dumps(data), hostname="broker.hivemq.com")
        print(data)
    time.sleep(5)
