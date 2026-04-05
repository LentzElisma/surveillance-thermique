#include "web_server.h"
#include "config.h"
#include <WiFi.h>


WiFiServer wifiServer(80);

void ThermoServer::begin(const char* ssid, const char* password) {
  Serial.println("\n[WiFi] Connexion...");
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[WiFi] Connecté !");
    Serial.print("[WiFi] IP : ");
    Serial.println(WiFi.localIP());
    
    wifiServer.begin();
    Serial.println("[HTTP] Serveur démarré");
  } else {
    Serial.println("\n[WiFi] Erreur connexion");
  }
}

void ThermoServer::handle() {
  WiFiClient client = wifiServer.available();
  
  if (client) {
    String request = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        request += c;
        
        if (request.endsWith("\r\n\r\n")) {
          break;
        }
      }
    }
    
    // Envoie la réponse HTTP
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html; charset=UTF-8");
    client.println("Connection: close");
    client.println();
    
    // Page HTML
    client.println("<!DOCTYPE html>");
    client.println("<html lang='fr'>");
    client.println("<head>");
    client.println("<meta charset='UTF-8'>");
    client.println("<meta http-equiv='refresh' content='2'>");
    client.println("<meta name='viewport' content='width=device-width, initial-scale=1.0'>");
    client.println("<title>Surveillance Thermique</title>");
    client.println("<style>");
    client.println("body { font-family: Arial, sans-serif; text-align: center; background: #f0f0f0; }");
    client.println("h1 { color: #333; }");
    client.println(".container { background: white; border-radius: 10px; padding: 20px; margin: 20px auto; width: 80%; max-width: 600px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }");
    client.println(".data { font-size: 24px; margin: 15px 0; }");
    client.println(".temp { color: #d9534f; }");
    client.println(".humidity { color: #0275d8; }");
    client.println(".label { font-size: 14px; color: #666; }");
    client.println("</style>");
    client.println("</head>");
    client.println("<body>");
    client.println("<div class='container'>");
    client.println("<h1>Surveillance Thermique</h1>");
    
    if (lastData.is_valid) {
      client.println("<div class='data'>");
      client.println("<div class='label'>Température</div>");
      client.print("<div class='temp'>");
      client.print(lastData.temperature);
      client.println("°C</div>");
      client.println("</div>");
      
      client.println("<div class='data'>");
      client.println("<div class='label'>Humidité</div>");
      client.print("<div class='humidity'>");
      client.print(lastData.humidity);
      client.println("%</div>");
      client.println("</div>");
      
      client.println("<div class='data'>");
      if (lastData.temperature > TEMP_MAX) {
        client.println("<span style='color: red;'>⚠️ Alerte Température</span>");
      }
      if (lastData.humidity > HUMIDITY_MAX) {
        client.println("<span style='color: orange;'>⚠️ Alerte Humidité</span>");
      }
      client.println("</div>");
    } else {
      client.println("<p style='color: red;'>Erreur : données invalides</p>");
    }
    
    client.println("<p style='margin-top: 30px; font-size: 12px; color: #999;'>Rafraîchir la page pour mettre à jour</p>");
    client.println("</div>");
    client.println("</body>");
    client.println("</html>");
    
    delay(10);
    client.stop();
  }
}

void ThermoServer::updateSensorData(SensorData data) {
  lastData = data;
}