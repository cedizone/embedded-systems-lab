/* Plant watering for Arduino Uno. The logic matches plant_watering.c.
 * Capacitive soil sensor on A0, pump relay module on pin 7, alarm on the
 * built-in LED, reset button between pin 2 and GND.
 * Set AIR and WATER to the readings of your own sensor before use.
 */
const int SENSOR_PIN = A0, PUMP_PIN = 7, RESET_PIN = 2;
const int AIR = 600, WATER = 280; // raw readings in dry air and in a glass of water
const int DRY = 30, PUMP_SECONDS = 5, SOAK_SECONDS = 600, MAX_BURSTS = 4;
enum Mode { IDLE, PUMPING, SOAKING, ALARM };
Mode mode = IDLE;
int seconds = 0, bursts = 0;
unsigned long lastTick = 0;

int moisture() { return constrain(map(analogRead(SENSOR_PIN), AIR, WATER, 0, 100), 0, 100); }

void step(int wet) {
  if (mode != IDLE) seconds++;
  if (mode == IDLE && wet < DRY) { mode = PUMPING; seconds = 0; bursts = 1; }
  else if (mode == PUMPING && seconds >= PUMP_SECONDS) { mode = SOAKING; seconds = 0; }
  else if (mode == SOAKING && seconds >= SOAK_SECONDS) {
    seconds = 0;
    if (wet >= DRY) mode = IDLE;
    else if (bursts >= MAX_BURSTS) mode = ALARM; // empty tank or broken sensor
    else { mode = PUMPING; bursts++; }
  }
}

void setup() {
  digitalWrite(PUMP_PIN, LOW);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(RESET_PIN, INPUT_PULLUP);
}

void loop() {
  if (mode == ALARM && digitalRead(RESET_PIN) == LOW) mode = IDLE;
  if (millis() - lastTick < 1000) return;
  lastTick += 1000;
  step(moisture());
  digitalWrite(PUMP_PIN, mode == PUMPING); // for an active-low relay module, use mode != PUMPING here and HIGH in setup
  digitalWrite(LED_BUILTIN, mode == ALARM);
}
