#include "sensor.h"
#include "config.h"
#include "DHT.h"

DHT dht(DHT_PIN, DHT_TYPE);

void DHTSensor::begin() {
  dht.begin();
}

SensorData DHTSensor::readData() {
  SensorData data;
  
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  
  if (isnan(h) || isnan(t)) {
    data.is_valid = false;
    data.temperature = 0.0;
    data.humidity = 0.0;
    return data;
  }
  
  data.temperature = t;
  data.humidity = h;
  data.is_valid = true;
  
  lastData = data;
  return data;
}