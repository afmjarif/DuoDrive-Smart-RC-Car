# Wiring

![Circuit diagram](images/circuit-diagram.svg)

*The pin numbers come straight from `DuoDrive.ino`. The power layout is the recommended one: check it against your build before powering up.*

## Pin map
| Arduino pin | Connects to | Purpose |
|---|---|---|
| D2 | HC-05 TXD | Bluetooth receive |
| D3 | HC-05 RXD (through a voltage divider) | Bluetooth transmit |
| D4 | Buzzer + | Horn |
| D5 | L298N ENA | Left motor speed (PWM) |
| D10 | L298N IN1 | Left motor direction |
| D11 | L298N IN2 | Left motor direction |
| D9 | L298N ENB | Right motor speed |
| D12 | L298N IN3 | Right motor direction |
| D13 | L298N IN4 | Right motor direction |
| D6 | Servo signal | Sonar scan |
| D7 | HC-SR04 TRIG | Start a measurement |
| D8 | HC-SR04 ECHO | Read the echo time |
| A0 | LED + (through 220 ohm) | Headlight |
| A1 | IR sensor OUT (optional) | Low obstacle sensor |
| A3 | HC-05 STATE (optional) | Bluetooth connect beep |

## Power
| Rail | Feeds |
|---|---|
| Battery + | L298N VS (motor supply) and Arduino VIN |
| Arduino 5V | HC-05 VCC, servo, HC-SR04 VCC |
| GND | Joined everywhere: battery, Uno, L298N, every module |

**Planned improvement:** a buck converter set to 5.0 V for the Uno, servo and sensors, so motor current spikes do not disturb them.

## Step by step
1. Mount the parts on the chassis and make sure the motors are straight.
2. Wire the L298N to the motors and the Arduino control pins first.
3. Add the servo and the sonar.
4. Add the HC-05 with the voltage divider on RXD.
5. Add the buzzer and the LED with its resistor.
6. **Check all grounds are connected** and that nothing is on pins D0 and D1.
7. Connect USB only (no battery) and upload the sketch.
8. Put the car on blocks, connect the battery and test each command.
