# Firmware sketches

Arduino IDE: open the `.ino` inside each folder (folder name must match the sketch name).

## Validation / helpers (run in this order when debugging)

| Sketch | Purpose |
|--------|--------|
| [board-alive](board-alive/) | Confirms flash, Serial (115200), and `LED_BUILTIN` blink — no OLED or sensor. |
| [i2c-scanner](i2c-scanner/) | Lists I2C device addresses; use if wiring is unknown or `oled-hello` fails both addresses. |
| [oled-hello](oled-hello/) | **Display only:** static message; tries **0x3C** then **0x3D** and prints address on Serial. |
| [oled-selftest](oled-selftest/) | **OLED exercise:** cycles frame, full white, lines, invert, large text, bars — confirms panel behavior beyond a static hello. |
| [fridge-monitor-proto](fridge-monitor-proto/) | Full Phase 1: DS18B20 + OLED (AVR / RedBoard). |
| [fridge-monitor-nano-esp32](fridge-monitor-nano-esp32/) | Phase 2: DS18B20 + OLED + WiFi **HTTP POST** to PC Flask (`secrets.h` required). |

### Nano ESP32 — WiFi / PC validation (no OLED)

| Sketch | Purpose |
|--------|--------|
| [nano-wifi-time-ping](nano-wifi-time-ping/) | WiFi + NTP (UTC) + **POST /timeping** every **2 s** to Flask — confirms LAN, firewall, and HTTP path before running the full fridge sketch. |

**PC (Phase 2):** [pc_receiver/](../pc_receiver/) — Flask app; see [../docs/PC_NETWORK_RELAY.md](../docs/PC_NETWORK_RELAY.md).

See [../docs/VALIDATION.md](../docs/VALIDATION.md) for a short bring-up checklist.
