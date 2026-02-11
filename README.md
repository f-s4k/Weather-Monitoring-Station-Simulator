# ESP32 Weather Monitoring Station 

An ESP32-based **IoT Weather Monitoring Station** simulated in **Wokwi**.  
The system reads temperature and humidity from a DHT22 sensor, displays values on a 16x2 I2C LCD, and publishes data over WiFi using **MQTT** (with optional HTTP support).

---

## 🌦 Project Overview

This project demonstrates an end-to-end IoT pipeline:
- Sensor data acquisition (DHT22)
- Local visual feedback via LCD
- Wireless connectivity using WiFi
- Cloud-style data publishing using MQTT  
- Modular design allowing MQTT or HTTP to be enabled/disabled at compile time

A `diagram.json` file is included to describe the hardware wiring and simulation layout used in Wokwi.

---

## 🛠 Wokwi Simulator Tools Used
- ESP32 Dev Module
- DHT22 Temperature & Humidity Sensor
- 16x2 I2C LCD (address `0x27`)
- WiFi (Wokwi-GUEST)
- `diagram.json` for circuit configuration

---

## 📜 Features
- Real-time temperature and humidity monitoring
- 16x2 LCD output (human-readable format)
- Serial Monitor debug output
- MQTT publishing to public broker (HiveMQ)
- Compile-time protocol selection using macros
- Non-blocking timing using `millis()`
- Automatic WiFi and MQTT reconnection handling

---

## 📡 Communication Modes

### MQTT (Enabled)
- Broker: `broker.hivemq.com`
- Port: `1883`
- Topic: `freaktard/esp32/weather`
- Payload format (JSON):
```json
{
  "Temperature": 24.0 C,
  "Humidity": 40.0 %
}
```

### HTTP (Optional / Commented)
- HTTP POST logic included but disabled by default
- Can be enabled by uncommenting `#define USE_HTTP`

---

## ⏱ Timing Behaviour
| Event | Interval |
|------|---------|
| Sensor read | 2 seconds |
| MQTT reconnect attempt | 5 seconds |

(All timings configurable in code)

---

## 📂 Code Structure
- `connectToWiFi()` – Handles WiFi station mode and connection
- `connectToMQTT()` – Manages MQTT client connection
- `setup()` – Initializes hardware, WiFi, and MQTT
- `loop()` – Sensor reading, LCD updates, MQTT publish logic

---

## 🔌 Libraries Required
- `WiFi.h`
- `Wire.h`
- `LiquidCrystal_I2C.h`
- `DHTesp.h`
- `PubSubClient.h`
- `HTTPClient.h` (optional)

Install via **Arduino Library Manager**.

---

## ▶️ How to Run
1. Open the `.ino` file in Arduino IDE or Wokwi
2. Ensure `diagram.json` is present for correct wiring
3. Select **ESP32 Dev Module**
4. Open Serial Monitor (115200 baud)
5. Run the simulation or upload to hardware

---

## 🧪 Testing & Debugging
- Check Serial Monitor for:
  - "WiFi connected"
  - "MQTT connected"
  - Periodic temperature/humidity readings
- Use **MQTT Explorer** and subscribe to:
  ```
  freaktard/esp32/weather
  ```

---

## ✨ Learning Outcomes
- ESP32 WiFi fundamentals
- MQTT vs HTTP communication
- Non-blocking embedded design
- Modular IoT project structure