#include <Wire.h>
#include <Adafruit_AHTX0.h>

Adafruit_AHTX0 aht;

void setup() {
  Serial.begin(115200);
  Wire.begin(D2, D1); // SDA=D2, SCL=D1

  if (!aht.begin()) {
    Serial.println("Could not find AHT sensor!");
    while (1) delay(10);
  }
  Serial.println("AHT10 sensor ready");
}

void loop() {
  // sensors_event_t humidity, temp;
  // aht.getEvent(&humidity, &temp); // отримуємо дані

  // Serial.print("Temperature: ");
  // Serial.print(temp.temperature);
  // Serial.print(" °C, Humidity: ");
  // Serial.print(humidity.relative_humidity);
  Serial.println(" %");

  delay(2000);
}
