/* Two-joint servo arm for Arduino Uno. The math matches servo_arm.c.
 * Shoulder servo signal on pin 9, elbow on pin 10. Power the servos from a
 * separate 5 V supply, and connect its ground to the Arduino ground.
 * Open the Serial Monitor at 9600 baud and type a point in cm, such as: 10 14
 */
#include <Servo.h>
const float UPPER = 12.0, FORE = 10.0; // link lengths in cm: change these to match your arm
const float STEP = 2.0;                // degrees every 20 ms
Servo shoulderServo, elbowServo;
float shoulder = 90, elbow = 90, goalS = 90, goalE = 90;

bool solve(float x, float y, float &s, float &e) {
  float c = (x * x + y * y - UPPER * UPPER - FORE * FORE) / (2 * UPPER * FORE);
  if (c < -1 || c > 1) return false; // out of reach
  float er = acos(c);
  s = degrees(atan2(y, x) - atan2(FORE * sin(er), UPPER + FORE * cos(er)));
  e = degrees(er);
  return s >= 0 && s <= 180 && e <= 180; // within the travel of the servos
}

float approach(float now, float goal) {
  if (fabs(goal - now) <= STEP) return goal;
  return now + (goal > now ? STEP : -STEP);
}

int pulse(float deg) { return 500 + constrain(deg, 0, 180) * 2000.0 / 180.0; }

void setup() {
  Serial.begin(9600);
  shoulderServo.attach(9, 500, 2500);
  elbowServo.attach(10, 500, 2500);
}

void loop() {
  if (Serial.available()) {
    float x = Serial.parseFloat(), y = Serial.parseFloat(), s, e;
    while (Serial.available()) Serial.read();
    if (solve(x, y, s, e)) { goalS = s; goalE = e; Serial.println("moving"); }
    else Serial.println("out of reach");
  }
  shoulder = approach(shoulder, goalS);
  elbow = approach(elbow, goalE);
  shoulderServo.writeMicroseconds(pulse(shoulder));
  elbowServo.writeMicroseconds(pulse(elbow));
  delay(20);
}
