/* Thermostat for Arduino Uno. The logic matches thermostat.c.
 * TMP36 sensor output on A0, with a 100k resistor from A0 to GND so that a
 * broken wire reads as an impossible temperature. Relay module on pin 7.
 * Use a low-voltage heater only. Never connect this project to mains power.
 */
const int SENSOR_PIN = A0, RELAY_PIN = 7;
const float TARGET = 21.0, BAND = 0.5;
const long MIN_OFF = 120; // seconds
bool heating = false;
long offFor = MIN_OFF;
unsigned long lastTick = 0;

float readCelsius() {
  long total = 0;
  for (int i = 0; i < 16; i++) total += analogRead(SENSOR_PIN); // average out noise
  float volts = total / 16.0 * 5.0 / 1023.0;
  return (volts - 0.5) * 100.0;
}

void step(float c) {
  if (!heating) offFor++;
  if (!(c > -40.0 && c < 80.0)) { // broken sensor: fail safe
    if (heating) offFor = 0;
    heating = false;
  } else if (heating && c >= TARGET + BAND) { heating = false; offFor = 0; }
  else if (!heating && c <= TARGET - BAND && offFor >= MIN_OFF) heating = true;
}

void setup() {
  digitalWrite(RELAY_PIN, LOW);
  pinMode(RELAY_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if (millis() - lastTick < 1000) return;
  lastTick += 1000;
  float c = readCelsius();
  step(c);
  digitalWrite(RELAY_PIN, heating); // for an active-low relay module, use !heating here and HIGH in setup
  Serial.print(c); Serial.println(heating ? " C, heater on" : " C, heater off");
}
