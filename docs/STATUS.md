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

## Phase 2 — Nano ESP32 + Flask on PC

| Step | Status | Notes |
|------|--------|--------|
| PC: venv + `flask run --host=0.0.0.0` | ☐ | [pc_receiver/README.md](../pc_receiver/README.md) |
| `GET /health` works in browser | ☐ | |
| `secrets.h` from `secrets.h.example` (WiFi + PC IP + port) | ☐ | Never commit secrets |
| `nano-wifi-time-ping` POST /timeping → 200 | ☐ | Flask log + `timepings.ndjson` |
| `fridge-monitor-nano-esp32` WiFi + OLED + HTTP 200 | ☐ | [VALIDATION.md](VALIDATION.md) Phase 2 |
| `readings.ndjson` grows on PC | ☐ | `pc_receiver/readings.ndjson` (gitignored) |

## Last known good

| Field | Value |
|-------|--------|
| Date | _YYYY-MM-DD_ |
| Sketch | _e.g. fridge-monitor-proto_ |
| Git commit / note | _optional_ |

## Open issues

_None recorded._
