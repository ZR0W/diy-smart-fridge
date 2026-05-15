# PC setup — Flask receiver (Phase 2)

The Nano ESP32 sends temperature (and metadata) with **HTTP POST** to a small **Flask** app on your computer. Both machines must be on the **same LAN**.

## Prerequisites

- **Python 3.10+** on Windows — preferably from **[python.org](https://www.python.org/downloads/windows/)** (installer with “Add to PATH”), **not** only the Microsoft Store build. Store Python often breaks `python -m venv` with **“Unable to copy … venvlauncher.exe”** when creating `.venv` under your project.
- Repo folder [pc_receiver/](../pc_receiver/) containing `app.py` and `requirements.txt`.

## 1. Same network

- Connect the PC and the Nano ESP32 to the **same Wi‑Fi** (or PC on Ethernet on the **same subnet** as Wi‑Fi).
- **Guest / isolated Wi‑Fi** often blocks device-to-device traffic; use the main LAN or a phone hotspot that allows client-to-client if you are testing.

## 2. Find your PC IPv4 address

Open **PowerShell** or **Command Prompt**:

```text
ipconfig
```

Under **Wireless LAN adapter Wi-Fi** (or Ethernet), copy **IPv4 Address**, e.g. `192.168.1.42`. Put that value in the board’s `secrets.h` as `PC_HOST_IP` (see [firmware/fridge-monitor-nano-esp32/secrets.h.example](../firmware/fridge-monitor-nano-esp32/secrets.h.example) or [firmware/nano-wifi-time-ping/secrets.h.example](../firmware/nano-wifi-time-ping/secrets.h.example)).

## 3. Virtual environment and Flask

In PowerShell, from the repo root:

```powershell
cd pc_receiver
```

Create the venv with a **non–Store** interpreter when possible:

```powershell
py -0p
py -3.12 -m venv .venv
```

(Adjust `3.12` to whatever `py -0p` shows that is **not** under `WindowsApps`.)

If `python -m venv .venv` fails copying `venvlauncher.exe`, see [pc_receiver/README.md](../pc_receiver/README.md) (Store Python / OneDrive / antivirus). Remove a half-created folder first: `Remove-Item -Recurse -Force .venv`.

Then:

```powershell
.\.venv\Scripts\Activate.ps1
python -m pip install -r requirements.txt
```

## 4. Run Flask (listen on all interfaces)

The ESP32 must connect by **your PC’s LAN IP**, not `127.0.0.1`. Bind Flask to **all interfaces**:

```powershell
python -m flask --app app run --host=0.0.0.0 --port=5000
```

Without activating the venv: `.\.venv\Scripts\python.exe -m flask --app app run --host=0.0.0.0 --port=5000`. Full detail: [pc_receiver/README.md](../pc_receiver/README.md).

After Flask is running:

- **`GET /health`** — quick check in a browser: `http://127.0.0.1:5000/health` or `http://<PC_IP>:5000/health`.
- **`GET /`** — simple dashboard with recent **timepings** and **readings** (auto‑refresh ~5 s). Same data as **`GET /recent/timepings.json`** and **`GET /recent/readings.json`** (newest first).
- **`POST /reading`** — temperature JSON from the fridge sketch (requires **`c`**). Log: `readings.ndjson`.
- **`POST /timeping`** — validation JSON from [nano-wifi-time-ping](../firmware/nano-wifi-time-ping/) (~every 2 s). Log: `timepings.ndjson` (gitignored).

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
| **`curl`/Nano gets HTML `500`, monitored Flask prints nothing** | **`netstat -ano`** → **`findstr :5000`**. Multiple **`LISTENING`** sockets on **`5000`** with **different PIDs** → kill extras; keep **one** Flask ([README](../pc_receiver/README.md)). |
| 400 from Flask on **/reading** only | JSON missing `c` (Celsius). **`/timeping`** accepts any JSON object. |
