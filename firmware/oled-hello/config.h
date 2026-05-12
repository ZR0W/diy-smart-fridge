#ifndef OLED_HELLO_CONFIG_H
#define OLED_HELLO_CONFIG_H

/**
 * I2C *device address* of the OLED chip (not a pin number).
 * Common values: 0x3C or 0x3D — set here as the first try; oled-hello also
 * tries the other address if this one fails.
 *
 * Physical wires (RedBoard / Uno-class, unchanged by this define):
 *   OLED SDA  ->  Analog In header  A4
 *   OLED SCL  ->  Analog In header  A5
 *   OLED VCC  ->  5V (or 3.3 V per module),  GND -> GND
 */
#define SCREEN_I2C_ADDRESS 0x3C

#endif
