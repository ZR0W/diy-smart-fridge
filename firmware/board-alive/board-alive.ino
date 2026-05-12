/**
 * No peripherals. Verifies upload, reset loop, Serial, and built-in LED.
 * Open Serial Monitor at 115200; LED on pin 13 should blink once per second.
 *
 * LED_BUILTIN is defined by the board package (Tools -> Board); no extra #include.
 */

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  delay(500);
  Serial.println(F("board-alive: setup OK"));
}

void loop() {
  static uint32_t last;
  const uint32_t now = millis();
  if (now - last >= 1000UL) {
    last = now;
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    Serial.println(F("tick"));
  }
}
