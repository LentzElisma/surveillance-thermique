#ifndef SENSOR_H
#define SENSOR_H

struct SensorData {
  float temperature;
  float humidity;
  bool is_valid;
};

class DHTSensor {
public:
  void begin();
  SensorData readData();

private:
  SensorData lastData;
};

#endif