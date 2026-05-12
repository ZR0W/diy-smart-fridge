# AI context — start here

Read this file first when continuing work on this repository.

## Goal

Prototype a **SparkFun RedBoard** (Arduino-compatible) fridge temperature readout: **DS18B20** → serial + **SSD1306 I2C OLED (128×32)**. Later phases may add WiFi (not implemented in current firmware).

## Current phase

**Phase 1:** Breadboard prototype on SparkFun RedBoard. See [STATUS.md](STATUS.md) for checklist and last-known-good.

## Hardware (do not assume)

| Item | Detail |
|------|--------|
| MCU | SparkFun RedBoard (ATmega328P). **I2C:** **Analog In** holes **A4** (SDA) and **A5** (SCL). **OneWire:** **Digital** hole **4** (no `~`). Details: [HARDWARE.md](HARDWARE.md). |
| OLED | 0.91" I2C, **128×32**, **SSD1306**, 3.3–5 V. ASIN [B0D2NMWYQP](https://www.amazon.com/dp/B0D2NMWYQP). |
| Sensor | **DS18B20** module + probe (OneWire). ASIN [B09NVWNGLQ](https://www.amazon.com/dp/B09NVWNGLQ). Verify silkscreen; if not DS18B20, firmware and libraries change. |
| I2C address | Often **0x3C**; some modules **0x3D**. Use [firmware/i2c-scanner](../firmware/i2c-scanner/) if the display is blank or garbage. |
| OneWire data pin | Default: **digital pin 4** (not a PWM `~` pin) — `ONE_WIRE_BUS` in [config.h](../firmware/fridge-monitor-proto/config.h); [HARDWARE.md](HARDWARE.md) has schematics. |

## Firmware entry points

| Path | Role |
|------|------|
| [firmware/fridge-monitor-proto/](../firmware/fridge-monitor-proto/) | Main Phase 1 sketch. |
| [firmware/oled-hello/](../firmware/oled-hello/) | OLED static hello; tries 0x3C / 0x3D. |
| [firmware/oled-selftest/](../firmware/oled-selftest/) | OLED pattern cycle (invert, fill, lines, text) — functional test. |
| [firmware/board-alive/](../firmware/board-alive/) | No wiring: Serial + LED blink sanity check. |
| [firmware/i2c-scanner/](../firmware/i2c-scanner/) | I2C address bring-up only. |

## Libraries

Listed with install method in [FIRMWARE.md](FIRMWARE.md).

## Docs map

| File | Purpose |
|------|--------|
| [STATUS.md](STATUS.md) | Living checklist, blockers. |
| [HARDWARE.md](HARDWARE.md) | Pin map, BOM links. |
| [FIRMWARE.md](FIRMWARE.md) | IDE, board package, libraries, software requirements. |
| [VALIDATION.md](VALIDATION.md) | Helper sketch order for debugging display and I2C. |
