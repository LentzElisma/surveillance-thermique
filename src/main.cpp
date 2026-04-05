#include <Arduino.h>
#include "config.h"
#include "sensor.h"

DHTSensor sensor;
SensorData currentData;
unsigned long lastSensorReadTime = 0;

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  delay(2000);

  pinMode(LED_TEMP_PIN, OUTPUT);
  pinMode(LED_HUMIDITY_PIN, OUTPUT);

  digitalWrite(LED_TEMP_PIN, LOW);
  digitalWrite(LED_HUMIDITY_PIN, LOW);

  sensor.begin();

  Serial.println("\n=== SURVEILLANCE THERMIQUE ===\n");
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastSensorReadTime >= SENSOR_READ_INTERVAL) {
    lastSensorReadTime = currentTime;

    currentData = sensor.readData();

    if (currentData.is_valid) {
      if (currentData.temperature > TEMP_MAX) {
        digitalWrite(LED_TEMP_PIN, HIGH);
        Serial.println("ALERTE TEMP!");
      } else {
        digitalWrite(LED_TEMP_PIN, LOW);
      }

      if (currentData.humidity > HUMIDITY_MAX) {
        digitalWrite(LED_HUMIDITY_PIN, HIGH);
        Serial.println("ALERTE HUMIDITÉ!");
      } else {
        digitalWrite(LED_HUMIDITY_PIN, LOW);
      }

      Serial.print("Temp: ");
      Serial.print(currentData.temperature);
      Serial.print("°C | Humidité: ");
      Serial.print(currentData.humidity);
      Serial.println("%");
    } else {
      Serial.println("Erreur capteur");
    }
  }

  delay(100);
}