#include <Arduino.h>
#include "system.h"
#include "core/sensors.h"
#include "network/wifi.h"
#include "network/http_client.h"
#include "utils/config.h"
#include "utils/debug.h"
#include "utils/led_utils.h"
#include "utils/console_utils.h"

// Світлодіоди на платі
const int mainLedPin = 2;    // Синій світлодіод на GPIO2 (D4)
const int secondLedPin = 16; // Синьо-зелений світлодіод на GPIO16 (D0)

void setup()
{
  ConsoleUtils::init();
  LEDUtils::init(mainLedPin, secondLedPin);

  ConsoleUtils::printHeader("Ініціалізація системи");
  
  // WiFi підключення
  ConsoleUtils::printSection("WiFi з'єднання");
  ConsoleUtils::printProgress("Спроба підключення до WiFi...");
  LEDUtils::waiting();
  
  bool connected = connectToWiFi();
  if (connected) {
    ConsoleUtils::printSuccess("WiFi підключено успішно!");
    LEDUtils::success();
  } else {
    ConsoleUtils::printError("Помилка підключення до WiFi!");
    LEDUtils::error();
  }

  // Ініціалізація сенсорів
  ConsoleUtils::printSection("Ініціалізація сенсорів");
  ConsoleUtils::printProgress("Налаштування сенсорів...");
  
  sensorsInit();
  ConsoleUtils::printSuccess("Сенсори ініціалізовано успішно!");
  LEDUtils::success(2);
}

void loop()
{
  System::update();
  LEDUtils::update();

  static unsigned long lastSensorRead = 0;
  unsigned long currentMillis = millis();

  // Зчитування та відправка даних з інтервалом
  if (currentMillis - lastSensorRead >= SENSOR_READ_INTERVAL)
  {
    lastSensorRead = currentMillis;
    ConsoleUtils::printSection("Цикл зчитування даних");

    // Збір даних з сенсорів
    ConsoleUtils::printProgress("Зчитування даних з сенсорів...");
    LEDUtils::activity(); // Короткі спалахи під час зчитування
    
    String json = collectData();
    ConsoleUtils::printInfo("Дані зібрано успішно");
    // Print raw JSON only
    Serial.println(json);
    
    // Відправка даних
    ConsoleUtils::printProgress("Відправка даних на сервер...");
    LEDUtils::waiting(); // Повільне мерехтіння під час відправки
    bool ok = sendData(json, 2, 2000);
    if (ok) {
      ConsoleUtils::printSuccess("Дані успішно відправлено!");
      LEDUtils::success(1);
    } else {
      ConsoleUtils::printError("Помилка відправки даних!");
      LEDUtils::error(1);
    }
    
    ConsoleUtils::printInfo("Очікування наступного циклу...\n");
  }

  // Allow for system tasks
  // Allow for system tasks and handle serial commands
  ConsoleUtils::parseSerialCommands();
  yield();
}
