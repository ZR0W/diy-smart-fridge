# diy-smart-fridge

**Phase 1:** SparkFun RedBoard + OLED + DS18B20 (no WiFi). **Phase 2:** Arduino Nano ESP32 + same sensors + HTTP POST to a **Flask** app on your PC ([pc_receiver/](../pc_receiver/)). See [docs/HARDWARE_NANO_ESP32.md](docs/HARDWARE_NANO_ESP32.md) and [docs/PC_NETWORK_RELAY.md](docs/PC_NETWORK_RELAY.md).

**Agent / handoff entry point:** [docs/AI-CONTEXT.md](docs/AI-CONTEXT.md)

## Phases

| Phase | Scope |
|-------|--------|
| **1** | Breadboard: RedBoard + OLED + DS18B20; [firmware/fridge-monitor-proto/](firmware/fridge-monitor-proto/). |
| **2** | **Arduino Nano ESP32** + OLED + DS18B20; WiFi; [firmware/fridge-monitor-nano-esp32/](firmware/fridge-monitor-nano-esp32/) posts JSON to **[pc_receiver/](pc_receiver/)** (Flask on LAN). |

## Wiring summary — Phase 1 (RedBoard)

| Signal | Physical pin (RedBoard / Uno-class) |
|--------|-----------------------------------|
| OLED SDA | **Analog In** block, **A4** (I2C / `Wire` SDA — same pin as ADC channel 4) |
| OLED SCL | **Analog In** block, **A5** (I2C / `Wire` SCL — same pin as ADC channel 5) |
| OLED VCC / GND | **5V** (or 3.3 V) / **GND** |
| DS18B20 DQ | **Digital** block, **4** (no `~`; not a PWM pin; set `ONE_WIRE_BUS` in `firmware/fridge-monitor-proto/config.h`) |
| DS18B20 VCC / GND | **5V** / **GND** |

## Wiring summary — Phase 2 (Nano ESP32)

**3.3 V only** for peripherals; **A4/A5** I2C; **D4** OneWire default. Full diagram: [docs/HARDWARE_NANO_ESP32.md](docs/HARDWARE_NANO_ESP32.md).

If the OLED stays blank, use [docs/VALIDATION.md](docs/VALIDATION.md) (try **oled-hello** and **i2c-scanner**). Set `SCREEN_I2C_ADDRESS` in `fridge-monitor-proto/config.h` to **0x3C** or **0x3D** to match what works.

Full **connection schematics** (Phase 1): [docs/HARDWARE.md](docs/HARDWARE.md#schematics-how-everything-connects).

## Docs

| File | Contents |
|------|----------|
| [docs/AI-CONTEXT.md](docs/AI-CONTEXT.md) | Must-read for tools and collaborators |
| [docs/HARDWARE.md](docs/HARDWARE.md) | Phase 1 BOM, schematics, pin map |
| [docs/HARDWARE_NANO_ESP32.md](docs/HARDWARE_NANO_ESP32.md) | Phase 2 Nano ESP32 wiring (3.3 V, A4/A5) |
| [docs/PC_NETWORK_RELAY.md](docs/PC_NETWORK_RELAY.md) | Flask on PC: venv, firewall, `ipconfig` |
| [docs/FIRMWARE.md](docs/FIRMWARE.md) | IDE, board packages, libraries |
| [docs/VALIDATION.md](docs/VALIDATION.md) | Bring-up for Phase 1 and Phase 2 |

## Firmware

Open in Arduino IDE: see [firmware/README.md](firmware/README.md). **Phase 1:** `firmware/fridge-monitor-proto/`. **Phase 2:** copy `secrets.h.example` → `secrets.h`, then `firmware/fridge-monitor-nano-esp32/`. **WiFi-only validation:** `firmware/nano-wifi-time-ping/` (POST `/timeping` every 2 s). **PC:** [pc_receiver/README.md](pc_receiver/README.md).
