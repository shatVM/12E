#ifndef LED_UTILS_H
#define LED_UTILS_H

#include <Arduino.h>

class LEDUtils {
public:
    // Initialize LEDs with pin numbers
    static void init(uint8_t mainPin, uint8_t secondaryPin = 16);
    
    // Start blinking with specified parameters
    // frequency: blinks per second (e.g., 2 = 2 blinks per second)
    // count: number of blinks (0 = stop, -1 = infinite)
    // dutyCycle: LED on time percentage (0-100), default 50%
    // useLed: 0 = main LED, 1 = secondary LED, 2 = both LEDs
    static void startBlink(float frequency, int16_t count = -1, uint8_t dutyCycle = 50, uint8_t useLed = 0);
    
    // Stop blinking
    static void stop();
    
    // Quick patterns
    static void error(uint8_t count = 3);     // Quick error pattern (3 fast blinks)
    static void success(uint8_t count = 1);   // Success pattern (1 long blink)
    static void activity();                    // Show activity (very short blink)
    static void waiting();                     // Slow breathing effect
    
    // Must be called in loop()
    static void update();
    
private:
    static uint8_t _mainPin;
    static uint8_t _secondaryPin;
    static unsigned long _lastUpdate;
    static unsigned long _interval;
    static int16_t _remainingBlinks;
    static bool _currentState;
    static uint8_t _dutyCycle;
    static unsigned long _onTime;
    static unsigned long _offTime;
    static uint8_t _activeLeds;
};

#endif // LED_UTILS_H