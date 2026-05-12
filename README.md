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

If the OLED stays blank, use [docs/VALIDATION.md](docs/VALIDATION.md) (try **oled-hello** and **i2c-scanner**). Set `SCREEN_I2C_ADDRESS` in `fridge-monitor-proto/config.h` to **0x3C** or **0x3D** to match what works.

Full **connection schematics** (block diagram + ASCII wiring): [docs/HARDWARE.md](docs/HARDWARE.md#schematics-how-everything-connects).

## Docs

| File | Contents |
|------|----------|
| [docs/AI-CONTEXT.md](docs/AI-CONTEXT.md) | Must-read for tools and collaborators |
| [docs/HARDWARE.md](docs/HARDWARE.md) | BOM, schematics, pin map, Amazon ASINs |
| [docs/FIRMWARE.md](docs/FIRMWARE.md) | IDE, libraries, PC requirements |
| [docs/VALIDATION.md](docs/VALIDATION.md) | Bring-up order: board-alive → i2c-scanner → oled-hello → oled-selftest → proto |

## Firmware

Open in Arduino IDE: see [firmware/README.md](firmware/README.md). **OLED tests:** `firmware/oled-hello/` (static) and `firmware/oled-selftest/` (cycling patterns). Full prototype → `firmware/fridge-monitor-proto/`.
