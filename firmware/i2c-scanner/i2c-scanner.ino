/*
 * I2C scanner — SparkFun RedBoard / Uno-class ATmega328P
 * Default Wire: SDA = Analog In A4, SCL = Analog In A5.
 * Use this to find your SSD1306 OLED address (commonly 0x3C or 0x3D).
 */

#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(115200);
  delay(500);  // allow serial monitor to attach after reset
  Serial.println(F("start"));
  Serial.println(F("I2C scanner"));
}

void loop() {
  uint8_t found = 0;
  Serial.println(F("Scanning..."));
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    uint8_t err = Wire.endTransmission();
    if (err == 0) {
      Serial.print(F("Device at 0x"));
      if (addr < 16) {
        Serial.print('0');
      }
      Serial.println(addr, HEX);
      found++;
    }
  }
  if (found == 0) {
    Serial.println(F("No I2C devices found. SDA->Analog In A4, SCL->A5, power, GND."));
  }
  Serial.println();
  delay(3000);
}
