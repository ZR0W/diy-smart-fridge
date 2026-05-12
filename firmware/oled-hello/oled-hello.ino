/**
 * OLED-only validation: 128x32 SSD1306 over I2C (Analog In A4=SDA, A5=SCL).
 * No temperature sensor. Shows a static message if init succeeds.
 * Libraries: Adafruit SSD1306, Adafruit GFX.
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
    Serial.println(F("SSD1306 init failed at 0x3C and 0x3D."));
    Serial.println(F("Check VCC, GND, SDA->A4, SCL->A5. Run i2c-scanner."));
    for (;;) {
      delay(1000);
    }
  }

  Serial.print(F("SSD1306 OK at 0x"));
  Serial.println(addr, HEX);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("OLED hello"));
  display.println(F("If you see this,"));
  display.setCursor(0, 24);
  display.print(F("I2C 0x"));
  if (addr < 16) {
    display.print('0');
  }
  display.println(addr, HEX);
  display.display();
}

void loop() {
  // Static screen; nothing to do. Optional heartbeat on Serial.
  static uint32_t last;
  const uint32_t now = millis();
  if (now - last >= 5000UL) {
    last = now;
    Serial.println(F("oled-hello: still running"));
  }
}
