"""Minimal LAN receiver for Nano ESP32 fridge readings (POST /reading)."""

import json
import os
import time

from flask import Flask, jsonify, request

app = Flask(__name__)

_LOG_DIR = os.path.dirname(os.path.abspath(__file__))
LOG_FILE = os.path.join(_LOG_DIR, "readings.ndjson")


@app.get("/health")
def health():
    return jsonify(ok=True)


@app.post("/reading")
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

    print(line, flush=True)
    with open(LOG_FILE, "a", encoding="utf-8") as f:
        f.write(json.dumps(line) + "\n")

    return jsonify(ok=True)
