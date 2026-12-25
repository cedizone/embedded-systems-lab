/* Button debouncer for Arduino Uno. The logic matches button_debounce.c.
 * Button between pin 2 and GND. A short press toggles the built-in LED, and
 * a long press blinks it three times.
 */
const int BUTTON_PIN = 2, STABLE_MS = 20, LONG_MS = 800;
bool stable = false, lastRaw = false, longSent = false, led = false;
int sameFor = 0, heldFor = 0;
unsigned long lastMs = 0;

// Returns 0 for nothing, 1 for a short press and 2 for a long press.
int poll(bool raw) {
  sameFor = raw == lastRaw ? min(sameFor + 1, STABLE_MS) : 0;
  lastRaw = raw;
  if (sameFor >= STABLE_MS && raw != stable) {
    stable = raw;
    if (raw) { heldFor = 0; longSent = false; }
    else if (!longSent) return 1;
  }
  if (stable && !longSent && ++heldFor == LONG_MS) { longSent = true; return 2; }
  return 0;
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  if (millis() == lastMs) return; // run once a millisecond
  lastMs = millis();
  int event = poll(digitalRead(BUTTON_PIN) == LOW);
  if (event == 1) { led = !led; digitalWrite(LED_BUILTIN, led); }
  if (event == 2) for (int i = 0; i < 6; i++) { digitalWrite(LED_BUILTIN, i % 2 == 0); delay(120); }
}
