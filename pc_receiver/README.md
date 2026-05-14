# PC receiver (Flask)

Listens on the LAN for `POST /reading` JSON from [firmware/fridge-monitor-nano-esp32](../firmware/fridge-monitor-nano-esp32/).

## Setup (Windows)

```powershell
cd pc_receiver
python -m venv .venv
.\.venv\Scripts\Activate.ps1
pip install -r requirements.txt
```

## Run

```powershell
flask --app app run --host=0.0.0.0 --port=5000
```

- Browser or curl: `http://127.0.0.1:5000/health`
- Log file (append): `readings.ndjson` in this folder (gitignored).

## Expected JSON (POST /reading)

```json
{"c": 4.25, "t_ms": 123456}
```

`c` is required (Celsius). `t_ms` is optional (device millis).

See [docs/PC_NETWORK_RELAY.md](../docs/PC_NETWORK_RELAY.md) for firewall and `ipconfig`.
