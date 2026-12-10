# N20 gear motors

![N20 gear motors](../images/components/n20-gear-motor.svg)

## What it is
A tiny brushed DC motor (about 12 mm wide) with a **metal gearbox** attached. The gearbox trades speed for torque (turning force) so a very small motor can move a car.

## How it works
- Current through the motor coil in a magnetic field creates rotation. Reversing the current reverses the direction.
- The gearbox slows the fast motor shaft down by a fixed ratio (for example 1:100) and increases the force.
- Speed is changed by changing the average voltage (PWM).

## Typical specifications (check your motors' label)
| Item | Value |
|---|---|
| Rated voltage | 3 V, 6 V or 12 V versions exist |
| Output speed | from about 30 to over 1000 RPM, depending on the gear ratio |
| Current | a few hundred mA running, higher when stalled |

## Role in DuoDrive
Two motors, one per side. Driving both the same way moves the car straight. Driving them in opposite directions spins the car on the spot, which the automatic mode uses for 90° and 180° turns. No steering mechanism is needed. This is **differential drive**.

## Things to know
- Two "identical" motors are never exactly alike. One side runs slightly faster, so the car drifts. Use `LEFT_FWD_SPEED`, `LEFT_BACK_SPEED` and `RIGHT_BACK_DUTY` to trim.
- **Speed is limited by the gear ratio.** For a faster car, choose a higher-RPM version.
- Solder a 100 nF ceramic capacitor across each motor to reduce electrical noise that disturbs the sonar and servo.

## Upgrade path
N20 motors with magnetic encoders (count wheel turns for distance and straight driving).

[Back to the component list](README.md)
