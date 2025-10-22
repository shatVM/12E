#include "led_utils.h"

uint8_t LEDUtils::_mainPin = 0;
uint8_t LEDUtils::_secondaryPin = 0;
unsigned long LEDUtils::_lastUpdate = 0;
unsigned long LEDUtils::_interval = 0;
int16_t LEDUtils::_remainingBlinks = 0;
bool LEDUtils::_currentState = false;
uint8_t LEDUtils::_dutyCycle = 50;
unsigned long LEDUtils::_onTime = 0;
unsigned long LEDUtils::_offTime = 0;
uint8_t LEDUtils::_activeLeds = 0;

void LEDUtils::init(uint8_t mainPin, uint8_t secondaryPin) {
    _mainPin = mainPin;
    _secondaryPin = secondaryPin;
    
    pinMode(_mainPin, OUTPUT);
    pinMode(_secondaryPin, OUTPUT);
    
    digitalWrite(_mainPin, LOW);
    digitalWrite(_secondaryPin, LOW);
}

void LEDUtils::startBlink(float frequency, int16_t count, uint8_t dutyCycle, uint8_t useLed) {
    _dutyCycle = constrain(dutyCycle, 0, 100);
    _activeLeds = useLed;
    
    // Calculate on and off times based on frequency and duty cycle
    unsigned long totalPeriod = 1000.0f / frequency;
    _onTime = (totalPeriod * _dutyCycle) / 100;
    _offTime = totalPeriod - _onTime;
    
    _remainingBlinks = count;
    _currentState = false;
    _lastUpdate = millis();
    
    // Start with LEDs off
    if (_activeLeds == 0 || _activeLeds == 2) digitalWrite(_mainPin, LOW);
    if (_activeLeds == 1 || _activeLeds == 2) digitalWrite(_secondaryPin, LOW);
}

void LEDUtils::stop() {
    _remainingBlinks = 0;
    digitalWrite(_mainPin, LOW);
    digitalWrite(_secondaryPin, LOW);
}

void LEDUtils::error(uint8_t count) {
    // Швидке потрійне мерехтіння для помилки
    startBlink(4.0f, count * 3, 30, 0);  // тільки синій LED, швидко і коротко
}

void LEDUtils::success(uint8_t count) {
    // Одне довге світіння з синього та зеленого
    startBlink(1.0f, count, 80, 2);  // обидва LED, довге світіння
}

void LEDUtils::activity() {
    // Швидкий спалах синього LED
    startBlink(4.0f, 2, 40, 0);  // два швидких спалахи
}

void LEDUtils::waiting() {
    // Повільне чергування синього та зеленого
    startBlink(1.0f, -1, 50, 2);  // обидва LED, плавне мерехтіння
}

void LEDUtils::update() {
    if (_remainingBlinks == 0) {
        return;
    }
    
    unsigned long now = millis();
    
    if (_currentState) {
        // LEDs are ON
        if (now - _lastUpdate >= _onTime) {
            _currentState = false;
            if (_activeLeds == 0 || _activeLeds == 2) digitalWrite(_mainPin, LOW);
            if (_activeLeds == 1 || _activeLeds == 2) digitalWrite(_secondaryPin, LOW);
            _lastUpdate = now;
            
            // Decrement blink count if not infinite (-1)
            if (_remainingBlinks > 0) {
                _remainingBlinks--;
            }
        }
    } else {
        // LEDs are OFF
        if (_remainingBlinks != 0 && now - _lastUpdate >= _offTime) {
            _currentState = true;
            if (_activeLeds == 0 || _activeLeds == 2) digitalWrite(_mainPin, HIGH);
            if (_activeLeds == 1 || _activeLeds == 2) digitalWrite(_secondaryPin, HIGH);
            _lastUpdate = now;
        }
    }
}