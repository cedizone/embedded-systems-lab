CFLAGS = -std=c11 -O2 -Wall -Wextra
PROGRAMS = traffic_light thermostat servo_arm button_debounce serial_packets line_follower plant_watering

all: $(PROGRAMS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: all
	@for p in $(PROGRAMS); do ./$$p > /tmp/out.txt || exit 1; tail -1 /tmp/out.txt; done

clean:
	rm -f $(PROGRAMS)

.PHONY: all test clean
