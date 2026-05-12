#ifndef OLED_SELFTEST_CONFIG_H
#define OLED_SELFTEST_CONFIG_H

/** First I2C *chip address* to try (0x3C or 0x3D — not a pin). Wires: SDA->A4, SCL->A5. */
#define SCREEN_I2C_ADDRESS 0x3C

/** Time each test pattern stays on screen (ms). */
#define STEP_MS 2000U

#endif
