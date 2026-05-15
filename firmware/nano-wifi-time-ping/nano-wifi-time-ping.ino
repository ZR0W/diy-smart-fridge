/**
 * Nano ESP32 validation: WiFi + NTP + HTTP POST /timeping every 2s to PC Flask.
 * No OLED or sensors. Copy secrets.h.example -> secrets.h before upload.
 *
 * HTTPClient: NOT a Library Manager package — it ships with the ESP32 Arduino
 * core (same install as WiFi). Tools -> Board must be "Arduino Nano ESP32"
 * (or another ESP32 board); AVR boards will fail with "HTTPClient.h: No such file".
 */

#include "config.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Copy firmware/nano-wifi-time-ping/secrets.h.example to secrets.h and fill WiFi + PC IP."
#endif

#include <WiFi.h>
#include <HTTPClient.h>
#include <time.h>

static bool wifiConnect() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SECRET_SSID, SECRET_PASS);
  const uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 20000UL) {
    delay(250);
    Serial.print('.');
  }
  Serial.println();
  return WiFi.status() == WL_CONNECTED;
}

static void syncNtpUtc() {
  setenv("TZ", "UTC0", 1);
  tzset();
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  struct tm ti;
  for (int i = 0; i < 30; i++) {
    if (getLocalTime(&ti, 500)) {
      Serial.println(F("NTP sync OK (UTC)"));
      return;
    }
    delay(500);
  }
  Serial.println(F("NTP timeout (POSTs will still run with empty utc_iso)"));
}

static void postTimeping() {
  struct tm ti;
  char iso[40] = "";
  if (getLocalTime(&ti, 100)) {
    strftime(iso, sizeof(iso), "%Y-%m-%dT%H:%M:%SZ", &ti);
  }

  HTTPClient http;
  const String url = String("http://") + String(PC_HOST_IP) + ":" + String(FLASK_PORT) + String(TIMEPING_PATH);
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  String body = "{\"esp_millis\":";
  body += String((unsigned long)millis());
  body += ",\"utc_iso\":\"";
  body += iso;
  body += "\"}";

  const int code = http.POST(body);
  Serial.print(F("POST "));
  Serial.print(url);
  Serial.print(F(" -> "));
  Serial.println(code);
  http.end();
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println(F("nano-wifi-time-ping"));

  if (!wifiConnect()) {
    Serial.println(F("WiFi failed"));
    for (;;) {
      delay(2000);
    }
  }
  Serial.print(F("IP "));
  Serial.println(WiFi.localIP());

  syncNtpUtc();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println(F("WiFi lost; reconnecting"));
    wifiConnect();
    delay(1000);
    return;
  }

  postTimeping();
  delay(TIMEPING_INTERVAL_MS);
}
