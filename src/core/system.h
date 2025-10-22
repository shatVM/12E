#ifndef SYSTEM_H
#define SYSTEM_H

#include <Arduino.h>
#include "../utils/debug.h"
#include "../utils/config.h"

class System {
public:
    static void init();
    static void update();
    static void sleep(unsigned long ms);
    static void deepSleep(unsigned long us);
    static void restart();
    static unsigned long uptime();
private:
    static unsigned long startTime;
};

#endif // SYSTEM_H