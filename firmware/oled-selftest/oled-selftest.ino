/**
 * OLED functional self-test for the project display: 128x32 SSD1306 I2C
 * (Analog In A4 = SDA, A5 = SCL). Cycles through patterns to verify
 * pixels, inversion, geometry, and text — no DS18B20.
 * Libraries: Adafruit SSD1306, Adafruit GFX.
 *
 * Serial Monitor @ 115200 prints the active step name.
 */

#include "config.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

static bool tryInit(uint8_t addr) {
  return display.begin(SSD1306_SWITCHCAPVCC, addr);
}

static void drawStep(uint8_t step) {
  display.invertDisplay(false);
  display.setTextColor(SSD1306_WHITE);

  switch (step) {
    case 0: {
      display.clearDisplay();
      display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
      display.setTextSize(1);
      display.setCursor(4, 4);
      display.println(F("SSD1306"));
      display.setCursor(4, 14);
      display.println(F("128x32 I2C"));
      display.setCursor(4, 24);
      display.print(F("step "));
      display.print(step);
      break;
    }
    case 1: {
      // All pixels on (visibility / dead-pixel check)
      display.fillScreen(SSD1306_WHITE);
      break;
    }
    case 2: {
      display.fillScreen(SSD1306_BLACK);
      display.drawLine(0, 8, 127, 8, SSD1306_WHITE);
      display.drawLine(0, 16, 127, 16, SSD1306_WHITE);
      display.drawLine(0, 24, 127, 24, SSD1306_WHITE);
      display.setTextSize(1);
      display.setCursor(0, 0);
      display.println(F("lines"));
      break;
    }
    case 3: {
      display.clearDisplay();
      display.setTextSize(1);
      display.setCursor(0, 10);
      display.println(F("inverted"));
      display.display();
      display.invertDisplay(true);
      return;  // invert after first RAM push
    }
    case 4: {
      display.invertDisplay(false);
      display.clearDisplay();
      display.setTextSize(2);
      display.setCursor(44, 8);
      display.print(F("OK"));
      break;
    }
    default: {
      display.clearDisplay();
      for (int x = 0; x < SCREEN_WIDTH; x += 16) {
        display.fillRect(x, 0, 8, SCREEN_HEIGHT, SSD1306_WHITE);
      }
      display.setTextSize(1);
      display.setCursor(0, 0);
      display.print(F("bars"));
      break;
    }
  }
  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(500);

  uint8_t addr = SCREEN_I2C_ADDRESS;
  bool ok = tryInit(addr);
  if (!ok && addr == 0x3C) {
    addr = 0x3D;
    ok = tryInit(addr);
  } else if (!ok && addr == 0x3D) {
    addr = 0x3C;
    ok = tryInit(addr);
  }

  if (!ok) {
    Serial.println(F("SSD1306 init failed 0x3C/0x3D"));
    for (;;) {
      delay(1000);
    }
  }
  Serial.print(F("oled-selftest @ 0x"));
  Serial.println(addr, HEX);
}

void loop() {
  static const char *const labels[] = {
    "frame + text",
    "fill all ON",
    "horizontal lines",
    "invert mode",
    "big OK",
    "vertical bars",
  };
  const uint8_t n = sizeof labels / sizeof labels[0];

  static uint8_t step;
  static uint32_t tNext;

  const uint32_t now = millis();
  if (now >= tNext) {
    drawStep(step);
    Serial.print(F("step "));
    Serial.print(step);
    Serial.print(F(": "));
    Serial.println(labels[step]);
    step = (step + 1U) % n;
    tNext = now + STEP_MS;
  }
}
