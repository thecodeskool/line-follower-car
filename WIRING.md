# Wiring: power bank + 4 AA version

- **Power bank -> Arduino**, through the blue USB cable. Runs the Arduino, sensors and servo.
- **4 AA box -> motor driver.** Runs only the motors.

**While wiring: no AA batteries in the box, blue cable unplugged.**
Left and right mean your left and right when you stand behind the car.

## 1. Motor driver: pull off three plastic caps

Pull off the caps on **ENA**, **ENB** and the one near the screw terminals (**5V**). Keep them safe.
The 5V cap must be OFF in this version.

## 2. Motors -> driver screw terminals

| From | To |
|---|---|
| Left motor, either wire | OUT1 |
| Left motor, other wire | OUT2 |
| Right motor, either wire | OUT3 |
| Right motor, other wire | OUT4 |

Tug each wire gently. It must not slide out.

## 3. Driver pins -> Arduino (6 male-female wires)

| Driver | Arduino |
|---|---|
| ENA | 5 |
| IN1 | 7 |
| IN2 | 8 |
| IN3 | 9 |
| IN4 | 10 |
| ENB | 6 |

ENA and ENB may have two pins each. Use the one in line with IN1 to IN4.

## 4. Breadboard: make a 5V row and a GND row

The 5 holes in a short row, on one side of the middle groove, are joined inside.
Pick one row for 5V and a different row for GND, a few rows apart. Each row gets exactly 5 wires.

| 5V row | GND row |
|---|---|
| Arduino **5V** (not 3.3V) | Arduino GND |
| Line sensor 5V (or VCC) | Line sensor GND |
| Distance sensor VCC | Distance sensor GND |
| Servo red | Servo brown |
| Driver **5V** screw terminal | Driver **GND** screw terminal |

Use male-female wires for the two sensors and male-male wires for the rest.
The driver sits at the back, so its 5V and GND wires need to be long: join one male-male and one male-female wire for each, and tape the joint.

The black switch in the plate is not used. Keep all wires off it.

## 5. Signal wires -> Arduino

| From | Arduino |
|---|---|
| Line sensor OUT1 (left side of car) | A0 |
| Line sensor OUT2 | A1 |
| Line sensor OUT3 | A2 |
| Line sensor OUT4 | A3 |
| Line sensor OUT5 | A4 |
| Distance sensor TRIG | 12 |
| Distance sensor ECHO | 11 |
| Servo yellow | 3 |

Go by the names printed on the sensors, not by the wire colours.

## 6. AA box -> DC plugs -> driver

This first version has **no fuse**. Nothing cuts the power if + touches -, so use **alkaline AA only**, never rechargeable or purple cells.

1. AA box **red** -> **+** screw of the DC **socket** (short, wide metal ring).
2. AA box **black** -> **-** screw of the DC socket.
3. DC **plug** (long, thin metal tube) **+** -> driver **12V** terminal, using two male-male wires side by side.
4. DC **plug** **-** -> driver **GND** terminal, using two male-male wires side by side.

**Later, add the fuse:** it goes in the AA box's red wire, between the box and the socket. The holder comes with a 10 A fuse, which is too big. Fit 3 A or 5 A (7.5 A at most).

The driver's GND terminal now holds three wires: two from the plug and one from the GND row.

## Never do these

- Don't connect anything to the Arduino's **VIN** pin.
- Don't let **12V** touch **5V** or **GND** at the driver. They sit side by side, so check for loose strands.
- Don't put the 5V cap back on the driver.
- Don't use the purple lithium cells.

## Turning on

1. Check every wire against the tables above before the first power-up. I also sent Claude a clear photo of mine.
2. Blue cable first, with the AA plug still out. Unplug at once if anything gets hot, smells or smokes.
3. AA plug second, with the wheels off the table. The wheels can start at once.

**On:** power bank first, then AA plug. **Off:** pull the AA plug first.
Take the AAs out when you finish. Use the car only on the floor, away from stairs and small children.

## Testing (test_parts)

Upload `test_parts`, open Serial Monitor at 9600 and send a letter.

| Letter | AA plug | What should happen |
|---|---|---|
| l | out | Five numbers. They change when tape is under each eye |
| d | out | Distance in cm |
| s | out | The sensor's head turns left, right, centre |
| m | in, wheels off the table | Left wheel, then right wheel, both forwards |

If a wheel runs backwards, swap that motor's two wires at the driver.

Then measure the turns with `turn_check`, on the floor, with the power bank and AA plug in.
Hold your hand 10 cm in front of the distance sensor for 1 second, then step away. It makes 4 left turns, waits, then makes 4 right turns.
After each set the car should face the way it started. If not, change `TURN_LEFT_MS` or `TURN_RIGHT_MS`. This car: left 400, right 680.

Copy both numbers into `car.ino`, then upload `car`. The head looks to both sides and must end up facing straight ahead.

The line sensor's eyes must almost touch the floor (a gap of 1 to 2 mm).
