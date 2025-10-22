#include "http_client.h"
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <ESP8266WiFi.h>
#include <Arduino.h>

const char* serverUrl = "https://api-esp-tnww.onrender.com/upload";

bool sendJsonData(const String &json)
{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("WiFi не підключено, пропускаю відправку");
    return false;
  }

  std::unique_ptr<BearSSL::WiFiClientSecure> client(new BearSSL::WiFiClientSecure);
  client->setInsecure();

  HTTPClient https;
  Serial.print("POST ");
  Serial.println(serverUrl);

  if (https.begin(*client, serverUrl))
  {
    https.addHeader("Content-Type", "application/json");
    int httpCode = https.POST(json);
    if (httpCode > 0)
    {
      Serial.print("HTTP code: ");
      Serial.println(httpCode);
      String payload = https.getString();
      Serial.print("Response: ");
      Serial.println(payload);
      https.end();
      return (httpCode >= 200 && httpCode < 300);
    }
    else
    {
      Serial.print("POST failed, error: ");
      Serial.println(https.errorToString(httpCode).c_str());
      https.end();
      return false;
    }
  }
  else
  {
    Serial.println("Не вдалося ініціалізувати з'єднання HTTPS");
    return false;
  }
}
