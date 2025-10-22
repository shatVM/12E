#include "dht_sensor.h"
#include <DHT.h>
#include <Arduino.h>

#ifndef DHTPIN
#define DHTPIN D4
#endif
#ifndef DHTTYPE
#define DHTTYPE DHT11
#endif

static DHT dht(DHTPIN, DHTTYPE);
static bool initialized = false;

bool dhtInit()
{
  dht.begin();
  initialized = true;
  Serial.println("DHT initialized");
  return true;
}

bool dhtRead(float &temperature, float &humidity)
{
  if (!initialized)
    return false;
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t))
    return false;
  temperature = t;
  humidity = h;
  return true;
}
