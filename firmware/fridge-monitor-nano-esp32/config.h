#ifndef FRIDGE_NANO_ESP32_CONFIG_H
#define FRIDGE_NANO_ESP32_CONFIG_H

/** DS18B20 OneWire data pin (3.3 V GPIO). */
#define ONE_WIRE_BUS 4

/** SSD1306 I2C address (0x3C or 0x3D). */
#define SCREEN_I2C_ADDRESS 0x3C

#define SHOW_FAHRENHEIT 0

/** Milliseconds between HTTP POSTs to the PC. */
#define POST_INTERVAL_MS 10000UL

/** HTTP path on Flask (must match pc_receiver/app.py). */
#define FLASK_PATH "/reading"

#endif
