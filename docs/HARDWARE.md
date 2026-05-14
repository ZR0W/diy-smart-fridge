# Hardware

## Board and pin naming

This repo targets a **SparkFun RedBoard** (Arduino Uno–compatible layout and the same ATmega328P pin functions). Any **Uno R3–class** board with the same header labels behaves the same way in software.

### Pin usage confirmation (RedBoard / Uno-class)

| Signal | Physical location on the board | Why this is correct |
|--------|-------------------------------|---------------------|
| **I2C SDA** | **Analog In** header, hole labeled **A4** | On the ATmega328P, the **TWI (I2C) data line is wired to the same pin as “analog channel 4.”** The silkscreen says *Analog In* because those pins are also ADC inputs—but for the OLED you use them as **I2C**, which is what `Wire` does by default. |
| **I2C SCL** | **Analog In** header, hole labeled **A5** | Same idea: **TWI clock** shares the pin with **analog channel 5.** Connect the OLED’s **SCL** here—not to a random “digital” hole. |
| **OneWire DQ** | **Digital** header, hole labeled **4** (no **~**) | DS18B20 needs a normal **digital GPIO**. On these boards, **PWM** is indicated with **~** on pins **3, 5, 6, 9, 10, 11** only. **Pin 4 has no ~** — that is expected and fine; OneWire does **not** need PWM. |

Power rails: **5V** and **GND** on the **POWER** header (same names on RedBoard and Uno).

### Quick reference table

| Role | What to connect | Where on the RedBoard |
|------|-----------------|------------------------|
| I2C **SDA** | OLED `SDA` | **Analog In → A4** |
| I2C **SCL** | OLED `SCL` | **Analog In → A5** |
| OneWire **DQ** | DS18B20 `DQ` / `DATA` | **Digital → 4** (no `~`; not a PWM pin) — `ONE_WIRE_BUS` in `config.h` |

## BOM

| Part | Role | Link |
|------|------|------|
| SparkFun RedBoard (or Uno R3–compatible) | MCU | [SparkFun RedBoard hookup guide](https://learn.sparkfun.com/tutorials/redboard-hookup-guide/all) |
| 0.91" I2C OLED, 128×32, SSD1306 | Display | [Amazon B0D2NMWYQP](https://www.amazon.com/dp/B0D2NMWYQP) |
| DS18B20 module + probe | Temperature | [Amazon B09NVWNGLQ](https://www.amazon.com/dp/B09NVWNGLQ) |
| Breadboard + jumper wires | Prototype | — |

## Schematics (how everything connects)

Match **silkscreen labels** on your modules (OLED pin order differs by manufacturer).

**Diagrams:** [Mermaid](https://mermaid.js.org/) renders in GitHub, GitLab, many IDEs (including VS Code with a Mermaid preview), and Cursor. Below: a **top-down connection flow** (recommended for “what connects to what”), a **left-to-right pin block** view, then the **ASCII** sketch (unchanged).

### Connection flow (Mermaid — hub and branches)

```mermaid
flowchart TB
  subgraph redboard [SparkFun_RedBoard]
    rb5[5V]
    rbG[GND]
    rbSDA[A4_I2C_SDA]
    rbSCL[A5_I2C_SCL]
    rbOW[D4_OneWire]
  end
  subgraph oledMod [OLED_SSD1306_I2C]
    oV[VCC]
    oG[GND]
    oSDA[SDA]
    oSCL[SCL]
  end
  subgraph dsMod [DS18B20_module]
    dV[VCC]
    dG[GND]
    dQ[DQ]
    probe[Probe]
  end
  rb5 -->|"power"| oV
  rb5 -->|"power"| dV
  rbG -->|"ground"| oG
  rbG -->|"ground"| dG
  rbSDA -->|"I2C"| oSDA
  rbSCL -->|"I2C"| oSCL
  rbOW -->|"OneWire"| dQ
  dQ --> probe
```

### Component blocks — pins (Mermaid)

```mermaid
flowchart LR
  subgraph mcu [SparkFun_RedBoard_Uno_compatible]
    VCC5[5V]
    GNDu[GND]
    A4[I2C_SDA_AnalogIn_A4]
    A5[I2C_SCL_AnalogIn_A5]
    D4[Digital_pin_4_no_PWM]
  end
  subgraph oled [OLED_SSD1306_I2C]
    OVCC[VCC]
    OGND[GND]
    OSDA[SDA]
    OSCL[SCL]
  end
  subgraph ds [DS18B20_module]
    DVCC[VCC]
    DGND[GND]
    DQ[DQ_DATA]
    probe[Probe]
  end
  VCC5 --> OVCC
  VCC5 --> DVCC
  GNDu --> OGND
  GNDu --> DGND
  A4 --> OSDA
  A5 --> OSCL
  D4 --> DQ
  DQ --> probe
```

### Wiring diagram (ASCII)

```
                    SparkFun RedBoard (Uno-compatible)
                    ┌─────────────────────┐
         ┌──────────│ 5V                  │
         │  ┌───────│ GND                 │
         │  │  ┌────│ Analog In A4 = SDA │───────┐
         │  │  │ ┌──│ Analog In A5 = SCL │────┐  │
         │  │  │ │  │                     │    │  │
         │  │  │ │  │ Digital 4 (no ~)   │──┐ │  │
         │  │  │ │  │                     │  │ │  │
         │  │  │ │  └─────────────────────┘  │ │  │
         │  │  │ │                           │ │  │
         │  │  │ └───────────────────────────┘ │  │
         │  │ └─────────────────────────────────┘  │
         │  └────────────────────────────────────────┘
         │                     │
         │    OLED (I2C)       │    DS18B20 breakout
         │    ┌─────────┐      │    ┌─────────┐
         └───►│ VCC     │      └───►│ VCC     │
          └──►│ GND     │       └──►│ GND     │
           └─►│ SDA     │        └─►│ DQ/DATA│──► waterproof probe
            └►│ SCL     │
              └─────────┘
```

### Same connections as a table (quick hookup)

| From (RedBoard / Uno-style header) | To (OLED) | To (DS18B20 module) |
|------------------------------------|-----------|----------------------|
| 5V | VCC | VCC |
| GND | GND | GND |
| **Analog In A4** (I2C SDA) | SDA | — |
| **Analog In A5** (I2C SCL) | SCL | — |
| **Digital 4** (no `~`; not PWM) | — | DQ (or DATA / OUT) |

## Pin map (default firmware)

SparkFun RedBoard (same pin functions as Arduino Uno R3 on the headers used here).

### OLED (I2C)

| OLED pin | RedBoard connection |
|----------|---------------------|
| VCC | 5V (or 3.3 V per module preference; listing allows 3.3–5 V) |
| GND | GND |
| SCL | **Analog In A5** (I2C SCL / TWI clock) |
| SDA | **Analog In A4** (I2C SDA / TWI data) |

### DS18B20 module

| Module pin | RedBoard connection |
|------------|---------------------|
| VCC | 5V |
| GND | GND |
| DQ / DATA | **Digital pin 4** (no `~`; OneWire; change `ONE_WIRE_BUS` in `config.h` if you use another pin) |

Many DS18B20 breakout boards include a **pull-up** on the data line. If yours is bare sensor only, add a **4.7 kΩ** resistor from DQ to VCC.

## I2C address

Run `firmware/i2c-scanner` and set `SCREEN_I2C_ADDRESS` in `firmware/fridge-monitor-proto/config.h` to **0x3C** or **0x3D** as reported. For a **display-only** check (no sensor), upload `firmware/oled-hello` — it tries both addresses and prints which worked on Serial (see [VALIDATION.md](VALIDATION.md)).

**Phase 2 (Nano ESP32):** same OLED rules; power from **3.3 V** only — see [HARDWARE_NANO_ESP32.md](HARDWARE_NANO_ESP32.md).

## Fridge deployment (later)

Probe cable can exit the fridge through a door seal gap; keep the RedBoard/module side in a drier, less cold environment if possible. Phase 2 will revisit enclosure and power.
