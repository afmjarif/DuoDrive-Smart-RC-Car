# Micro servo motor

![Micro servo motor](../images/components/micro-servo.svg)

## What it is
A motor that turns to a **chosen angle** (usually 0 to 180 degrees) and holds it. Inside are a small DC motor, gears and a position sensor with a control circuit.

## How it works
The servo is controlled by a **pulse every 20 ms** (50 Hz). The pulse width sets the angle: about 1 ms is one end, 1.5 ms is the centre, 2 ms is the other end. The built-in circuit compares the target with its position sensor and drives the motor until they match.
In Arduino: `myServo.write(90);` sends the centre position.

## Typical specifications (SG90-type micro servo)
| Item | Value |
|---|---|
| Voltage | about 4.8 to 6 V |
| Travel | about 180 degrees |
| Wires | signal (orange/yellow), power (red), ground (brown/black) |

## Role in DuoDrive
The HC-SR04 is mounted on the servo, so the car can **look around** without turning its body: centre (90), left (160) and right (20). Signal pin D6. If left and right are swapped, set `SERVO_REVERSED true`; the `T` test command helps check this.

## Things to know
- The Servo library takes Timer1, which disables PWM on pins 9 and 10.
- `SERVO_DETACH_IDLE true` stops the servo signal when idle, which removes jitter and reduces electrical noise.
- A servo draws a current spike when it moves. A weak 5 V supply can reset the Arduino, so a buck converter and a capacitor help.
- Do not drive the servo to its absolute ends (0 and 180); the sketch uses 20 and 160.

## Upgrade path
A second servo for tilting the sensor up and down, or a steering servo for a car-style build.

[Back to the component list](README.md)
