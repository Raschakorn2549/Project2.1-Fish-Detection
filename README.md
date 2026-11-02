# 🐟 Fish Behavior Detection AI

A real-time system that detects stress in fish by combining **computer vision** with **water-quality sensors**.

- A **YOLOv8** model tracks the fish in a camera feed, and their movement patterns are extracted
- An **ESP32** node measures water temperature, pH and turbidity and sends readings over **MQTT**
- Behavior and sensor data are combined into a **Fish Stress Index (FSI)**
- A **Node-RED** dashboard shows live data and raises an alert on abnormal conditions

> **This repository contains the ESP32 sensor-node firmware** (`mqtt.ino`).
> The vision and analysis code is not included here.

<!-- TODO: ใส่ภาพ dashboard / ภาพจากกล้องที่มี bounding box ตรงนี้ -->

## System overview

```
 Camera ──► YOLOv8 (Python) ──► movement features ─┐
                                                   ├──► Fish Stress Index ──► Node-RED dashboard + alerts
 ESP32 sensors ──MQTT──► sensors/data ─────────────┘
 (temp, pH, turbidity)
```

## Sensor node (this repo)

Reads every 3 seconds and publishes JSON to `sensors/data` on `broker.mqtt.cool:1883`:

```json
{"temp_c": 28.44, "ph": 7.12, "turb_ntu": 3920, "status": "น้ำใส"}
```

| Sensor | ESP32 pin |
|---|---|
| DS18B20 temperature probe (OneWire) | GPIO 4 |
| Analog pH sensor | GPIO 36 |
| Analog turbidity sensor | GPIO 34 |

pH uses a linear calibration, `pH = -5.19 × V + 20.22`. Recalibrate it with buffer solutions for your own probe.
The turbidity value is the raw ADC reading: above 3800 is clear, 3000–3800 is cloudy, below 3000 is very cloudy.

### Run it

1. Install these libraries in Arduino IDE: **PubSubClient**, **OneWire**, **DallasTemperature**
2. Copy `secrets.example.h` to `secrets.h` and fill in your Wi-Fi details
3. Open `mqtt.ino`, select your ESP32 board and upload
4. Subscribe to `sensors/data` to see the readings

## Tech stack

YOLOv8 · OpenCV · Python · ESP32 · C++ · MQTT · Node-RED
