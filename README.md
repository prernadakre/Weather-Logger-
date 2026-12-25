# Weather-Logger-
# 🌦️ Weather Logger Using ESP32

## 📌 Project Description
The Weather Logger is an IoT-based environmental monitoring project that measures temperature, humidity, and atmospheric pressure using sensors. It uses an ESP32 microcontroller to collect sensor data and stores the readings in its internal flash memory using Preferences (NVS).

The system records weather information automatically at regular intervals and displays the readings on the Serial Monitor.

## 🎯 Objectives
- Measure environmental temperature.
- Monitor relative humidity.
- Measure atmospheric pressure.
- Store weather readings in ESP32 internal flash memory.
- Provide continuous environmental monitoring.
- Develop a low-cost weather monitoring system.

## 🛠️ Components Required

| Component | Quantity |
|---|---|
| ESP32 DevKit V1 | 1 |
| DHT22 Sensor | 1 |
| BMP180 Pressure Sensor | 1 |
| Jumper Wires | As required |

## 🔌 Circuit Connections

### DHT22 with ESP32

| DHT22 Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| DATA | GPIO 4 |
| GND | GND |

### BMP180 with ESP32

| BMP180 Pin | ESP32 Pin |
|---|---|
| VIN | 3.3V |
| GND | GND |
| SCL | GPIO 22 |
| SDA | GPIO 21 |

## ⚙️ Working Principle

1. The DHT22 sensor measures temperature and humidity.
2. The BMP180 sensor measures atmospheric pressure.
3. ESP32 collects and processes the sensor readings.
4. Weather data is recorded every 2 seconds.
5. The Preferences (NVS) system stores the readings in ESP32 internal flash memory.
6. The Serial Monitor displays live weather information and storage status.

## 💻 Software and Libraries

- Arduino IDE / Wokwi Simulator
- ESP32 Arduino Core
- DHT Sensor Library
- Adafruit Unified Sensor Library
- Adafruit BMP085 Library
- Preferences Library (ESP32 built-in)

## 📊 Sample Output

```text
WEATHER LOGGER

DHT22 initialized!
BMP180 initialized successfully!
ESP32 Flash Storage Ready!

Log Number: 1
Temperature: 28.00 C
Humidity: 65.00 %
Pressure: 1013.25 hPa

Storage Status: SUCCESS
Saved in ESP32 Internal Flash
```

*Note: The values above are illustrative sample readings.*

## 🌍 Applications

- Weather monitoring stations
- Environmental monitoring
- Agriculture and farming
- Climate research
- Smart city applications
- Greenhouse monitoring

## 🚀 Future Scope

- Upload weather data to an IoT cloud platform.
- Add Wi-Fi-based remote monitoring.
- Display readings on an LCD or OLED.
- Generate graphical weather reports.
- Add real-time date and time using an RTC module.

## ✅ Project Outcome

The Weather Logger successfully demonstrates environmental data collection, monitoring, and internal flash storage using ESP32. It provides a simple and cost-effective solution for weather monitoring without requiring an external SD card.

## 👩‍💻 Author

**Prerna Dakre**

Project: Weather Logger  
Platform: Wokwi Simulator  
Controller: ESP32
