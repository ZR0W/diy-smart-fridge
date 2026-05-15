# Firmware

## Software requirements (PC)

| Item | Purpose |
|------|--------|
| [Arduino IDE](https://www.arduino.cc/en/software) 2.x (or 1.8.x) | Build and upload sketches over USB. |
| **Arduino AVR Boards** (and optionally **SparkFun AVR Boards**) | *Tools → Board → Boards Manager* → install **Arduino AVR Boards**. For RedBoard: pick **SparkFun RedBoard** if you installed [SparkFun’s board package](https://learn.sparkfun.com/tutorials/redboard-hookup-guide/all), or **Arduino Uno** if you upload with the Uno profile (common and compatible for this sketch). |
| [Python 3](https://www.python.org/downloads/) | Phase 2 only: run [pc_receiver/](../pc_receiver/) Flask app on Windows. |
| USB serial driver (if needed) | RedBoards often use **FTDI** or **CP210x** depending on revision—install the driver your OS requests if no COM port appears. |

## Board settings

- **Board:** **SparkFun RedBoard** (recommended) or **Arduino Uno** (compatible)  
- **Port:** the COM port assigned to the board  

Record your IDE version here when locking a release:

| Field | Example |
|-------|---------|
| Arduino IDE | _e.g. 2.3.4_ |

## Libraries (Library Manager)

Install via *Sketch → Include Library → Manage Libraries…*

| Library | Author / note | Used by |
|---------|----------------|---------|
| **Adafruit SSD1306** | Adafruit | `fridge-monitor-proto`, `fridge-monitor-nano-esp32`, `oled-hello`, `oled-selftest` |
| **Adafruit GFX Library** | Adafruit | dependency of SSD1306 |
| **OneWire** | Paul Stoffregen et al. | `fridge-monitor-proto`, `fridge-monitor-nano-esp32` |
| **DallasTemperature** | Miles Burton et al. | `fridge-monitor-proto`, `fridge-monitor-nano-esp32` |

`board-alive` and `i2c-scanner` use only the Arduino core (no extra libraries).

After installing, note versions for reproducibility:

| Library | Version |
|---------|---------|
| Adafruit SSD1306 | _fill in_ |
| Adafruit GFX | _fill in_ |
| OneWire | _fill in_ |
| DallasTemperature | _fill in_ |

## Configuration

`firmware/fridge-monitor-proto/config.h`:

- `ONE_WIRE_BUS` — **digital pin number** for DS18B20 DQ (default **4** on the Digital header; **no `~`**). I2C is fixed by the core to **Analog In A4/A5** for `Wire` on this MCU—see [HARDWARE.md](HARDWARE.md).
- `SCREEN_I2C_ADDRESS` — **0x3C** or **0x3D** (use i2c-scanner).
- `SHOW_FAHRENHEIT` — set to `1` to show °F alongside °C on the display.

## Validation sketches

Bring-up order and troubleshooting: [VALIDATION.md](VALIDATION.md). Sketches live under [firmware/](../firmware/) (`board-alive`, `i2c-scanner`, `oled-hello`, `oled-selftest`, `fridge-monitor-proto`, `nano-wifi-time-ping`, `fridge-monitor-nano-esp32`).

## Phase 2: Arduino Nano ESP32

| Item | Purpose |
|------|--------|
| **Arduino Nano ESP32** board package | *Tools → Board → Boards Manager* → search **esp32** / **Arduino Nano ESP32** per [Arduino docs](https://docs.arduino.cc/hardware/nano-esp32). |
| **Board:** *Arduino Nano ESP32* | Match **Pin numbering** setting to how you reference pins (Arduino vs GPIO). |
| **WiFi**, **HTTPClient** | Built into the **esp32** Arduino core (install **Arduino Nano ESP32** / ESP32 boards via *Boards Manager*). **Not** in Library Manager under the name "HTTPClient". |
| **Adafruit SSD1306**, **Adafruit GFX**, **OneWire**, **DallasTemperature** | Same Library Manager installs as Phase 1. |

**If compile fails with `HTTPClient.h: No such file`:** *Tools → Board* is almost certainly still an **AVR** board (e.g. Uno / RedBoard). Switch to **Arduino Nano ESP32** and pick the correct USB port for that board.

**Secrets:** copy [secrets.h.example](../firmware/fridge-monitor-nano-esp32/secrets.h.example) (or [nano-wifi-time-ping copy](../firmware/nano-wifi-time-ping/secrets.h.example)) to `secrets.h` in the sketch folder (gitignored). Never commit real WiFi passwords.

**Nano ESP32 `config.h`:** `ONE_WIRE_BUS`, `SCREEN_I2C_ADDRESS`, `POST_INTERVAL_MS`, `FLASK_PATH` — see [firmware/fridge-monitor-nano-esp32/config.h](../firmware/fridge-monitor-nano-esp32/config.h).

## Opening sketches

Use *File → Open* and select the `.ino` inside each sketch folder. Arduino IDE requires the `.ino` filename to match its parent folder name.
