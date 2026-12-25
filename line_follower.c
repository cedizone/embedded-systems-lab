/* Line follower: a PID controller that steers a robot along a track.
 * Five light sensors give the line position, and the controller changes the
 * speed of each wheel. The simulation follows a curved line.
 * Build with -lm.
 */
#include <assert.h>
#include <math.h>
#include <stdio.h>

typedef struct { double kp, ki, kd, sum, last; } Pid;

double pid_step(Pid *p, double error, double dt) {
    p->sum += error * dt;
    if (p->sum > 1) p->sum = 1; /* stop the integral from winding up */
    if (p->sum < -1) p->sum = -1;
    double slope = (error - p->last) / dt;
    p->last = error;
    return p->kp * error + p->ki * p->sum + p->kd * slope;
}

/* Weighted average of five readings (0 = floor, 1 = line). Range -2 to 2. */
double line_position(const double s[5], double last) {
    double total = 0, weighted = 0;
    for (int i = 0; i < 5; i++) { total += s[i]; weighted += s[i] * (i - 2); }
    if (total < 0.05) return last < 0 ? -2 : 2; /* line lost: keep turning that way */
    return weighted / total;
}

static double track(double x) { return 8 * sin(x / 25); } /* centre line in cm */

int main(void) {
    Pid pid = {1.1, 0.1, 0.05, 0, 0};
    double x = 0, y = 2, heading = 0, dt = 0.02, speed = 20, seen = 0, worst = 0;
    for (int i = 0; i < 1500; i++) { /* 30 simulated seconds */
        double offset = track(x) - y, s[5];
        for (int k = 0; k < 5; k++) s[k] = exp(-pow(offset - (k - 2) * 1.5, 2)); /* 1.5 cm apart */
        seen = line_position(s, seen);
        double turn = pid_step(&pid, seen, dt);
        heading += turn * dt * 4;
        x += speed * cos(heading) * dt;
        y += speed * sin(heading) * dt;
        if (i > 150 && fabs(track(x) - y) > worst) worst = fabs(track(x) - y);
        if (i % 150 == 0) printf("%4.1f s  off centre by %+.2f cm\n", i * dt, track(x) - y);
    }
    printf("largest error after settling: %.2f cm\n", worst);
    assert(worst < 1.5);
    puts("line_follower: all checks passed");
    return 0;
}
