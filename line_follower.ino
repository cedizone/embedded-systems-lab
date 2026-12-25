/* Line follower for Arduino Uno with an L298N motor driver.
 * The control method matches line_follower.c, but a real robot needs its own
 * tuning: start with KP only, then add KD, then KI.
 * Five analog line sensors on A0 (left) to A4 (right), higher = darker.
 * Left motor: ENA 5, IN1 7, IN2 8. Right motor: ENB 6, IN3 9, IN4 10.
 */
const int LEFT_PWM = 5, RIGHT_PWM = 6;
const float KP = 45, KI = 2, KD = 6; // motor power per unit of error
const int BASE = 130;                // cruising power, 0 to 255
int low[5], high[5];
float sum = 0, last = 0;
unsigned long lastMs = 0;

float linePosition() { // -2 (line is far left) to 2 (far right)
  float total = 0, weighted = 0;
  for (int i = 0; i < 5; i++) {
    float s = constrain((analogRead(A0 + i) - low[i]) / (float)max(1, high[i] - low[i]), 0.0, 1.0);
    if (s < 0.15) s = 0; // ignore the floor
    total += s;
    weighted += s * (i - 2);
  }
  if (total < 0.05) return last < 0 ? -2 : 2; // line lost: keep turning that way
  return weighted / total;
}

void setup() {
  for (int pin = 5; pin <= 10; pin++) pinMode(pin, OUTPUT);
  for (int i = 0; i < 5; i++) { low[i] = 1023; high[i] = 0; }
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  while (millis() < 5000) // slide the robot across the line by hand while the LED is on
    for (int i = 0; i < 5; i++) {
      int v = analogRead(A0 + i);
      low[i] = min(low[i], v);
      high[i] = max(high[i], v);
    }
  digitalWrite(LED_BUILTIN, LOW);
  digitalWrite(7, HIGH); digitalWrite(8, LOW); // both motors forward
  digitalWrite(9, HIGH); digitalWrite(10, LOW);
  lastMs = millis();
}

void loop() {
  if (millis() - lastMs < 10) return;
  float dt = (millis() - lastMs) / 1000.0;
  lastMs = millis();
  float error = linePosition();
  sum = constrain(sum + error * dt, -1.0, 1.0);
  float turn = KP * error + KI * sum + KD * (error - last) / dt * 0.1;
  last = error;
  analogWrite(LEFT_PWM, constrain((int)(BASE + turn), 0, 255)); // line on the right: left wheel faster
  analogWrite(RIGHT_PWM, constrain((int)(BASE - turn), 0, 255));
}
