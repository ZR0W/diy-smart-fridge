# diy-smart-fridge

**SparkFun RedBoard** (Arduino-compatible) prototype: read **DS18B20** temperature and show it on a **128×32 SSD1306 I2C OLED**. Later goal: WiFi and phone-friendly access (not in firmware yet).

**Agent / handoff entry point:** [docs/AI-CONTEXT.md](docs/AI-CONTEXT.md)

## Phases

| Phase | Scope |
|-------|--------|
| **1** | Breadboard: RedBoard + OLED + DS18B20; sketches in [firmware/](firmware/). |
| **2** | WiFi (ESP32 migration or AVR board + module) and serving data to a phone. |

## Wiring summary (RedBoard / Uno-style headers)

| Signal | Physical pin (RedBoard / Uno-class) |
|--------|-----------------------------------|
| OLED SDA | **Analog In** block, **A4** (I2C / `Wire` SDA — same pin as ADC channel 4) |
| OLED SCL | **Analog In** block, **A5** (I2C / `Wire` SCL — same pin as ADC channel 5) |
| OLED VCC / GND | **5V** (or 3.3 V) / **GND** |
| DS18B20 DQ | **Digital** block, **4** (no `~`; not a PWM pin; set `ONE_WIRE_BUS` in `firmware/fridge-monitor-proto/config.h`) |
| DS18B20 VCC / GND | **5V** / **GND** |

If the OLED stays blank, run [firmware/i2c-scanner](firmware/i2c-scanner/) and set `SCREEN_I2C_ADDRESS` in `config.h` to **0x3C** or **0x3D**.

Full **connection schematics** (block diagram + ASCII wiring): [docs/HARDWARE.md](docs/HARDWARE.md#schematics-how-everything-connects).

## Docs

| File | Contents |
|------|----------|
| [docs/AI-CONTEXT.md](docs/AI-CONTEXT.md) | Must-read for tools and collaborators |
| [docs/HARDWARE.md](docs/HARDWARE.md) | BOM, schematics, pin map, Amazon ASINs |
| [docs/FIRMWARE.md](docs/FIRMWARE.md) | IDE, libraries, PC requirements |
| [docs/STATUS.md](docs/STATUS.md) | Checklist and last known good |

## Firmware

Open in Arduino IDE: `firmware/fridge-monitor-proto/fridge-monitor-proto.ino` (main) or `firmware/i2c-scanner/i2c-scanner.ino` (I2C address).
