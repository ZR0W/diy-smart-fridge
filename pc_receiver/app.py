"""LAN receiver for Nano ESP32: POST /reading (temp) and POST /timeping (validation)."""

import json
import os
import sys
import time
import traceback
from collections import deque
from datetime import datetime, timezone

from flask import Flask, abort, jsonify, request
from markupsafe import escape

app = Flask(__name__)


def _safe_print(msg: str) -> None:
    """Avoid crashing the handler if the console cannot encode Unicode (legacy Windows consoles)."""
    try:
        print(msg, flush=True)
    except UnicodeEncodeError:
        enc = getattr(sys.stdout, "encoding", None) or "utf-8"
        sys.stdout.buffer.write((msg + "\n").encode(enc, errors="replace"))
        sys.stdout.buffer.flush()


try:
    sys.stdout.reconfigure(line_buffering=True)  # type: ignore[attr-defined]
except (AttributeError, OSError):
    pass


@app.before_request
def _log_incoming_http():
    """Always visible; confirms this Flask process handled the TCP request."""
    try:
        _safe_print(
            f"[pc_receiver] <-- {request.method} {request.environ.get('RAW_URI') or request.path} from {request.remote_addr}"
        )
    except Exception:
        pass


_log_dir_override = os.environ.get("PC_RECEIVER_LOG_DIR", "").strip()
_LOG_DIR = (
    os.path.abspath(_log_dir_override) if _log_dir_override else os.path.dirname(os.path.abspath(__file__))
)
LOG_FILE = os.path.join(_LOG_DIR, "readings.ndjson")
TIMEPING_LOG = os.path.join(_LOG_DIR, "timepings.ndjson")

_safe_print(f"[pc_receiver] log dir: {_LOG_DIR} (PC_RECEIVER_LOG_DIR override: {bool(_log_dir_override)})")
_safe_print(f"[pc_receiver] NDJSON: {LOG_FILE}")
_safe_print(f"[pc_receiver] NDJSON: {TIMEPING_LOG}")
_safe_print("[pc_receiver] Files are created lazily: readings.ndjson on first POST /reading; timepings.ndjson on first POST /timeping.")
_safe_print("[pc_receiver] When traffic arrives: one Werkzeug access line per request, plus payload lines where applicable.")

_RECENT_CAP = 100
_recent_readings: deque[dict] = deque(maxlen=_RECENT_CAP)
_recent_timepings: deque[dict] = deque(maxlen=_RECENT_CAP)


def _append_ndjson(path: str, obj: dict) -> bool:
    path = os.path.abspath(path)
    try:
        parent = os.path.dirname(path)
        if parent:
            os.makedirs(parent, exist_ok=True)
        with open(path, "a", encoding="utf-8") as f:
            f.write(json.dumps(obj, default=str) + "\n")
        return True
    except OSError as exc:
        print(
            f"[pc_receiver] WARNING: NDJSON append failed ({path}): {exc}",
            file=sys.stderr,
            flush=True,
        )
        return False


def _tail_ndjson(path: str, max_lines: int) -> list:
    """Load up to ``max_lines`` JSON objects from the end of an NDJSON file."""
    if not os.path.isfile(path) or max_lines <= 0:
        return []
    with open(path, encoding="utf-8") as f:
        chunk = [ln.strip() for ln in f.readlines() if ln.strip()]
    slice_ = chunk[-max_lines:]
    out = []
    for line in slice_:
        try:
            out.append(json.loads(line))
        except json.JSONDecodeError:
            continue
    return out


def _prime_recent_from_disk() -> None:
    for row in _tail_ndjson(LOG_FILE, _RECENT_CAP):
        _recent_readings.append(row)
    for row in _tail_ndjson(TIMEPING_LOG, _RECENT_CAP):
        _recent_timepings.append(row)


_prime_recent_from_disk()


def _recent_json(kind: str) -> tuple:
    if kind == "readings":
        return ("readings", list(_recent_readings))
    if kind == "timepings":
        return ("timepings", list(_recent_timepings))
    abort(404)


@app.route("/", methods=["GET"])
def dashboard():
    """Latest POST payloads in the browser (refreshes every 5 s)."""
    rows_tp = "".join(
        f'<pre class="row">{escape(json.dumps(ev, indent=2, sort_keys=False, default=str))}</pre>'
        for ev in reversed(_recent_timepings)
    ) or '<p class="empty">No timepings yet (POST /timeping).</p>'
    rows_rd = "".join(
        f'<pre class="row">{escape(json.dumps(ev, indent=2, sort_keys=False, default=str))}</pre>'
        for ev in reversed(_recent_readings)
    ) or '<p class="empty">No readings yet (POST /reading).</p>'
    return f"""<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <title>diy-smart-fridge receiver</title>
  <meta http-equiv="refresh" content="5">
  <style>
    body {{ font-family: ui-sans-serif, system-ui, sans-serif; margin: 1.25rem; max-width: 56rem; }}
    h1 {{ font-size: 1.125rem; font-weight: 600; }}
    h2 {{ font-size: 1rem; margin-top: 1.5rem; border-bottom: 1px solid #ccc; padding-bottom: .25rem; }}
    pre.row {{ margin: .5rem 0; padding: .6rem .75rem; background: #f4f4f5; border-radius: 6px;
      font-size: 12px; overflow-x: auto; white-space: pre-wrap; word-break: break-word; }}
    p.meta {{ color: #52525b; font-size: 13px; margin: .5rem 0 1rem; }}
    .empty {{ color: #71717a; }}
  </style>
</head>
<body>
  <h1>PC receiver (recent data)</h1>
  <p class="meta">Auto-refresh every 5 seconds. Showing up to {_RECENT_CAP} events per section (since last server start + tail from log files).</p>
  <h2>Timepings — newest first</h2>
  {rows_tp}
  <h2>Readings — newest first</h2>
  {rows_rd}
  <p class="meta"><a href="{escape(request.url_root)}health">/health</a> —
    <a href="{escape(request.url_root)}recent/timepings.json">recent/timepings.json</a> —
    <a href="{escape(request.url_root)}recent/readings.json">recent/readings.json</a></p>
</body>
</html>"""


@app.route("/recent/<kind>.json", methods=["GET"])
def recent_json(kind: str):
    name, lst = _recent_json(kind)
    return jsonify({name: list(reversed(lst))})


@app.route("/health", methods=["GET"])
def health():
    return jsonify(ok=True)


@app.route("/reading", methods=["POST"])
def reading():
    data = request.get_json(silent=True)
    if not isinstance(data, dict) or "c" not in data:
        return jsonify(error="JSON body must include numeric key 'c' (celsius)"), 400

    line = {
        "received_ms": int(time.time() * 1000),
        "c": data["c"],
    }
    if "t_ms" in data:
        line["t_ms"] = data["t_ms"]

    try:
        _safe_print(json.dumps(line, sort_keys=False, default=str))
        _append_ndjson(LOG_FILE, line)
        _recent_readings.append(line)
        return jsonify(ok=True)
    except Exception:
        traceback.print_exc(file=sys.stderr)
        return jsonify(ok=False, error="server_error"), 500


@app.route("/timeping", methods=["POST"])
def timeping():
    """Validation: Nano posts JSON every ~2s (firmware/nano-wifi-time-ping)."""
    try:
        data = request.get_json(silent=True)
        if not isinstance(data, dict):
            data = {}
        line = {
            "server_utc_iso": datetime.now(timezone.utc).isoformat(),
            **data,
        }
        _safe_print("[timeping] " + json.dumps(line, sort_keys=False, default=str))
        _append_ndjson(TIMEPING_LOG, line)
        _recent_timepings.append(line)
        return jsonify(ok=True)
    except Exception:
        traceback.print_exc(file=sys.stderr)
        return jsonify(ok=False, error="server_error"), 500
