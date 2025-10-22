#include "battery.h"
#include <Arduino.h>

const float VOLTAGE_DIVIDER = 2.0; // adjust to your resistor divider

float readBatteryVoltage()
{
  int raw = analogRead(A0);
  float v = (raw / 1023.0f) * 3.3f * VOLTAGE_DIVIDER;
  return v;
}
