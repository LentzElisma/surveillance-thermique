#include <Arduino.h>
#include "config.h"
#include "sensor.h"
#include "web_server.h"

DHTSensor sensor;
ThermoServer webServer;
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
  
  // Démarre le serveur HTTP
  webServer.begin(WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastSensorReadTime >= SENSOR_READ_INTERVAL) {
    lastSensorReadTime = currentTime;

    currentData = sensor.readData();

    if (currentData.is_valid) {
      // Alerte température
      if (currentData.temperature > TEMP_MAX) {
        digitalWrite(LED_TEMP_PIN, HIGH);
        Serial.println("ALERTE TEMP!");
      } else {
        digitalWrite(LED_TEMP_PIN, LOW);
      }

      // Alerte humidité
      if (currentData.humidity > HUMIDITY_MAX) {
        digitalWrite(LED_HUMIDITY_PIN, HIGH);
        Serial.println("ALERTE HUMIDITÉ!");
      } else {
        digitalWrite(LED_HUMIDITY_PIN, LOW);
      }

      // Affiche
      Serial.print("Temp: ");
      Serial.print(currentData.temperature);
      Serial.print("°C | Humidité: ");
      Serial.print(currentData.humidity);
      Serial.println("%");
      
      // Met à jour le serveur web
      webServer.updateSensorData(currentData);
    } else {
      Serial.println("Erreur capteur");
    }
  }

  // Gère les requêtes HTTP
  webServer.handle();

  delay(100);
}