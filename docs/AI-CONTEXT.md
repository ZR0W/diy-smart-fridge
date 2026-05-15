# AI context — start here

Read this file first when continuing work on this repository.

## Goal

Fridge temperature readout: **DS18B20** + **SSD1306 I2C OLED (128×32)**.

- **Phase 1:** **SparkFun RedBoard** (AVR) — local display only; [firmware/fridge-monitor-proto/](../firmware/fridge-monitor-proto/).
- **Phase 2:** **Arduino Nano ESP32** — same sensors (3.3 V wiring); **HTTP POST** JSON to a **Flask** app on the LAN ([pc_receiver/](../pc_receiver/)); [firmware/fridge-monitor-nano-esp32/](../firmware/fridge-monitor-nano-esp32/).

## Current phase

Use [STATUS.md](STATUS.md) for checklist. Pick the doc row that matches your board:

| Board | Hardware doc | Main firmware |
|-------|----------------|---------------|
| RedBoard / Uno-class | [HARDWARE.md](HARDWARE.md) | [fridge-monitor-proto](../firmware/fridge-monitor-proto/) |
| Nano ESP32 | [HARDWARE_NANO_ESP32.md](HARDWARE_NANO_ESP32.md) | [fridge-monitor-nano-esp32](../firmware/fridge-monitor-nano-esp32/) |

## Hardware (do not assume)

| Item | Detail |
|------|--------|
| Phase 1 MCU | SparkFun RedBoard (ATmega328P). I2C **Analog In A4/A5**; OneWire **digital 4**. [HARDWARE.md](HARDWARE.md). |
| Phase 2 MCU | **Arduino Nano ESP32** — **3.3 V only** on GPIO; **no 5 V pin** for breadboard; OLED/sensor **VCC → 3.3 V**. I2C **A4/A5**; OneWire default **D4**. [HARDWARE_NANO_ESP32.md](HARDWARE_NANO_ESP32.md). |
| OLED | 0.91" I2C **128×32** **SSD1306**. ASIN [B0D2NMWYQP](https://www.amazon.com/dp/B0D2NMWYQP). |
| Sensor | **DS18B20** (OneWire). ASIN [B09NVWNGLQ](https://www.amazon.com/dp/B09NVWNGLQ). |
| I2C address | Often **0x3C** or **0x3D** — [i2c-scanner](../firmware/i2c-scanner/) or [oled-hello](../firmware/oled-hello/). |
| Phase 2 secrets | Copy `secrets.h.example` → `secrets.h` in the sketch folder ([fridge-monitor-nano-esp32](../firmware/fridge-monitor-nano-esp32/) or [nano-wifi-time-ping](../firmware/nano-wifi-time-ping/)); gitignored. Same WiFi + PC IP + port for both. |
| PC receiver | [pc_receiver/](../pc_receiver/) + [PC_NETWORK_RELAY.md](PC_NETWORK_RELAY.md) (venv, `0.0.0.0`, Windows firewall). |

## Firmware entry points

| Path | Role |
|------|------|
| [firmware/fridge-monitor-proto/](../firmware/fridge-monitor-proto/) | Phase 1 — AVR. |
| [firmware/nano-wifi-time-ping/](../firmware/nano-wifi-time-ping/) | Phase 2 validation: WiFi + NTP + **POST /timeping** every 2 s (no OLED/sensor). |
| [firmware/fridge-monitor-nano-esp32/](../firmware/fridge-monitor-nano-esp32/) | Phase 2 — OLED + DS18B20 + **POST /reading**. |
| [firmware/oled-hello/](../firmware/oled-hello/) | OLED static hello; tries 0x3C / 0x3D. |
| [firmware/oled-selftest/](../firmware/oled-selftest/) | OLED pattern cycle. |
| [firmware/board-alive/](../firmware/board-alive/) | AVR Serial + LED (Phase 1 sanity). |
| [firmware/i2c-scanner/](../firmware/i2c-scanner/) | I2C address scan. |

## Libraries

[Phase 1 / AVR](FIRMWARE.md) vs Phase 2: add **Arduino Nano ESP32** board package; **WiFi** and **HTTPClient** are bundled with the ESP32 core. **nano-wifi-time-ping** uses only the core (plus POSIX `time` via SNTP). Same Adafruit SSD1306 / GFX, OneWire, DallasTemperature for the full Nano fridge sketch.

## Docs map

| File | Purpose |
|------|--------|
| [STATUS.md](STATUS.md) | Checklist. |
| [HARDWARE.md](HARDWARE.md) | Phase 1 pins / BOM. |
| [HARDWARE_NANO_ESP32.md](HARDWARE_NANO_ESP32.md) | Phase 2 pins / 3.3 V. |
| [PC_NETWORK_RELAY.md](PC_NETWORK_RELAY.md) | Flask PC setup. |
| [FIRMWARE.md](FIRMWARE.md) | IDE, libraries. |
| [VALIDATION.md](VALIDATION.md) | Bring-up order. |
