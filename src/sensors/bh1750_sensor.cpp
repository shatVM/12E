#include "bh1750_sensor.h"
#include <BH1750.h>
#include <Arduino.h>

static BH1750 lightMeter;
static bool initialized = false;

bool bh1750Init()
{
  if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE))
  {
    initialized = true;
    Serial.println("BH1750 initialized");
    return true;
  }
  Serial.println("BH1750 init failed");
  initialized = false;
  return false;
}

float bh1750ReadLux()
{
  if (!initialized)
    return -1;
  return lightMeter.readLightLevel();
}
