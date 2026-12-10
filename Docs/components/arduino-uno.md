# Arduino Uno (the brain)

![Arduino Uno (the brain)](../images/components/arduino-uno.svg)

## What it is
The Arduino Uno is a small circuit board built around the **ATmega328P microcontroller**. A microcontroller is a whole tiny computer on one chip: CPU, memory and input/output pins together. You write a program (a *sketch*), upload it over USB, and the chip runs it forever.

## How it works
- The CPU runs your code at 16 MHz, one instruction after another.
- The program lives in **flash memory** (32 KB) and survives power loss. Variables live in **SRAM** (2 KB) and are lost when power is removed.
- Pins can be switched **HIGH (5 V)** or **LOW (0 V)** to control things, or read to sense things (GPIO).
- Built-in **timers** make PWM (variable power) and keep time (`millis()`). The built-in **UART** handles serial communication.

## Typical specifications
| Item | Value |
|---|---|
| Chip | ATmega328P |
| Logic level | 5 V |
| Clock | 16 MHz |
| Flash / SRAM / EEPROM | 32 KB / 2 KB / 1 KB |
| Digital pins | 14 (6 can do PWM: 3, 5, 6, 9, 10, 11) |
| Analog inputs | 6 (A0 to A5, also usable as digital pins) |

## Role in DuoDrive
It is the **decision maker**. It reads Bluetooth commands and sonar distances, runs the manual/automatic logic, and drives the motors, servo, buzzer and LED. An earlier build of the sketch used about a quarter of the flash and RAM, so there is plenty of room to grow.

| Pin | Use |
|---|---|
| D2, D3 | Bluetooth (SoftwareSerial RX, TX) |
| D4 | Buzzer |
| D5, D10, D11 | Left motor (ENA, IN1, IN2) |
| D9, D12, D13 | Right motor (ENB, IN3, IN4) |
| D6 | Servo |
| D7, D8 | Sonar TRIG, ECHO |
| A0 | Headlight LED |
| A1, A3 | Optional: IR bumper, Bluetooth STATE |

## Things to know
- **Do not use pins D0 and D1** for modules. They are shared with the USB serial line, and anything attached there blocks uploading ("programmer is not responding").
- The Servo library uses Timer1, which **disables PWM on pins 9 and 10**. That is why the right motor enable (pin 9) uses on/off and software PWM in this code.
- Only 2 KB of RAM: avoid big arrays and `String` objects.

## Upgrade path
Arduino Mega (more pins), Nano (smaller), or ESP32 (Wi-Fi, faster, more memory).

[Back to the component list](README.md)
