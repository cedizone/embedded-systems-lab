/* Thermostat: keeps a room warm without switching the heater too often.
 * Uses a dead band around the target, a minimum off time that protects the
 * heater, and a fail-safe that turns heat off when the sensor breaks.
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct {
    float target, band;   /* degrees C */
    int min_off;          /* seconds the heater must rest */
    bool heating;
    int off_for;
} Thermostat;

static bool sensor_ok(float c) { return c > -40.0f && c < 80.0f; } /* false for NaN too */

bool thermostat_step(Thermostat *t, float celsius) {
    if (!t->heating) t->off_for++;
    if (!sensor_ok(celsius)) {
        if (t->heating) t->off_for = 0;
        t->heating = false;
    } else if (t->heating && celsius >= t->target + t->band) {
        t->heating = false;
        t->off_for = 0;
    } else if (!t->heating && celsius <= t->target - t->band && t->off_for >= t->min_off) {
        t->heating = true;
    }
    return t->heating;
}

int main(void) {
    Thermostat t = {21.0f, 0.5f, 120, false, 120};
    float room = 16.0f, outside = 5.0f, low = 99, high = -99;
    int switches = 0;
    bool was = false;
    for (int s = 0; s < 6 * 3600; s++) { /* six simulated hours */
        bool on = thermostat_step(&t, room);
        room += (on ? 0.004f : 0.0f) - (room - outside) * 0.0001f;
        if (on != was) switches++;
        was = on;
        if (s > 2 * 3600) { if (room < low) low = room; if (room > high) high = room; }
        if (s % 1800 == 0) printf("%4d min  %.1f C  heater %s\n", s / 60, room, on ? "on" : "off");
    }
    printf("steady range %.2f to %.2f C, %d switches\n", low, high, switches);
    assert(low > 20.0f && high < 22.0f);
    assert(thermostat_step(&t, -127.0f) == false); /* unplugged sensor: heat off */
    puts("thermostat: all checks passed");
    return 0;
}
