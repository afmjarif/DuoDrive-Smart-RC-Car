# L298N motor driver

![L298N motor driver](../images/components/l298n-motor-driver.svg)

## What it is
A **dual H-bridge** driver board. An Arduino pin can only supply a few milliamps, but a motor needs hundreds. The L298N takes the Arduino's weak signals and switches the battery's power to the motors.

## How it works
An H-bridge is four switches arranged like the letter H around the motor.
- Close the top-left and bottom-right switches: current flows one way, the motor turns **forward**.
- Close the other diagonal: current flows the other way, the motor turns **backward**.

Each motor has two direction inputs and one enable input:

| IN1 | IN2 | Result (left motor) |
|---|---|---|
| HIGH | LOW | Forward |
| LOW | HIGH | Backward |
| LOW | LOW | Stop (coast) |
| HIGH | HIGH | Brake |

The **enable pin** (ENA / ENB) accepts **PWM**: switching on and off very fast. A 50% duty cycle gives roughly half power, which sets the speed.

## Typical specifications
| Item | Value |
|---|---|
| Channels | 2 (two motors) |
| Motor supply | about 5 to 35 V |
| Current | about 2 A per channel (needs a heat sink at higher loads) |
| Voltage drop | about 2 V lost inside the chip |

## Role in DuoDrive
It drives the two N20 motors from the Arduino pins: ENA D5, IN1 D10, IN2 D11 (left) and ENB D9, IN3 D12, IN4 D13 (right). The sketch uses all four direction combinations to go forward, backward and spin in place.

## Things to know
- The **2 V drop** is a main reason small motors run slower than expected: a 7.4 V battery leaves about 5.4 V at the motors.
- The L298N gets warm. Keep air around it.
- The small jumper caps on ENA and ENB must be removed when the Arduino controls the enable pins.

## Upgrade path
TB6612FNG or DRV8833: much smaller voltage drop, so faster motors and longer battery life.

[Back to the component list](README.md)
