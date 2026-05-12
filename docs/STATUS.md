# Project status

Update this file as you complete bring-up steps.

## Phase 1 — RedBoard + OLED + DS18B20

| Step | Status | Notes |
|------|--------|--------|
| IDE + board + COM port working | ☐ | Use `firmware/board-alive` (Serial + LED) or Blink |
| I2C scanner finds OLED (note address: 0x3C vs 0x3D) | ☐ | Use `firmware/i2c-scanner` |
| OLED shows static text | ☐ | Use `firmware/oled-hello` |
| OLED pattern self-test | ☐ | Use `firmware/oled-selftest` (invert, fill, lines) |
| DS18B20 prints °C on Serial | ☐ | |
| `fridge-monitor-proto` shows temp on OLED | ☐ | Match `SCREEN_I2C_ADDRESS` in `config.h` to scanner |

## Phase 2 — WiFi / phone

Not started. Options: ESP32 migration, or RedBoard/AVR + WiFi module. See root [README.md](../README.md).

## Last known good

| Field | Value |
|-------|--------|
| Date | _YYYY-MM-DD_ |
| Sketch | _e.g. fridge-monitor-proto_ |
| Git commit / note | _optional_ |

## Open issues

_None recorded._
