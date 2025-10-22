#ifndef DEBUG_H
#define DEBUG_H

#include "config.h"
#include <Arduino.h>

#if DEBUG_ENABLED
    #ifndef DEBUG_PRINT
        #define DEBUG_PRINT(x) Serial.print(x)
    #endif
    #ifndef DEBUG_PRINTLN
        #define DEBUG_PRINTLN(x) Serial.println(x)
    #endif
    #ifndef DEBUG_BEGIN
        #define DEBUG_BEGIN(speed) Serial.begin(speed)
    #endif
#else
    #ifndef DEBUG_PRINT
        #define DEBUG_PRINT(x)
    #endif
    #ifndef DEBUG_PRINTLN
        #define DEBUG_PRINTLN(x)
    #endif
    #ifndef DEBUG_BEGIN
        #define DEBUG_BEGIN(speed)
    #endif
#endif

#endif // DEBUG_H