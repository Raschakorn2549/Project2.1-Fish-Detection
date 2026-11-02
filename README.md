# 🐟 Fish Tank Water Quality Monitor (ESP32 + MQTT)

An ESP32 sensor node that keeps an eye on fish-tank / pond water. It reads **temperature**, **pH** and **turbidity**
every 3 seconds, gives the water a simple clarity status, and publishes everything as JSON over **MQTT**
so it can feed a dashboard or an alert system.

<!-- TODO: ใส่รูปบอร์ด + เซนเซอร์ที่ต่อจริง และภาพ dashboard ถ้ามี -->
<!-- ![Device](docs/device.jpg) -->

## Data flow

```
 DS18B20 (temp) ─┐
 pH sensor ──────┼──► ESP32 ──Wi-Fi──► MQTT broker (broker.mqtt.cool) ──► Dashboard / Node-RED
 Turbidity ──────┘                       topic: sensors/data
```

Example message:

```json
{"temp_c": 28.44, "ph": 7.12, "turb_ntu": 3920, "status": "น้ำใส"}
```

| Turbidity reading (ADC) | Status |
|---|---|
| > 3800 | น้ำใส (clear) |
| 3000 – 3800 | น้ำขุ่น (cloudy) |
| < 3000 | น้ำขุ่นมาก (very cloudy) |

## Hardware

| Part | ESP32 pin |
|---|---|
| DS18B20 temperature probe (OneWire) | GPIO 4 |
| Analog pH sensor | GPIO 36 |
| Analog turbidity sensor | GPIO 34 |

pH is converted from voltage with a linear calibration: `pH = -5.19 × V + 20.22`
(recalibrate with buffer solutions for your own probe).

## Getting started

1. Install libraries in Arduino IDE: **PubSubClient**, **OneWire**, **DallasTemperature**
2. Copy `secrets.example.h` → `secrets.h` and fill in your Wi-Fi details
3. Open `mqtt.ino`, select your ESP32 board and upload
4. Subscribe to `sensors/data` on `broker.mqtt.cool:1883` to see live readings

## Project structure

```
├── mqtt.ino             # Firmware: read sensors, publish JSON
├── secrets.example.h    # Template for Wi-Fi / MQTT credentials
└── README.md
```

## Future work

- Convert turbidity ADC values to real NTU with a calibration curve
- Alerts (e.g. LINE) when pH or temperature goes out of a safe range
- Store readings in a time-series database and chart them
