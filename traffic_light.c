/* Traffic light controller: a state machine with a pedestrian button.
 * A button press is remembered, and it only shortens green after the
 * minimum green time, so traffic always gets a safe phase.
 * Simulate on a computer: make traffic_light && ./traffic_light
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

typedef enum { GREEN, YELLOW, RED, WALK } State;
static const char *NAMES[] = {"GREEN", "YELLOW", "RED", "WALK"};

enum { MIN_GREEN = 10, MAX_GREEN = 30, YELLOW_TIME = 3, RED_TIME = 8, WALK_TIME = 7 };

typedef struct {
    State state;
    int seconds;      /* time in the current state */
    bool walk_asked;
} Light;

static void enter(Light *l, State s) { l->state = s; l->seconds = 0; }

/* Call once a second. On a board, a hardware timer does this. */
void light_tick(Light *l, bool button) {
    if (button) l->walk_asked = true;
    l->seconds++;
    switch (l->state) {
    case GREEN:
        if (l->seconds >= MAX_GREEN || (l->walk_asked && l->seconds >= MIN_GREEN)) enter(l, YELLOW);
        break;
    case YELLOW:
        if (l->seconds >= YELLOW_TIME) enter(l, l->walk_asked ? WALK : RED);
        break;
    case WALK:
        l->walk_asked = false;
        if (l->seconds >= WALK_TIME) enter(l, RED);
        break;
    case RED:
        if (l->seconds >= RED_TIME) enter(l, GREEN);
        break;
    }
}

int main(void) {
    Light l = {GREEN, 0, false};
    State last = RED;
    int walk_start = -1;
    for (int t = 0; t < 60; t++) {
        if (l.state != last) printf("%2ds  %s\n", t, NAMES[l.state]);
        if (l.state == WALK && last != WALK) walk_start = t;
        assert(!(last == GREEN && l.state == WALK)); /* never skip yellow */
        last = l.state;
        light_tick(&l, t == 4); /* a person presses the button at 4 s */
    }
    assert(walk_start == MIN_GREEN + YELLOW_TIME);
    puts("traffic_light: all checks passed");
    return 0;
}
