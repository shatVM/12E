#pragma once
#include <Arduino.h>

void sensorsInit();
String collectData();
bool sendData(const String &json, int retries = 2, unsigned long retryDelayMs = 2000);
