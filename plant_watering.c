/* Plant watering: waters dry soil in short bursts and guards against floods.
 * It waits for water to soak in before measuring again, and it stops and
 * raises an alarm when the soil stays dry, which means that the tank is
 * empty or the sensor has failed.
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

enum { DRY = 30, PUMP_SECONDS = 5, SOAK_SECONDS = 600, MAX_BURSTS = 4 };
typedef enum { IDLE, PUMPING, SOAKING, ALARM } Mode;
typedef struct { Mode mode; int seconds, bursts; } Waterer;

/* Call once a second with soil moisture in percent. Returns true to run the pump. */
bool water_step(Waterer *w, int moisture) {
    w->seconds++;
    switch (w->mode) {
    case IDLE:
        if (moisture < DRY) { w->mode = PUMPING; w->seconds = 0; w->bursts = 1; }
        break;
    case PUMPING:
        if (w->seconds >= PUMP_SECONDS) { w->mode = SOAKING; w->seconds = 0; }
        break;
    case SOAKING:
        if (w->seconds < SOAK_SECONDS) break;
        w->seconds = 0;
        if (moisture >= DRY) w->mode = IDLE;
        else if (w->bursts >= MAX_BURSTS) w->mode = ALARM;
        else { w->mode = PUMPING; w->bursts++; }
        break;
    case ALARM: /* stays here until a person resets it */
        break;
    }
    return w->mode == PUMPING;
}

static int simulate(bool tank_full, Waterer *w) {
    double soil = 35;
    int pumped = 0;
    for (int s = 0; s < 2 * 24 * 3600; s++) { /* two simulated days */
        bool pump = water_step(w, (int)soil);
        pumped += pump;
        soil += (pump && tank_full ? 1.6 : 0) - 0.0002;
        assert(soil < 60); /* never flood the pot */
    }
    return pumped;
}

int main(void) {
    Waterer healthy = {0}, empty = {0};
    printf("full tank: pump ran %d s in two days\n", simulate(true, &healthy));
    assert(healthy.mode != ALARM);
    printf("empty tank: pump ran %d s, then alarm\n", simulate(false, &empty));
    assert(empty.mode == ALARM);
    puts("plant_watering: all checks passed");
    return 0;
}
