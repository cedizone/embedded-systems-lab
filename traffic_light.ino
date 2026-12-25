/* Traffic light controller for Arduino Uno. The logic matches traffic_light.c.
 * Green 8, yellow 9, red 10, walk 11 (each through a 220 ohm resistor).
 * Button between pin 2 and GND.
 */
const int GREEN_PIN = 8, YELLOW_PIN = 9, RED_PIN = 10, WALK_PIN = 11, BUTTON_PIN = 2;
const int MIN_GREEN = 10, MAX_GREEN = 30, YELLOW_TIME = 3, RED_TIME = 8, WALK_TIME = 7;
enum State { GREEN, YELLOW, RED, WALK };

State state = GREEN;
int seconds = 0;
bool walkAsked = false;
unsigned long lastTick = 0;

void show() {
  digitalWrite(GREEN_PIN, state == GREEN);
  digitalWrite(YELLOW_PIN, state == YELLOW);
  digitalWrite(RED_PIN, state == RED || state == WALK); // cars stay stopped while people walk
  digitalWrite(WALK_PIN, state == WALK);
}

void enter(int next) { state = (State)next; seconds = 0; show(); }

void tick() {
  seconds++;
  if (state == GREEN && (seconds >= MAX_GREEN || (walkAsked && seconds >= MIN_GREEN))) enter(YELLOW);
  else if (state == YELLOW && seconds >= YELLOW_TIME) enter(walkAsked ? WALK : RED);
  else if (state == WALK) { walkAsked = false; if (seconds >= WALK_TIME) enter(RED); }
  else if (state == RED && seconds >= RED_TIME) enter(GREEN);
}

void setup() {
  for (int pin = GREEN_PIN; pin <= WALK_PIN; pin++) pinMode(pin, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  show();
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) walkAsked = true; // pressed
  if (millis() - lastTick >= 1000) { lastTick += 1000; tick(); }
}
