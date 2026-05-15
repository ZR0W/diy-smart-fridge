# Hardware — Arduino Nano ESP32 (Phase 2)

Phase 2 uses the **Arduino Nano ESP32** (ESP32-S3 + Wi‑Fi) with the **same** 128×32 SSD1306 I2C OLED and DS18B20 as Phase 1. Wiring labels follow the **Nano** footprint on this board.

Official reference: [Arduino Nano ESP32 datasheet (ABX00083)](https://docs.arduino.cc/resources/datasheets/ABX00083-datasheet.pdf).

## Critical differences from RedBoard / Uno

| Topic | Nano ESP32 |
|-------|------------|
| **I/O voltage** | **3.3 V only** — do not connect 5 V to any GPIO. |
| **5 V pin** | **Not available** for powering breadboard peripherals — use **3.3 V** and **GND** only. |
| **I2C (`Wire`)** | Default **shield-style** pins: **A4 = SDA**, **A5 = SCL** (retro-compatible with Nano). |
| **IDE** | Board package **Arduino Nano ESP32**; set **Pin numbering** per [Arduino Help Center](https://support.arduino.cc/hc/en-us/articles/10483225565980-Select-pin-numbering-for-Nano-ESP32-in-Arduino-IDE) if mixing `A4` vs GPIO numbers. |

## BOM (Phase 2)

| Part | Role |
|------|------|
| Arduino Nano ESP32 | MCU + Wi‑Fi |
| 0.91" I2C OLED 128×32 SSD1306 | Display (same as Phase 1) |
| DS18B20 module + probe | Temperature (same as Phase 1) |
| Breadboard + jumpers | Prototype |

Amazon links for OLED/sensor remain in [HARDWARE.md](HARDWARE.md) BOM if needed.

## Pin map

| OLED / sensor | Nano ESP32 |
|---------------|--------------|
| VCC | **3.3 V** |
| GND | **GND** |
| SDA | **A4** |
| SCL | **A5** |
| DS18B20 VCC | **3.3 V** |
| DS18B20 GND | **GND** |
| DS18B20 DQ | **D4** (default in [firmware/fridge-monitor-nano-esp32/config.h](../firmware/fridge-monitor-nano-esp32/config.h)) — any suitable **3.3 V** digital GPIO is fine. |

Module boards usually include a **pull-up from DQ to VCC** — wire that rail to **3.3 V** on the Nano ESP32, not 5 V.

## Connection diagrams

**Mermaid** (below) is the usual Markdown-friendly graph format on GitHub and in many editors. It complements the **ASCII** wiring sketch (kept as-is).

### Connection flow (Mermaid — hub and branches)

```mermaid
flowchart TB
  subgraph nano [Arduino_Nano_ESP32]
    v33[3V3]
    g[GND]
    sda[A4_I2C_SDA]
    scl[A5_I2C_SCL]
    ow[D4_OneWire]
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
  v33 -->|"power"| oV
  v33 -->|"power"| dV
  g -->|"ground"| oG
  g -->|"ground"| dG
  sda -->|"I2C"| oSDA
  scl -->|"I2C"| oSCL
  ow -->|"OneWire"| dQ
  dQ --> probe
```

### Component blocks — pins (Mermaid)

```mermaid
flowchart LR
  subgraph nano [Nano_ESP32]
    V33[3V3]
    GNDn[GND]
    A4[A4_SDA]
    A5[A5_SCL]
    DQ[D4_OneWire]
  end
  subgraph oled [SSD1306_I2C]
    OVCC[VCC]
    OGND[GND]
    OSDA[SDA]
    OSCL[SCL]
  end
  subgraph ds [DS18B20]
    DVCC[VCC]
    DGND[GND]
    DDATA[DQ]
    probe[Probe]
  end
  V33 --> OVCC
  V33 --> DVCC
  GNDn --> OGND
  GNDn --> DGND
  A4 --> OSDA
  A5 --> OSCL
  DQ --> DDATA
  DDATA --> probe
```

## ASCII wiring
```
              Arduino Nano ESP32
              ┌─────────────────────────┐
    ┌─────────│ 3.3V                  │
    │  ┌──────│ GND                   │
    │  │ ┌────│ A4 (I2C SDA)          │───────┐
    │  │ │ ┌──│ A5 (I2C SCL)         │────┐  │
    │  │ │ │  │ D4 (OneWire)         │──┐ │  │
    │  │ │ │  └──────────────────────┘  │ │  │
    │  │ │ └────────────────────────────┘ │  │
    │  │ └──────────────────────────────────┘  │
    │  └─────────────────────────────────────┘
    │              │              │
    │   OLED       │   DS18B20    │
    │   ┌──────┐   │   ┌──────┐   │
    └──►│ VCC  │   └──►│ VCC  │   │
     └──│ GND  │    └──│ GND  │   │
      └─►│ SDA  │     └►│ DQ   │──► probe
       └►│ SCL  │
         └──────┘
```

## Firmware

- **[firmware/fridge-monitor-nano-esp32/](../firmware/fridge-monitor-nano-esp32/)** — full Phase 2 fridge sketch.
- **[firmware/nano-wifi-time-ping/](../firmware/nano-wifi-time-ping/)** — WiFi + HTTP validation only (no wiring to OLED/sensor).

See [docs/PC_NETWORK_RELAY.md](PC_NETWORK_RELAY.md).
