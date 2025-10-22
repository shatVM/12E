#include "wifi.h"
#include <ESP8266WiFi.h>
#include <Arduino.h>

bool connectToWiFi()
{
  const char* ssid = "FreeZSTU";
  const char* password = "";
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  
  int attempts = 0;
  const int maxAttempts = 20; // 10 seconds total (20 * 500ms)
  
  while (WiFi.status() != WL_CONNECTED && attempts < maxAttempts)
  {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("WiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    return true;
  }
  
  Serial.println();
  Serial.println("WiFi connection failed!");
  return false;
}
