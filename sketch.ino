
#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_BMP085.h>
#include <Preferences.h>

// Sensor configuration
#define DHT_PIN 4
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_BMP085 bmp;

// Internal flash storage
Preferences prefs;

const int MAX_RECORDS = 100;

unsigned long previousMillis = 0;
const unsigned long interval = 2000;

unsigned int logCount = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("        WEATHER LOGGER");
  Serial.println("================================");

  // Initialize I2C
  Wire.begin(21, 22);

  // Initialize DHT22
  dht.begin();
  Serial.println("DHT22 initialized!");

  // Initialize BMP180
  if (!bmp.begin()) {
    Serial.println("BMP180 NOT FOUND!");
    while (true) {
      delay(1000);
    }
  }

  Serial.println("BMP180 initialized successfully!");

  // Initialize ESP32 flash storage
  if (!prefs.begin("weather", false)) {
    Serial.println("Storage initialization failed!");
    while (true) {
      delay(1000);
    }
  }

  logCount = prefs.getUInt("count", 0);

  Serial.println("ESP32 Flash Storage Ready!");
  Serial.println("Storage: Preferences (NVS)");

  Serial.print("Previous records: ");
  Serial.println(logCount);

  Serial.println("Weather Logger Ready!");
  Serial.println("Recording every 2 seconds.");
}

void loop() {

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // Read sensors
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();
    float pressure = bmp.readPressure() / 100.0F;

    // Check sensor readings
    if (isnan(temperature) || isnan(humidity) ||
        pressure <= 0) {
      Serial.println("Sensor reading error!");
      return;
    }

    // Create CSV record
    unsigned int nextCount = logCount + 1;

    int slot = (nextCount - 1) % MAX_RECORDS;

    char key[8];
    snprintf(key, sizeof(key), "r%03d", slot);

    String record = String(nextCount) + "," +
                    String(temperature, 2) + "," +
                    String(humidity, 2) + "," +
                    String(pressure, 2);

    // Save record in flash memory
    size_t saved = prefs.putString(key, record);

    if (saved > 0) {

      prefs.putUInt("count", nextCount);
      logCount = nextCount;

      Serial.println();
      Serial.println("--------------------------------");

      Serial.print("Log Number: ");
      Serial.println(logCount);

      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.println(" C");

      Serial.print("Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");

      Serial.print("Pressure: ");
      Serial.print(pressure);
      Serial.println(" hPa");

      Serial.println("Storage Status: SUCCESS");
      Serial.println("Saved in ESP32 Internal Flash");

      Serial.println("--------------------------------");

    } else {
      Serial.println("Storage Status: FAILED");
    }
  }
}
