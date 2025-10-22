#include "aht10_sensor.h"
#include <Adafruit_AHTX0.h>
#include <Arduino.h>

static Adafruit_AHTX0 aht;
static bool initialized = false;

bool ahtInit()
{
  if (aht.begin())
  {
    initialized = true;
    Serial.println("AHT10 initialized");
    return true;
  }
  else
  {
    Serial.println("AHT10 init failed");
    initialized = false;
    return false;
  }
}

bool ahtRead(float &temperature, float &humidity)
{
  if (!initialized)
    return false;
  sensors_event_t hum, temp;
  if (aht.getEvent(&hum, &temp) == 0)
  {
    temperature = temp.temperature;
    humidity = hum.relative_humidity;
    return true;
  }
  return false;
}
