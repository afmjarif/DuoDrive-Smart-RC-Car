<p align="center"><img src="docs/images/logo-circle.svg" width="180" alt="DuoDrive logo"></p>

<h1 align="center">DuoDrive: Smart RC Car</h1>

<p align="center"><b>An Arduino Uno car that you drive from your phone, or that drives itself.</b><br>
Built for the Microprocessor, Microcontroller and Embedded Systems course.</p>

<p align="center">
<img alt="Arduino" src="https://img.shields.io/badge/Arduino-Uno-00878F?logo=arduino&logoColor=white">
<img alt="C++" src="https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus&logoColor=white">
<img alt="Bluetooth" src="https://img.shields.io/badge/Bluetooth-HC--05-2F81F7">
<img alt="License" src="https://img.shields.io/badge/License-MIT-green">
</p>

![DuoDrive demo: manual and automatic mode](docs/images/demo-illustration.svg)

*The picture above is an illustration of the two modes. Add real photos or a GIF of your car in `docs/images/`.*

---

## Table of contents
1. [Overview](#overview)
2. [Features](#features)
3. [The two modes](#the-two-modes)
4. [Hardware and components](#hardware-and-components)
5. [Circuit diagram and wiring](#circuit-diagram-and-wiring)
6. [How it works](#how-it-works)
7. [Bluetooth commands](#bluetooth-commands)
8. [Technologies](#technologies)
9. [Tools](#tools)
10. [Getting started](#getting-started)
11. [Configuration and tuning](#configuration-and-tuning)
12. [Engineering notes](#engineering-notes)
13. [Future plan](#future-plan)
14. [Project structure](#project-structure)
15. [Documentation index](#documentation-index)
16. [Real-life relevance](#real-life-relevance)
17. [Team and license](#team-and-license)

## Overview
DuoDrive is a small robot car with **two driving modes**. In **manual mode** you drive it from a phone over Bluetooth. In **automatic mode** an ultrasonic sensor on a servo looks around, and the car avoids obstacles by itself.

It shows how a microcontroller connects **sensors, decisions and actuators**: it senses (sonar, Bluetooth), processes (a state machine in C++) and acts (motors, buzzer, LED).

**Why we built it.** A normal remote-control car cannot protect itself: a late reaction or a blind corner means a crash. We wanted a small, cheap platform where the car senses its surroundings and decides, to learn the same ideas used in robot vacuums, warehouse robots and driver-assistance systems.

## Features
- Phone control over Bluetooth: forward, backward, left, right, four curved moves, stop
- Horn and headlight control
- Automatic obstacle avoidance with a **servo-mounted sonar** that scans front, left and right
- Smart blocked-path behaviour: back up, check left and right, turn to the freer side, or turn 180 degrees
- **Median filter** of five readings per direction, and a "no echo counts as blocked" rule for soft or angled surfaces
- **Non-blocking code** (`millis()` timing, no long `delay()` calls), so commands work during turns and beeps
- Kick start, software PWM for the right motor, and speed trims to fight drift
- Start-up double beep and a long beep when Bluetooth connects
- Test commands: `D` (distance) and `T` (three-way scan)
- Optional: low IR bumper, manual-mode safety brake, Bluetooth STATE pin

## The two modes
| | Manual mode | Automatic mode |
|---|---|---|
| Who drives | You, from a phone | The car |
| Input | Bluetooth commands | Sonar distance |
| Switch | `M` | `A` |
| Good for | Driving, testing, parking | Obstacle avoidance demo |

Sending any movement command in automatic mode cancels it and returns control to you.

## Hardware and components
Every part has its own file that explains **what it is, how it works, and what it does in this project**.

| Picture | Component | Qty | Role |
|---|---|---|---|
| ![Arduino Uno](docs/images/components/arduino-uno.svg) | [Arduino Uno](docs/components/arduino-uno.md) | 1 | The brain: runs the code and makes every decision |
| ![HC-05 Bluetooth](docs/images/components/hc-05-bluetooth.svg) | [HC-05 Bluetooth](docs/components/hc-05-bluetooth.md) | 1 | Wireless link between the phone and the car |
| ![L298N motor driver](docs/images/components/l298n-motor-driver.svg) | [L298N motor driver](docs/components/l298n-motor-driver.md) | 1 | Switches battery power to the motors (H-bridge) |
| ![N20 gear motors](docs/images/components/n20-gear-motor.svg) | [N20 gear motors](docs/components/n20-gear-motors.md) | 2 | Drive the left and right wheels |
| ![HC-SR04 ultrasonic sensor](docs/images/components/hc-sr04-ultrasonic.svg) | [HC-SR04 ultrasonic sensor](docs/components/hc-sr04-ultrasonic-sensor.md) | 1 | Measures distance with sound (the car's "eyes") |
| ![Micro servo](docs/images/components/micro-servo.svg) | [Micro servo](docs/components/micro-servo.md) | 1 | Turns the sonar to look left, front and right |
| ![Buzzer](docs/images/components/buzzer.svg) | [Buzzer](docs/components/buzzer.md) | 1 | Horn, start-up beeps, obstacle alert |
| ![LED headlight](docs/images/components/led-headlight.svg) | [LED headlight](docs/components/led-headlight.md) | 1 | Front light (with a 220 ohm resistor) |
| ![LiPo battery](docs/images/components/lipo-battery.svg) | [LiPo battery](docs/components/lipo-battery.md) | 1 | Power for motors and electronics |
| ![Ball caster](docs/images/components/ball-caster.svg) | [Ball caster](docs/components/ball-caster.md) | 1 | Supports the front of the car |
| ![Custom chassis board](docs/images/components/custom-chassis.svg) | [Custom chassis board](docs/components/custom-chassis.md) | 1 | Rigid, flat base that carries everything |

Start with the [**sonar sensor guide**](docs/components/hc-sr04-ultrasonic-sensor.md): it explains how a sound burst and an echo become a distance.

## Circuit diagram and wiring
![Circuit diagram](docs/images/circuit-diagram.svg)

| Function | Arduino pins |
|---|---|
| Bluetooth HC-05 | D2 (from TXD), D3 (to RXD, through a divider) |
| Left motor | D5 (ENA), D10 (IN1), D11 (IN2) |
| Right motor | D9 (ENB), D12 (IN3), D13 (IN4) |
| Servo | D6 |
| Sonar | D7 (TRIG), D8 (ECHO) |
| Buzzer | D4 |
| Headlight LED | A0 |
| Optional | A1 IR bumper, A3 HC-05 STATE |

Full details, power layout and a build checklist: [docs/wiring.md](docs/wiring.md).
> The power layout in the diagram is the recommended one. Check it against your own build before powering up.

## How it works
```mermaid
flowchart LR
  Phone["Phone app"] -- "Bluetooth serial" --> HC05["HC-05"]
  HC05 --> UNO["Arduino Uno<br/>state machine"]
  SONAR["HC-SR04 on servo"] -- "distance" --> UNO
  UNO --> DRV["L298N driver"]
  DRV --> M1["Left N20"]
  DRV --> M2["Right N20"]
  UNO --> OUT["Buzzer, LED, servo"]
  BAT["LiPo battery"] -.-> DRV
  BAT -.-> UNO
```
**Sense, process, act.** Sonar and Bluetooth are the inputs, the Arduino decides, and the driver, buzzer and LED are the outputs.

### Automatic mode logic
![Automatic mode flowchart](docs/images/auto-mode-flow.svg)

1. Drive forward and ping the front sonar every 60 ms.
2. Two readings below 30 cm in a row: stop, beep, scan front, left and right.
3. If the front is clear (50 cm or more) and the best direction, go forward. Otherwise, if the best side has 40 cm or more, turn about 90 degrees to it.
4. If all three are blocked: back up a short distance, check **only left and right**. If a side has space, turn to it; if not, turn 180 degrees and drive on.

More detail: [docs/logic.md](docs/logic.md).

## Bluetooth commands
| Key | Action | Key | Action |
|---|---|---|---|
| `F` `B` | Forward, backward | `W` `w` | Headlight on, off |
| `L` `R` | Spin left, right | `V` `v` | Horn on, off |
| `G` `I` | Forward-left, forward-right | `A` | Automatic mode |
| `H` `J` | Backward-left, backward-right | `M` | Manual mode |
| `S` | Stop | `1` `2` `3` | Servo left, centre, right |
| `D` | Send distance | `T` | Test scan |

Full table and app tips: [docs/bluetooth-commands.md](docs/bluetooth-commands.md).

## Technologies
Embedded C/C++ (Arduino framework), GPIO, PWM, UART serial, Bluetooth SPP, ultrasonic time of flight, H-bridge motor control, servo control, differential drive, state machines, non-blocking timing, median filtering and basic power electronics. Each one is explained, with where it is used, in [docs/technologies.md](docs/technologies.md).

## Tools
Arduino IDE, Serial Monitor, a Bluetooth controller app, multimeter, soldering iron, Git and GitHub, and a laser cutter or 3D printer for the chassis. See [docs/tools.md](docs/tools.md).

## Getting started
**You need:** the parts above, a USB data cable and the Arduino IDE (works on macOS, Windows and Linux).

1. **Assemble** the car and wire it following [docs/wiring.md](docs/wiring.md). Keep pins D0 and D1 free.
2. **Open** `src/DuoDrive/DuoDrive.ino` in the Arduino IDE. The folder name must match the file name.
3. **Select** `Tools > Board > Arduino Uno` and the Uno's port (on Mac it looks like `usbmodem...` or `usbserial...`, not the Bluetooth ports).
4. **Upload.** Unplug the battery during upload if it fails.
5. **Pair** your phone with the HC-05 (code `1234` or `0000`) and open a Bluetooth serial controller app.
6. **Test on blocks** first (wheels in the air), then on the floor. You should hear two beeps at start-up.
7. Send `D` to read the distance, `T` to test the scan, `A` for automatic mode.

## Configuration and tuning
All settings are at the top of the sketch: stop distances, motor trims, turn times, beeps and options. See [docs/tuning-guide.md](docs/tuning-guide.md), which also has a troubleshooting table.

## Engineering notes
Problems we hit and how we solved them:
| Problem | Cause | Solution |
|---|---|---|
| Car drifted, and reverse curved | Motors differ; a caster pulls sideways | Per-direction speed trims, ball caster, battery over the axle |
| Right motor only started at full power | The Servo library disables PWM on pin 9 | Full-power kick start plus software PWM |
| Turned toward the wrong side | Servo angle direction, no-echo readings | `SERVO_REVERSED` flag, `T` test, median filter |
| Sonar missed some obstacles | Soft or angled surfaces, thin or low objects | "No echo = blocked", tilt the sensor down, optional IR bumper |
| Slow motors, random resets | L298N voltage drop, supply dips | Planned: buck converter, capacitors, TB6612FNG driver |

**Known limitations:** open-loop turns (timed, not measured), no rear sensor so reversing is blind, one sonar beam only sees one height, and the car is an educational model, not a safety-certified product.

## Future plan
- **Near term:** ball caster and rigid chassis, buck converter, two front sonars, rear sensor, MPU6050 gyro, encoders, better motor driver.
- **Mode 3, line following:** IR reflectance sensors under the front, PD steering control.
- **Mode 4, flying mode for heavy traffic (long-term vision):** needs a different vehicle (multirotor, flight controller, larger battery) and strict safety rules. Plan: mode manager first, then research and a separate small drone.

Details and the line-following algorithm: [docs/future-plan.md](docs/future-plan.md).

## Project structure
```
DuoDrive-Smart-RC-Car/
|-- README.md
|-- LICENSE
|-- .gitignore
|-- src/
|   `-- DuoDrive/
|       `-- DuoDrive.ino          # the sketch (folder name = sketch name)
`-- docs/
    |-- wiring.md                 # pin map, power, build steps
    |-- bluetooth-commands.md     # every command
    |-- logic.md                  # how the code thinks
    |-- technologies.md           # technologies + course link
    |-- tools.md                  # tools and how they help
    |-- tuning-guide.md           # settings + troubleshooting
    |-- future-plan.md            # modes 3 and 4, upgrades
    |-- presentation/             # slides and speech
    |-- components/               # one file per part
    `-- images/                   # logo, circuit, demo, component pictures
```

## Documentation index
- [Components overview](docs/components/README.md)
- [Wiring](docs/wiring.md) | [Commands](docs/bluetooth-commands.md) | [Logic](docs/logic.md)
- [Technologies](docs/technologies.md) | [Tools](docs/tools.md)
- [Tuning and troubleshooting](docs/tuning-guide.md) | [Future plan](docs/future-plan.md)
- [Presentation slides and speech](docs/presentation/)

## Real-life relevance
The same ideas appear in robot vacuums, warehouse robots, parking sensors and automatic emergency braking. DuoDrive also shows how phones control physical devices (IoT, smart homes) and how automation senses, decides and acts. It is a safe, cheap platform to test ideas before building larger systems.

## Team and license
**Team:** A.F.M. Atik Bokhtier Jarif, Md. Tanvir Ahammed, Nasrullah Khan Ferdous, Razeen Inqiyad Adib, Md Jahirul Islam, Al-Amin.
Released under the [MIT License](LICENSE).
