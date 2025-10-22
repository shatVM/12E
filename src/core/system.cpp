#include "system.h"

unsigned long System::startTime = 0;

void System::init() {
    startTime = millis();
    DEBUG_BEGIN(SERIAL_BAUD);
    DEBUG_PRINTLN("System initialized");
}

void System::update() {
    // System level updates can go here
}

void System::sleep(unsigned long ms) {
    delay(ms);
}

void System::deepSleep(unsigned long us) {
    ESP.deepSleep(us);
}

void System::restart() {
    ESP.restart();
}

unsigned long System::uptime() {
    return millis() - startTime;
}