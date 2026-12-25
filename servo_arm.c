/* Servo arm: moves a two-joint robot arm to a point, smoothly and safely.
 * Works out the joint angles with inverse kinematics, limits the speed of
 * each joint, and converts angles to servo pulse widths.
 * Build with -lm.
 */
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

#define DEG(r) ((r) * 57.29577951)
#define RAD(d) ((d) / 57.29577951)

static const double UPPER = 12.0, FORE = 10.0; /* link lengths in cm */

/* Joint angles in degrees for a point. Returns false when out of reach. */
bool solve(double x, double y, double *shoulder, double *elbow) {
    double d2 = x * x + y * y;
    double c = (d2 - UPPER * UPPER - FORE * FORE) / (2 * UPPER * FORE);
    if (c < -1.0 || c > 1.0) return false;
    double e = acos(c);
    double s = atan2(y, x) - atan2(FORE * sin(e), UPPER + FORE * cos(e));
    *shoulder = DEG(s);
    *elbow = DEG(e);
    return true;
}

/* Typical hobby servo: 500 us at 0 degrees, 2500 us at 180 degrees. */
int pulse_us(double degrees) {
    if (degrees < 0) degrees = 0;
    if (degrees > 180) degrees = 180;
    return (int)(500 + degrees * 2000 / 180 + 0.5);
}

double approach(double now, double goal, double max_step) {
    if (fabs(goal - now) <= max_step) return goal;
    return now + (goal > now ? max_step : -max_step);
}

int main(void) {
    double s, e, shoulder = 90, elbow = 90;
    assert(solve(10, 14, &s, &e));
    int steps = 0;
    while (shoulder != s || elbow != e) { /* 50 updates a second, 2 degrees each */
        shoulder = approach(shoulder, s, 2.0);
        elbow = approach(elbow, e, 2.0);
        if (steps++ % 10 == 0)
            printf("%.2f s  shoulder %5.1f (%4d us)  elbow %5.1f (%4d us)\n", steps / 50.0,
                   shoulder, pulse_us(shoulder), elbow, pulse_us(elbow));
    }
    double x = UPPER * cos(RAD(s)) + FORE * cos(RAD(s + e));
    double y = UPPER * sin(RAD(s)) + FORE * sin(RAD(s + e));
    printf("hand at (%.2f, %.2f) after %.2f s\n", x, y, steps / 50.0);
    assert(fabs(x - 10) < 0.01 && fabs(y - 14) < 0.01);
    assert(!solve(30, 0, &s, &e)); /* too far away */
    assert(pulse_us(0) == 500 && pulse_us(90) == 1500 && pulse_us(200) == 2500);
    puts("servo_arm: all checks passed");
    return 0;
}
