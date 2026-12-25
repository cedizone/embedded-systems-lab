# Embedded Systems Lab

Seven microcontroller projects. Each one comes in two versions: a simulation in plain C that runs on a computer, and a sketch for an Arduino Uno.

## Projects

| Project | File | What it does |
|---|---|---|
| [Traffic Light Controller](#traffic-light-controller) | `traffic_light.c` | Traffic lights with a walk button |
| [Thermostat Controller](#thermostat-controller) | `thermostat.c` | Steady heat, without wearing out the heater |
| [Servo Arm Controller](#servo-arm-controller) | `servo_arm.c` | Move a robot arm to a point |
| [Button Debouncer](#button-debouncer) | `button_debounce.c` | One press should count once |
| [Serial Packets](#serial-packets) | `serial_packets.c` | Reliable messages over a noisy wire |
| [Line Follower](#line-follower) | `line_follower.c` | A robot that follows a line |
| [Plant Watering Controller](#plant-watering-controller) | `plant_watering.c` | Water plants, but never flood them |

## Quick start

To run and check all the simulations, you need a C compiler and `make`:

```
git clone https://github.com/cedizone/embedded-systems-lab
cd embedded-systems-lab
make test
```

To use a real board, open a `.ino` file in the free [Arduino IDE](https://www.arduino.cc/en/software). It offers to make a folder for the sketch. Say yes, choose your board and port, and press Upload.

## Testing and safety

The logic is checked in simulation, and every sketch compiles for the Uno. They have not been tested on physical hardware, so check each circuit as you build it.

- Use low voltages only. Never connect these projects to wall power.
- Power motors, servos, pumps and heaters from their own supply, and join its ground to the Arduino ground. A relay keeps its load circuit separate, so a load behind a relay does not need the shared ground.
- Disconnect the power before you change a wire.

---

## Traffic Light Controller

### What it is

A controller that moves a traffic light through its phases and lets people on foot ask to cross.

### The problem it solves

A light that only follows a timer makes people wait when the road is empty, and may turn too soon when it is busy. This one listens to the button, but never at the cost of safety.

### How it works

1. The light is always in one of four states: green, yellow, red or walk. This design is called a state machine.
2. Green lasts up to 30 seconds.
3. A button press is remembered. It ends green early, but never before the safe minimum of 10 seconds.
4. Yellow always comes next and lasts 3 seconds. The program cannot skip it.
5. If someone asked to cross, the walk light comes on for 7 seconds while cars see red.
6. Red lasts 8 seconds, and then the cycle starts again.

### What you need

- **Board:** an Arduino Uno or a compatible board
- **Lights:** red, yellow, green and white LEDs
- **Resistors:** four 220 ohm, one for each LED
- **Button:** one push button
- **Other parts:** a breadboard and jumper wires
- **Software:** the free Arduino IDE, and a USB cable

### Wiring

- Pin 8: 220 ohm resistor, green LED, GND
- Pin 9: 220 ohm resistor, yellow LED, GND
- Pin 10: 220 ohm resistor, red LED, GND
- Pin 11: 220 ohm resistor, white walk LED, GND
- Pin 2: push button, GND

### Build it yourself

1. Try the logic on a computer first: run `make traffic_light` and then `./traffic_light`.
2. Build the circuit using the wiring list.
3. Open `traffic_light.ino` in the Arduino IDE, choose your board and port, and press Upload.
4. Press the button during green, and check that yellow never comes before 10 seconds.
5. Change the times at the top of the file to suit your model.

### Testing

The control logic was checked in simulation, and the Arduino sketch was compiled for the Uno. It has not been tested on physical hardware, so check each part of the circuit as you build.

---

## Thermostat Controller

### What it is

A thermostat that keeps a small space near a set temperature.

### The problem it solves

A simple thermostat that switches at one exact temperature turns the heater on and off every few seconds, which wears it out. If its sensor breaks, it may also heat forever. This design prevents both.

### How it works

1. The sensor is read once a second, and 16 readings are averaged to remove noise.
2. The heater turns on at 20.5 °C and off at 21.5 °C. The gap between them stops rapid switching.
3. After turning off, the heater rests for at least two minutes.
4. If the reading is impossible, such as below -40 °C, the sensor is broken and the heat turns off.

### What you need

- **Board:** an Arduino Uno or a compatible board
- **Sensor:** a TMP36 temperature sensor
- **Resistor:** one 100k ohm, which makes a broken sensor wire easy to detect
- **Switch:** a 5 V relay module
- **Heater:** a low-voltage heating pad, such as 12 V, with its own power supply
- **Other parts:** a breadboard and jumper wires
- **Software:** the free Arduino IDE, and a USB cable

### Wiring

- TMP36 left pin (flat side facing you): 5V
- TMP36 middle pin: A0, with the 100k ohm resistor from A0 to GND
- TMP36 right pin: GND
- Relay module: signal to pin 7, VCC to 5V, GND to GND
- Heater: through the relay contacts, on its own supply

### Build it yourself

1. Try the logic on a computer first: run `make thermostat` and then `./thermostat`.
2. Build the circuit with only an LED (and its 220 ohm resistor) in place of the relay.
3. Open `thermostat.ino` in the Arduino IDE, choose your board and port, and press Upload.
4. Open the Serial Monitor at 9600 baud, and check that the temperature looks right.
5. Warm the sensor with your fingers and watch the output turn off.
6. Unplug the sensor and confirm that the output stays off.
7. Connect the relay and the low-voltage heater, and stay with it while you test.

### Result

In a six-hour simulation, the room stayed within one degree of the 21 °C target.

### Safety

Use a low-voltage heater only. Never connect this project to wall power, and never leave a homemade heater alone.

### Testing

The control logic was checked in simulation, and the Arduino sketch was compiled for the Uno. It has not been tested on physical hardware, so check each part of the circuit as you build.

---

## Servo Arm Controller

### What it is

A controller for a two-joint robot arm. Give it a point, and it works out how to bend the arm to reach it.

### The problem it solves

People think in positions: put the hand there. Motors only understand angles. This project does the translation, and it moves smoothly so that the arm does not jerk or tip over.

### How it works

1. You type a point in centimeters, such as `10 14`.
2. The program uses the two arm lengths and the law of cosines to find both joint angles. This is called inverse kinematics.
3. If the point is too far away, it refuses instead of forcing the motors.
4. Every 20 milliseconds, each joint moves at most 2 degrees toward its goal.
5. Each angle becomes a pulse between 500 and 2500 microseconds, which is how a hobby servo is told where to go.

### What you need

- **Board:** an Arduino Uno or a compatible board
- **Motors:** two hobby servos with metal gears, such as the MG90S
- **Arm:** two rigid links and a heavy base. The code expects 12 cm and 10 cm.
- **Power:** a separate 5 V supply rated for at least 2 A
- **Library:** Servo, from the Arduino Library Manager
- **Other parts:** a breadboard and jumper wires
- **Software:** the free Arduino IDE, and a USB cable

### Wiring

- Shoulder servo signal: pin 9
- Elbow servo signal: pin 10
- Both servo red wires: + of the separate 5 V supply
- Both servo brown wires: - of the supply, joined to the Arduino GND
- Do not power the servos from the Arduino 5V pin

### Build it yourself

1. Try the logic on a computer first: run `make servo_arm` and then `./servo_arm`.
2. Upload the sketch and connect the servos before fixing them to the arm, so that both sit at 90 degrees.
3. Attach the links with the shoulder pointing straight up and the elbow bent at a right angle.
4. Measure your links from joint to joint, and put the lengths at the top of `servo_arm.ino`.
5. Open `servo_arm.ino` in the Arduino IDE, choose your board and port, and press Upload.
6. Open the Serial Monitor at 9600 baud and type a nearby point.
7. Measure where the hand stops. Adjust the lengths or remount a servo if it is off.

### Testing

The control logic was checked in simulation, and the Arduino sketch was compiled for the Uno. It has not been tested on physical hardware, so check each part of the circuit as you build.

---

## Button Debouncer

### What it is

A small piece of code that turns a noisy push button into clean, single events.

### The problem it solves

The metal inside a button bounces for a few milliseconds when pressed. A fast microcontroller can read that as many presses, so a menu skips ahead or a counter jumps. Almost every device with a button needs a fix for this.

### How it works

1. The pin is read every millisecond.
2. A change only counts after the reading has stayed the same for 20 milliseconds. Bounce never lasts that long.
3. A press shorter than 0.8 seconds is a short press, reported when the button is released.
4. A longer hold is a long press, reported once while the button is still down.
5. One button can therefore do two jobs.

### What you need

- **Board:** an Arduino Uno or a compatible board
- **Button:** one push button
- **Light:** the LED that is already on the board
- **Other parts:** a breadboard and jumper wires
- **Software:** the free Arduino IDE, and a USB cable

### Wiring

- Pin 2: push button, GND
- No resistor is needed, because the sketch turns on the one inside the chip

### Build it yourself

1. Try the logic on a computer first: run `make button_debounce` and then `./button_debounce`.
2. Connect the button.
3. Open `button_debounce.ino` in the Arduino IDE, choose your board and port, and press Upload.
4. Press briefly: the LED switches on or off. Hold: it blinks three times.
5. Set `STABLE_MS` to 0 and upload again to see how a noisy button behaves.

### Result

In simulation, six noisy presses were read as exactly five short and one long.

### Testing

The control logic was checked in simulation, and the Arduino sketch was compiled for the Uno. It has not been tested on physical hardware, so check each part of the circuit as you build.

---

## Serial Packets

### What it is

A small protocol for sending sensor data from one microcontroller to another, with a check that catches damaged messages.

### The problem it solves

Long wires, motors and loose plugs all disturb a signal. Without a check, the receiver believes whatever arrives, and a wrong number can move a motor or open a valve.

### How it works

1. Each message starts with a marker byte, `0x7E`, so the receiver knows where to begin.
2. Next comes the length, from 1 to 32 bytes, and then the data.
3. The last byte is a checksum called CRC-8, calculated from the data.
4. The receiver does the same calculation. If the answers differ, it throws the message away.
5. It reads one byte at a time and never waits, so it can run inside an interrupt.

### What you need

- **Boards:** two Arduino Unos
- **Input:** a potentiometer or any analog sensor
- **Other parts:** a breadboard and jumper wires
- **Software:** the free Arduino IDE, and a USB cable

### Wiring

- Sender pin 1 (TX): receiver pin 0 (RX)
- Sender GND: receiver GND
- Potentiometer: outer pins to 5V and GND, middle pin to A0 of the sender

### Build it yourself

1. Try the logic on a computer first: run `make serial_packets` and then `./serial_packets`.
2. Load `serial_packets.ino` on the first board with `SENDER` set to 1.
3. Set `SENDER` to 0 and load it on the second board.
4. Join the boards using the wiring list. The receiver's LED blinks twice a second.
5. Pull the wire out and push it back. The LED stops, and then recovers by itself.
6. Unplug the signal wire whenever you upload, because USB uses the same pins.

### Result

In simulation, all 32 messages with one damaged bit were rejected.

### Testing

The control logic was checked in simulation, and the Arduino sketch was compiled for the Uno. It has not been tested on physical hardware, so check each part of the circuit as you build.

---

## Line Follower

### What it is

The control program for a small robot that follows a dark line on a light floor.

### The problem it solves

Robots in warehouses often follow lines. Steering hard left or right makes a robot zigzag and lose the track. This controller turns gently for a small error and firmly for a large one.

### How it works

1. Five light sensors look at the floor, and a weighted average gives the position of the line, even between two sensors.
2. A PID controller works out the turn. P reacts to the error now, I to an error that lasts, and D to how fast it is changing.
3. The turn is added to one wheel and taken from the other.
4. If the line disappears, the robot keeps turning toward the side where it last saw it.

### What you need

- **Board:** an Arduino Uno or a compatible board
- **Sensors:** an array of five analog infrared line sensors
- **Motors:** two geared DC motors with wheels, and a caster
- **Motor driver:** an L298N module
- **Power:** a battery pack that suits your motors, such as 7.4 V
- **Body:** a two-wheel robot chassis kit
- **Track:** black electrical tape on a light floor
- **Software:** the free Arduino IDE, and a USB cable

### Wiring

- Line sensors, left to right: A0, A1, A2, A3, A4
- Left motor: ENA to pin 5, IN1 to pin 7, IN2 to pin 8
- Right motor: ENB to pin 6, IN3 to pin 9, IN4 to pin 10
- Remove the ENA and ENB jumpers on the L298N, so the speed can be controlled
- Join the battery ground, the driver ground and the Arduino GND

### Build it yourself

1. Try the logic on a computer first: run `make line_follower` and then `./line_follower`.
2. Build the chassis, with the sensors in front and about 5 mm above the floor.
3. Wire it, with the battery disconnected.
4. Open `line_follower.ino` in the Arduino IDE, choose your board and port, and press Upload.
5. Lift the wheels off the ground and check that both turn forward. Swap a motor's two wires if one runs backward.
6. Switch on. While the LED is lit, slide the robot across the line for five seconds so that it learns light and dark.
7. Tune it: set `KI` and `KD` to 0 and raise `KP` until it follows but wobbles. Then raise `KD` until the wobble stops.

### Result

In simulation, the robot stayed within 1.5 cm of a curved line.

### Testing

The control logic was checked in simulation, and the Arduino sketch was compiled for the Uno. It has not been tested on physical hardware, so check each part of the circuit as you build.

---

## Plant Watering Controller

### What it is

An automatic watering system that checks the soil and gives a plant water when it is dry.

### The problem it solves

Plants die from being forgotten, and also from too much water. A simple timer cannot tell the difference. Water also takes minutes to spread, so a basic sensor system keeps pumping and floods the pot.

### How it works

1. The moisture of the soil is measured once a second.
2. Below 30%, the pump runs for 5 seconds.
3. The system then waits 10 minutes for the water to soak in before it measures again.
4. If the soil is still dry, it repeats, up to four times.
5. After four tries it stops and turns on an alarm light. The tank is empty or the sensor has failed.
6. It stays stopped until a person presses reset.

### What you need

- **Board:** an Arduino Uno or a compatible board
- **Sensor:** a capacitive soil moisture sensor, which does not rust like the cheaper metal type
- **Pump:** a small 5 V water pump and tubing
- **Switch:** a 5 V relay module
- **Power:** a separate 5 V supply for the pump
- **Button:** one push button for reset
- **Tank:** a bottle or tub, kept lower than the electronics
- **Other parts:** a breadboard and jumper wires
- **Software:** the free Arduino IDE, and a USB cable

### Wiring

- Sensor: signal to A0, VCC to 5V, GND to GND
- Relay module: signal to pin 7, VCC to 5V, GND to GND
- Pump: through the relay contacts, on its own 5 V supply
- Pin 2: reset button, GND
- Alarm: the LED on the board

### Build it yourself

1. Try the logic on a computer first: run `make plant_watering` and then `./plant_watering`.
2. Read the sensor in dry air and in a glass of water using the AnalogReadSerial example. Put both numbers in `AIR` and `WATER`.
3. Wire the circuit, and keep it above and away from the water.
4. Open `plant_watering.ino` in the Arduino IDE, choose your board and port, and press Upload.
5. Test the pump in a bucket first, with the sensor in dry air.
6. Set `SOAK_SECONDS` to 10 and empty the tank. Check that the alarm comes on after four tries.
7. Put the soak time back to 600 and connect it to a plant.

### Result

In a two-day simulation, the pot never flooded, and an empty tank always raised the alarm.

### Testing

The control logic was checked in simulation, and the Arduino sketch was compiled for the Uno. It has not been tested on physical hardware, so check each part of the circuit as you build.

---

More of my work: [ebenezermensah.com](https://ebenezermensah.com/projects/)
