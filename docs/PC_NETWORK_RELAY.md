# PC setup — Flask receiver (Phase 2)

The Nano ESP32 sends temperature (and metadata) with **HTTP POST** to a small **Flask** app on your computer. Both machines must be on the **same LAN**.

## Prerequisites

- **Python 3.10+** installed on Windows (`python --version`).
- Repo folder [pc_receiver/](../pc_receiver/) containing `app.py` and `requirements.txt`.

## 1. Same network

- Connect the PC and the Nano ESP32 to the **same Wi‑Fi** (or PC on Ethernet on the **same subnet** as Wi‑Fi).
- **Guest / isolated Wi‑Fi** often blocks device-to-device traffic; use the main LAN or a phone hotspot that allows client-to-client if you are testing.

## 2. Find your PC IPv4 address

Open **PowerShell** or **Command Prompt**:

```text
ipconfig
```

Under **Wireless LAN adapter Wi-Fi** (or Ethernet), copy **IPv4 Address**, e.g. `192.168.1.42`. Put that value in the board’s `secrets.h` as `PC_HOST_IP` (see [firmware/fridge-monitor-nano-esp32/secrets.h.example](../firmware/fridge-monitor-nano-esp32/secrets.h.example)).

## 3. Virtual environment and Flask

In PowerShell, from the repo root:

```powershell
cd pc_receiver
python -m venv .venv
.\.venv\Scripts\Activate.ps1
pip install -r requirements.txt
```

## 4. Run Flask (listen on all interfaces)

The ESP32 must connect by **your PC’s LAN IP**, not `127.0.0.1`. Bind Flask to **all interfaces**:

```powershell
flask --app app run --host=0.0.0.0 --port=5000
```

Or use the equivalent in [pc_receiver/README.md](../pc_receiver/README.md).

- **`GET /health`** — quick check in a browser: `http://127.0.0.1:5000/health` or `http://<PC_IP>:5000/health`.
- **`POST /reading`** — JSON body from the board, e.g. `{"c":4.25,"t_ms":123456}`. See `app.py` for required keys.

## 5. Windows Defender Firewall

The first time you run Flask, Windows may prompt to allow access. If the ESP32 cannot connect:

1. **Windows Security** → **Firewall & network protection** → **Allow an app through firewall** (or **Advanced settings** → **Inbound Rules**).
2. Allow **Python** or **private** inbound TCP on port **5000** (or whatever you set in `FLASK_PORT`).

Use the **Private** network profile at home; **Public** Wi‑Fi often blocks inbound traffic until a rule exists.

## 6. Security note (v1)

This setup uses **plain HTTP on your LAN** only. Do **not** port-forward the Flask port to the internet without **HTTPS**, authentication, and a threat model. For home use behind a router NAT, default is usually fine.

## Troubleshooting

| Symptom | Check |
|---------|--------|
| ESP32 prints WiFi OK but HTTP fails | PC IP changed? Firewall? Flask bound to `0.0.0.0`? |
| Connection refused | Flask not running, or wrong `FLASK_PORT`. |
| 400 from Flask | JSON missing `c` (Celsius). See `app.py`. |
