/**
 * Phase 2: Nano ESP32 — DS18B20 + SSD1306 OLED + WiFi HTTP POST to PC Flask app.
 * Board: Arduino Nano ESP32. Copy secrets.h.example -> secrets.h before upload.
 *
 * WiFi + HTTPClient: built into the ESP32 Arduino core (Boards Manager), not
 * separate Library Manager installs. Select Board "Arduino Nano ESP32" before compile.
 * Libraries (Library Manager): Adafruit SSD1306, Adafruit GFX, OneWire, DallasTemperature.
 */

#include "config.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Copy firmware/fridge-monitor-nano-esp32/secrets.h.example to secrets.h and fill WiFi + PC IP."
#endif

#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

static void drawSensorFault() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Sensor fault"));
  display.setCursor(0, 24);
  display.println(F("Check DQ 3V3 GND"));
  display.display();
}

static void drawWifiFault(const char *msg) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("WiFi / HTTP"));
  display.setCursor(0, 12);
  display.println(msg);
  display.display();
}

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

static void postReading(float c) {
  HTTPClient http;
  const String url =
      String("http://") + String(PC_HOST_IP) + ":" + String(FLASK_PORT) + String(FLASK_PATH);
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  String body = "{\"c\":";
  body += String(c, 2);
  body += ",\"t_ms\":";
  body += String((unsigned long)millis());
  body += "}";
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

  sensors.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_I2C_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;) {
      delay(1000);
    }
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Fridge ESP32"));
  display.display();

  if (!wifiConnect()) {
    Serial.println(F("WiFi connect failed"));
    drawWifiFault("WiFi fail");
  } else {
    Serial.print(F("WiFi OK "));
    Serial.println(WiFi.localIP());
  }
  delay(800);
}

void loop() {
  static uint32_t lastPost;

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println(F("WiFi lost; reconnecting"));
    drawWifiFault("reconnect...");
    wifiConnect();
    delay(2000);
    return;
  }

  sensors.requestTemperatures();
  const float c = sensors.getTempCByIndex(0);

  if (c == DEVICE_DISCONNECTED_C) {
    Serial.println(F("DS18B20 disconnected"));
    drawSensorFault();
    delay(1000);
    return;
  }

  Serial.print(F("Temp C: "));
  Serial.println(c);

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(c, 1);
  display.println(F(" C"));

  display.setTextSize(1);
  display.setCursor(0, 24);
#if SHOW_FAHRENHEIT
  display.print(sensors.toFahrenheit(c), 1);
  display.println(F(" F"));
#else
  display.println(F("OK"));
#endif
  display.display();

  const uint32_t now = millis();
  if (now - lastPost >= POST_INTERVAL_MS) {
    lastPost = now;
    postReading(c);
  }

  delay(1000);
}
