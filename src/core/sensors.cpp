#include <Arduino.h>
#include <Wire.h>
#include <ESP8266WiFi.h>
#include "sensors.h"
#include "../sensors/aht10_sensor.h"
#include "../sensors/bh1750_sensor.h"
#include "../sensors/dht_sensor.h"
#include "../utils/battery.h"
#include "../network/http_client.h"
#include "../utils/debug.h"

void sensorsInit()
{
  Wire.begin();
  ahtInit();
  bh1750Init();
  dhtInit();
}

String collectData()
{
  String json = "{";
  json += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
  json += "\"uptime_ms\":" + String(millis());
  json += ",\"rssi_dbm\":" + String(WiFi.RSSI());

  // BH1750
  float lux = bh1750ReadLux();
  if (lux >= 0)
    json += ",\"lux\":" + String(lux);
  else
    json += ",\"lux\":null";

  // AHT10
  float aht_t, aht_h;
  if (ahtRead(aht_t, aht_h))
  {
    json += ",\"temperature_aht_c\":" + String(aht_t);
    json += ",\"humidity_aht_pct\":" + String(aht_h);
  }
  else
  {
    json += ",\"temperature_aht_c\":null";
    json += ",\"humidity_aht_pct\":null";
  }

  // DHT
  float dht_t, dht_h;
  if (dhtRead(dht_t, dht_h))
  {
    json += ",\"temperature_dht_c\":" + String(dht_t);
    json += ",\"humidity_dht_pct\":" + String(dht_h);
  }
  else
  {
    json += ",\"temperature_dht_c\":null";
    json += ",\"humidity_dht_pct\":null";
  }

  float batt = readBatteryVoltage();
  json += ",\"battery_v\":" + String(batt, 3);
  json += ",\"device\":\"esp8266_12E\"";
  json += "}";
  return json;
}

bool sendData(const String &json, int retries, unsigned long retryDelayMs)
{
  
  for (int attempt = 0; attempt <= retries; ++attempt)
  {
    Serial.print("Attempt ");
    Serial.print(attempt + 1);
    Serial.println(" to send data...");
    bool ok = sendJsonData(json);
    if (ok)
      return true;
    if (attempt < retries)
    {
      Serial.print("Retrying in ");
      Serial.print(retryDelayMs);
      Serial.println(" ms");
      delay(retryDelayMs);
    }
  }
  return false;
}
