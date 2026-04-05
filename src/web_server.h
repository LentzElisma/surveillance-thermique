#ifndef WEB_SERVER_H
#define WEB_SERVER_H
 
#include "sensor.h"
 
class WebServer {
public:
  void begin(const char* ssid, const char* password);
  void handle();
  void updateSensorData(SensorData data);
 
private:
  SensorData lastData;
  void sendHTML();
};
 
#endif