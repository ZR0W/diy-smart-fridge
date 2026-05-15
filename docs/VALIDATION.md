# Validation bring-up

Use these steps when the main sketch misbehaves. Order matters.

## 1. Board and USB

Upload **[firmware/board-alive](../firmware/board-alive/)**. Open **Serial Monitor** at **115200**. You should see `setup OK` and `tick` every second, and the **pin 13 LED** should blink.

- If this fails: fix COM port, drivers, or cable before touching the OLED.

## 2. I2C bus

Upload **[firmware/i2c-scanner](../firmware/i2c-scanner/)**. With the OLED wired (VCC, GND, SDA→**Analog A4**, SCL→**Analog A5**), you should see at least one address (often **0x3C** or **0x3D**).

- If **no devices**: fix wiring and power per [HARDWARE.md](HARDWARE.md). Wrong pins (e.g. digital 4/5 instead of A4/A5) are a common mistake.

## 3. Display only (static)

Upload **[firmware/oled-hello](../firmware/oled-hello/)**. Disconnect the DS18B20 while testing if that reduces confusion.

- The sketch tries **0x3C** and **0x3D** automatically and prints which worked on Serial.
- If you see text on the OLED, I2C + library + address are good.

## 4. Display functional test (patterns)

Upload **[firmware/oled-selftest](../firmware/oled-selftest/)** (same wiring as **oled-hello**). Open Serial at **115200**.

- Every **2 seconds** the sketch switches patterns: border + text, **full screen white**, horizontal lines, **inverted** text, large **OK**, vertical bars.
- Confirms pixels, `invertDisplay`, line drawing, and text sizes — closer to “full panel” confidence than **oled-hello** alone.

## 5. Full prototype (Phase 1 — RedBoard)

Upload **[firmware/fridge-monitor-proto](../firmware/fridge-monitor-proto/)** with `SCREEN_I2C_ADDRESS` in `config.h` aligned to the address from step 2 or 3.

---

## Phase 2 — Nano ESP32 + Flask on PC

Wiring and voltage: [HARDWARE_NANO_ESP32.md](HARDWARE_NANO_ESP32.md). PC setup: [PC_NETWORK_RELAY.md](PC_NETWORK_RELAY.md).

### A. WiFi + time ping (before OLED / fridge sketch)

Validates PC Flask reachable from the board (same `secrets.h` pattern as the main Nano sketch).

1. Copy **[firmware/nano-wifi-time-ping/secrets.h.example](../firmware/nano-wifi-time-ping/secrets.h.example)** to **`secrets.h`** in that folder (or reuse the same values as `fridge-monitor-nano-esp32/secrets.h`).
2. Start Flask on the PC ([pc_receiver/README.md](../pc_receiver/README.md)), bound to **`0.0.0.0`**.
3. Upload **[firmware/nano-wifi-time-ping](../firmware/nano-wifi-time-ping/)** to the **Nano ESP32**. Serial **115200** should show `POST .../timeping -> 200` about every **2 seconds**.
4. Watch the Flask terminal for **`[timeping]`** lines and optional log **`pc_receiver/timepings.ndjson`** (gitignored).

### B. Full fridge monitor on Nano

1. Copy **[firmware/fridge-monitor-nano-esp32/secrets.h.example](../firmware/fridge-monitor-nano-esp32/secrets.h.example)** to **`secrets.h`** in that folder. Set **WiFi** credentials and **PC IPv4** (`ipconfig`) and **FLASK_PORT** (default **5000**).
2. On the PC, create the venv and run Flask per **[pc_receiver/README.md](../pc_receiver/README.md)** (`--host=0.0.0.0`).
3. In a browser on the PC: `http://127.0.0.1:5000/health` should return JSON `{"ok":true}` (or similar).
4. Upload **[firmware/fridge-monitor-nano-esp32](../firmware/fridge-monitor-nano-esp32/)** with board **Arduino Nano ESP32**. Open Serial **115200** — confirm WiFi IP and `POST ... -> 200`.
5. Watch Flask terminal and **`pc_receiver/readings.ndjson`** for appended lines.

If HTTP fails but WiFi works: firewall, wrong PC IP, Flask not bound to `0.0.0.0`, or wrong port.
