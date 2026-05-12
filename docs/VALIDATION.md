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

## 5. Full prototype

Upload **[firmware/fridge-monitor-proto](../firmware/fridge-monitor-proto/)** with `SCREEN_I2C_ADDRESS` in `config.h` aligned to the address from step 2 or 3.
