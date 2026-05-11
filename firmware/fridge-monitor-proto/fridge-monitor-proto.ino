/**
 * Phase 1: DS18B20 + SSD1306 I2C OLED (128x32) on SparkFun RedBoard / Uno-class AVR.
 * I2C: Wire uses Analog In A4 (SDA) and A5 (SCL). OneWire: digital pin 4 by default (see config.h; not a PWM ~ pin).
 * Libraries: Adafruit SSD1306, Adafruit GFX, OneWire, DallasTemperature.
 */

#include "config.h"

#include <stdio.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

static void drawSensorFault() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Sensor fault"));
  display.println(F("Check DQ / power"));
  display.setCursor(0, 24);
  char pinHint[22];
  snprintf(pinHint, sizeof pinHint, "OneWire pin %d", ONE_WIRE_BUS);
  display.println(pinHint);
  display.display();
}

void setup() {
  Serial.begin(115200);
  sensors.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_I2C_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;) {
      delay(1000);
    }
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Fridge proto"));
  display.display();
  delay(800);
}

void loop() {
  sensors.requestTemperatures();
  const float c = sensors.getTempCByIndex(0);

  if (c == DEVICE_DISCONNECTED_C) {
    Serial.println(F("DS18B20 disconnected"));
    drawSensorFault();
    delay(1000);
    return;
  }

  Serial.print(F("Temp C: "));
  Serial.println(c);

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(c, 1);
  display.println(F(" C"));

  display.setTextSize(1);
  display.setCursor(0, 24);
#if SHOW_FAHRENHEIT
  display.print(sensors.toFahrenheit(c), 1);
  display.println(F(" F"));
#else
  display.println(F("OK"));
#endif
  display.display();

  delay(1000);
}
