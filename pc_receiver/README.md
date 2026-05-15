# PC receiver (Flask)

Small **HTTP server on your PC** that sits on the **same home Wi‑Fi as the Arduino Nano ESP32**. The board does **not** talk to the cloud in this setup: it joins your router’s Wi‑Fi, then sends **plain HTTP** (JSON in the body) to your computer’s **LAN IPv4 address** and port **5000**.

---

## Architecture (big picture)

```mermaid
flowchart LR
  subgraph router [Wi‑Fi router]
    AP[Access point]
  end
  subgraph pc [Your PC]
    Flask[Flask app.py :5000]
    Disk[(NDJSON log files)]
  end
  Nano[Nano ESP32]

  Nano -->|Wi‑Fi STA| AP
  PC -->|Wi‑Fi or Ethernet| AP
  Nano -->|"HTTP POST /reading or /timeping"| Flask
  Flask -->|append lines| Disk
```

1. **Nano ESP32** — In firmware, `WiFi.mode(WIFI_STA)` and `WiFi.begin(SECRET_SSID, SECRET_PASS)` (from your `secrets.h`) connect the board to the **same network** your PC uses.
2. **Transmitting data** — The sketches use the ESP32 Arduino **`HTTPClient`**: they build a URL like `http://<PC_HOST_IP>:5000/reading` or `.../timeping`, set `Content-Type: application/json`, and call **`http.POST(body)`** with a JSON string. That is normal **TCP HTTP** to your PC; nothing proprietary.
3. **Where it goes** — Traffic is addressed to **`PC_HOST_IP`** (your PC’s address on the LAN from `ipconfig`) and **`FLASK_PORT`** (default **5000**, must match how you start Flask). You must run Flask with **`--host=0.0.0.0`** so it accepts connections from the LAN, not only from `localhost`.
4. **After data is received** — Flask **prints** each accepted line to the **terminal** (stdout), **appends** to NDJSON files (below), and keeps the latest **100** events per channel in memory for **`GET /`** (HTML, auto‑refresh **5** s) and **`GET /recent/timepings.json`** / **`GET /recent/readings.json`** (raw JSON arrays, newest first).

---

## Flask routes (what each URL is for)

| Route | Method | Role |
|--------|--------|------|
| **`/`** | **GET** | **Browser dashboard**: recent **timepings** and **readings** (newest first), page reloads every **5** s. On startup, the last **100** lines of each log file are loaded so you still see history after restarting Flask. |
| **`/recent/timepings.json`** | **GET** | JSON: `{"timepings":[...]}` — same in‑memory list as the dashboard (newest first). |
| **`/recent/readings.json`** | **GET** | JSON: `{"readings":[...]}` — same for temperature posts. |
| **`/health`** | **GET** | Tiny probe only: `{"ok":true}`. No payload history (by design). |
| **`/reading`** | **POST** | **Fridge monitor** sketch posts **temperature** JSON here. Requires a JSON object with at least **`c`** (Celsius). Appends to **`readings.ndjson`**. |
| **`/timeping`** | **POST** | **Wi‑Fi / time validation** sketch posts here about every **2 s**. Any JSON object (or `{}`) is fine; the server adds **`server_utc_iso`**. Appends to **`timepings.ndjson`**. |

### Why GET for `/health` but POST for the others?

- **GET** is what browsers use when you type a URL or click a link. **`/`** shows **live-ish** recent data (`/recent/*.json` for the same snapshots as JSON). **`/health`** is intentionally minimal — only **`ok: true`**, useful for uptime checks without exposing history.
- **POST** is the usual choice for **submitting data** (JSON body). The ESP32 firmware **POST**s JSON; that matches how `/reading` and `/timeping` are implemented. Opening **`/reading`** or **`/timeping`** in a browser sends **GET**, which those routes do **not** allow — you would see **405 Method Not Allowed**; that is expected, not a broken receiver. Use **`GET /health`** for a quick browser check, or **`curl`/Postman** for POST tests.

---

## How data is stored (if at all)

- **`/health`** — **No** file writes.
- **`/reading`** and **`/timeping`** — Each successful POST **appends one line** to a file in **this same directory** as `app.py` (`pc_receiver/`):

  | File | Written by | Contents |
  |------|------------|----------|
  | **`readings.ndjson`** | `POST /reading` | [NDJSON](https://github.com/ndjson/ndjson-spec): one JSON object per line (`received_ms`, `c`, optional `t_ms`). |
  | **`timepings.ndjson`** | `POST /timeping` | One JSON object per line (`server_utc_iso` plus fields from the device). |

- Files are **append‑only** (new data is added at the end). They are **gitignored** so secrets and noisy logs are not committed by mistake.
- If a file does not exist yet, the first POST **creates** it.
- **`readings.ndjson` missing** — Normal if you only run **[nano-wifi-time-ping](../firmware/nano-wifi-time-ping/)**; that sketch **never POSTs `/reading`** (only **`/timeping`**). Temperature data from **[fridge-monitor-nano-esp32](../firmware/fridge-monitor-nano-esp32/)** creates **`readings.ndjson`**; the ping sketch creates **`timepings.ndjson`**.

---

## Viewing data as a PC user

1. **Browser dashboard** — Open **`http://<PC_IP>:5000/`** (or `http://127.0.0.1:5000/` on the same machine). Timepings and readings sections update every **5** seconds via page refresh.
2. **Terminal running Flask** — Right after `[pc_receiver] …` startup lines, nothing appears until HTTP traffic hits the app. Each request triggers **one Werkzeug access log line** (e.g. `… "POST /timeping HTTP/1.1" 200`). Successful **`POST /timeping`** and **`POST /reading`** also **`print`** a JSON payload line from `app.py` (`[timeping] …`). **No traceback** simply means Flask did not crash; idle looks quiet.
3. **`/health`** — Only confirms the process is answering; **`{"ok":true}`** — not where live payloads appear.
4. **Log files** — Open the NDJSON files in any editor, or `tail` / **`Get-Content -Wait`** to watch the tail grow.

### Verifying the physical files on disk

They live next to `app.py` (the `pc_receiver` folder). Examples:

- **Relative to repo root:** `pc_receiver/readings.ndjson`, `pc_receiver/timepings.ndjson`
- **Absolute path:** `<wherever you cloned the repo>\pc_receiver\readings.ndjson` (same folder for `timepings.ndjson`).

If the board is posting and Flask returns **200**, those files should **grow** (new lines at the bottom). If they never appear, check that Flask is running from the `pc_receiver` folder (so paths resolve correctly), that the board’s **`PC_HOST_IP`** matches this PC’s current LAN address, and [firewall / LAN details](../docs/PC_NETWORK_RELAY.md).

---

## Setup

Requires **Python 3.10+**. In a terminal, from this folder (`pc_receiver`):

1. Create a virtual environment: `python -m venv .venv`
2. Activate it (see [venv](https://docs.python.org/3/library/venv.html#how-venvs-work); on Windows PowerShell that is usually `.\.venv\Scripts\Activate`).
3. Install dependencies: `pip install -r requirements.txt`

## Run

Start Flask so it listens on **all interfaces** (needed for the ESP32 on your LAN):

```text
flask --app app run --host=0.0.0.0 --port=5000
```

Equivalent: `python -m flask --app app run --host=0.0.0.0 --port=5000`. See the [Flask quickstart](https://flask.palletsprojects.com/en/stable/quickstart/) if you need more context.

**Firmware entry points:**

- `POST /reading` — [firmware/fridge-monitor-nano-esp32](../firmware/fridge-monitor-nano-esp32/) (interval set in that sketch’s `config.h`).
- `POST /timeping` — [firmware/nano-wifi-time-ping](../firmware/nano-wifi-time-ping/) (~every 2 s).

## Expected JSON (`POST /reading`)

```json
{"c": 4.25, "t_ms": 123456}
```

`c` is required (Celsius). `t_ms` is optional (device millis).

## Expected JSON (`POST /timeping`)

From **nano-wifi-time-ping** (example):

```json
{"esp_millis": 12345, "utc_iso": "2026-05-11T12:34:56Z"}
```

Flask adds **`server_utc_iso`** when logging. Body may be empty `{}`; any JSON object is accepted.

---

## Troubleshooting (Serial shows `POST ... -> 500`)

1. **`500` vs `-1`** — **`500`** means something on the PC **answered** HTTP and reported a server error. **`-1`** usually means **no usable HTTP response** (wrong IP, blocked port, timeout). Treat them differently.

2. **Watch the Flask terminal** — When the traceback path is triggered, Flask prints a Python traceback to **`stderr`**. Restart Flask after upgrading `app.py`; reproduce one POST from the Nano and read that output.

3. **Log folder / NDJSON locks** — On startup this app prints `[pc_receiver] log dir:` and the two NDJSON paths. If **`timepings.ndjson`** is **open exclusively** in another app (Excel, sync, antivirus quarantine), the append can fail — the receiver now treats that failure as **non-fatal** so the POST should usually still return **200**. If **500 persists**, paste the Flask traceback.

   **Alternative log directory:** set environment variable **`PC_RECEIVER_LOG_DIR`** to another folder (must exist or be writable, e.g. `%TEMP%\diy-smart-fridge-logs`), then restart Flask; NDJSON files are created there instead of next to `app.py`.

4. **Confirm it is really this Flask** — From the PC, run **`curl.exe`** so you get real [curl](https://curl.se/) (not PowerShell’s `Invoke-WebRequest` alias). **`curl`'s `-w` format uses `%{http_code}`. Doubling `%%…` makes curl emit a literal percent and breaks printing the status.**

   **PowerShell (recommended): single quotes — no escaping**

   ```text
   curl.exe -s -o NUL -w '%{http_code}' --noproxy "*" -X POST http://127.0.0.1:5000/timeping -H "Content-Type: application/json" -d "{}"
   ```

   **`--noproxy "*"`** forces a **direct** connection to Flask. On Windows, **`HTTP_PROXY`** / **`HTTPS_PROXY`**, a VPN, or “intercept” tools sometimes route even `localhost` traffic through a dumb proxy → **`500`** and **nothing** prints in Flask (those requests never hit Python).

   **If this Flask receives the POST**, startup includes hooks that **`print`** a line **`[pc_receiver] <-- POST /timeping from …`** for every HTTP request **before** the route runs. If **curl says `500` but that line never appears**, you are talking to something **else** — keep **`--noproxy "*"`**, then check **`netstat -ano | findstr :5000`** (look for **`LISTENING`** and map the PID to **`python`**). Optionally **`curl.exe -v ...`** and read the **`Server:`** header in the reply.

   **`cmd.exe`:** doubling is for CMD’s own `%`, so curl receives one `%`:

   ```text
   curl -s -o NUL -w "%%{http_code}" -X POST http://127.0.0.1:5000/timeping -H "Content-Type: application/json" -d "{}"
   ```

   **Expected output:** **`200`** (only digits on that line).

   **`500` HTML page:** If you already applied the hardened `pc_receiver/app.py` but Flask was **never restarted**, stop and start Flask again; the workspace version should return **`200`** for `{}` payloads.

5. **More than one `LISTENING` on port `5000`** — Run **`netstat -ano | findstr :5000`**. If you see **two (or more) lines** like **`TCP 0.0.0.0:5000 … LISTENING`** with **different PIDs**, connections from **`curl`** or the ESP32 can hit the **wrong** process (stale Flask, another app). That often looks like **generic HTML `500`** from Werkzeug in **`curl -v`** while **nothing** prints in the Flask terminal you are watching. **Stop every stray listener** (`Stop-Process -Id <pid>` / Task Manager), then start **exactly one** `flask … --port 5000` session.

---

See [docs/PC_NETWORK_RELAY.md](../docs/PC_NETWORK_RELAY.md) for firewall, `ipconfig`, and matching **`PC_HOST_IP`** to the interface you use (Ethernet vs Wi‑Fi).
