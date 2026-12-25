/* Button debouncer: turns a noisy push button into clean events.
 * A real button bounces for a few milliseconds, which can look like many
 * presses. This also tells a short press from a long one.
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

enum { STABLE_MS = 20, LONG_MS = 800 };
typedef enum { NONE, SHORT_PRESS, LONG_PRESS } Event;

typedef struct {
    bool stable, last_raw;
    int same_for, held_for;
    bool long_sent;
} Button;

/* Call every millisecond with the raw pin value (true = pressed). */
Event button_poll(Button *b, bool raw) {
    b->same_for = raw == b->last_raw ? b->same_for + 1 : 0;
    b->last_raw = raw;
    if (b->same_for >= STABLE_MS && raw != b->stable) {
        b->stable = raw;
        if (raw) {
            b->held_for = 0;
            b->long_sent = false;
        } else if (!b->long_sent) {
            return SHORT_PRESS;
        }
    }
    if (b->stable && ++b->held_for == LONG_MS) {
        b->long_sent = true;
        return LONG_PRESS;
    }
    return NONE;
}

static void press(Button *b, int hold_ms, int *shorts, int *longs) {
    for (int ms = 0; ms < hold_ms + 100; ms++) {
        bool pin = ms < hold_ms;
        if (ms < 8 || (ms >= hold_ms && ms < hold_ms + 8)) pin = ms % 2; /* bounce */
        Event e = button_poll(b, pin);
        *shorts += e == SHORT_PRESS;
        *longs += e == LONG_PRESS;
    }
}

int main(void) {
    Button b = {0};
    int shorts = 0, longs = 0;
    for (int i = 0; i < 5; i++) press(&b, 150, &shorts, &longs);
    press(&b, 1200, &shorts, &longs);
    printf("6 noisy presses read as %d short and %d long\n", shorts, longs);
    assert(shorts == 5 && longs == 1);
    puts("button_debounce: all checks passed");
    return 0;
}
