# Line-following car that drives around obstacles

A small Arduino car that follows a path of black tape on the floor and goes around obstacles on its own. I built it with the help of Claude AI, with zero hardware experience.

**Watch the build:** https://youtu.be/DjczzJO9LHU

## What is here

| Folder | What it does |
|---|---|
| `car` | The final code that runs the car |
| `test_parts` | Tests the line sensor, distance sensor, servo and motors one at a time |
| `line_check` | Tells you what is wrong with each eye of the line sensor |
| `sensor_check` | Checks only the distance sensor |
| `head_check` | The head points to the eye that sees the tape |
| `turn_check` | Measures the 90 degree turns |

All the connections are in [WIRING.md](WIRING.md).

## Parts

- Arduino Uno
- 2 motors with wheels, and a chassis
- Motor driver board (with ENA, IN1 to IN4 and ENB pins)
- 5-eye line sensor
- Distance sensor with TRIG and ECHO pins, on a servo motor
- Breadboard and jumper wires
- 4 alkaline AA batteries for the motors, and a USB power bank for the Arduino
- Black tape for the track

## How to run it

1. Wire everything as shown in [WIRING.md](WIRING.md).
2. Open `test_parts/test_parts.ino` in the Arduino IDE, upload it, and test each part.
3. Run `turn_check` on the floor to measure your car's turns.
4. Copy your numbers into SETTINGS at the top of `car/car.ino`, then upload it.

The numbers in SETTINGS are for my car. Yours will need different ones, because motors, batteries and floors differ.

The line sensor must almost touch the floor, with a gap of 1 to 2 mm. This fixed most of my problems.

## Safety

I skipped the fuse in my build. **Please use one in yours.** WIRING.md says where it goes and which size to use. Use only alkaline AA batteries, and run the car on the floor, away from stairs and small children.
