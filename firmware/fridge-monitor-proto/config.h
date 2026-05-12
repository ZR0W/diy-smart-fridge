#ifndef FRIDGE_CONFIG_H
#define FRIDGE_CONFIG_H

/**
 * DS18B20 OneWire data: digital pin number (Digital header "4", not a PWM ~ pin).
 * I2C for the OLED uses Analog In A4/A5 in software (Wire); do not move those to "digital" holes.
 */
#define ONE_WIRE_BUS 4

/** SSD1306 I2C *chip address* (0x3C or 0x3D — not a pin). SDA/SCL wires: Analog In A4 / A5. */
#define SCREEN_I2C_ADDRESS 0x3C

/** If 1, show Fahrenheit on second line; if 0, show status "OK". */
#define SHOW_FAHRENHEIT 0

#endif
