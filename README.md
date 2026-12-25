# Embedded Systems Lab

Seven microcontroller programs in portable C. Each one keeps its control logic apart from the hardware, so it can be simulated and checked on a computer before it goes on a board.

| Program | What it shows |
|---|---|
| `traffic_light.c` | State machine with a pedestrian button |
| `thermostat.c` | Dead band control with a sensor fail-safe |
| `servo_arm.c` | Inverse kinematics and smooth servo motion |
| `button_debounce.c` | Clean short and long presses from a noisy button |
| `serial_packets.c` | Framing and CRC-8 error checking |
| `line_follower.c` | PID steering |
| `plant_watering.c` | Timed watering with flood and empty-tank protection |

```
make test
```

These have been tested in simulation, not on physical hardware. To use one on a board, call its step function from a timer and connect the inputs and outputs to your pins.

Built with AI assistance (Claude).
