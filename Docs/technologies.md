# Technologies

| Technology | What it is | Where DuoDrive uses it |
|---|---|---|
| **Embedded C/C++ (Arduino framework)** | Programming a microcontroller directly | The whole sketch |
| **Microcontroller (ATmega328P)** | CPU, memory and peripherals on one chip | Arduino Uno |
| **GPIO** | Pins used as simple on/off inputs or outputs | Buzzer, LED, motor direction pins, sonar TRIG/ECHO |
| **PWM** (pulse-width modulation) | Switching on/off very fast to vary average power | Motor speed on ENA; servo control; software PWM for ENB |
| **UART serial** | Two-wire serial data (TX, RX) | Bluetooth link and Serial Monitor at 9600 baud |
| **Bluetooth SPP** | Wireless serial cable | HC-05 to the phone |
| **Ultrasonic time of flight** | Distance from echo time | HC-SR04 |
| **H-bridge motor driving** | Reversible motor control | L298N |
| **Servo control** | Angle set by a pulse width | Sonar scanning |
| **Differential drive** | Steering by running the two wheels at different speeds or directions | Turns and in-place spins |
| **State machine** | Code organised as named states and transitions | Automatic mode |
| **Non-blocking timing** (`millis()`) | Time checks instead of waiting | Whole program |
| **Median filtering** | Remove noise spikes from sensor data | Sonar readings |
| **Power electronics** | Batteries, voltage drops, regulators, noise | LiPo, L298N, planned buck converter |
| **Version control** | Tracking changes | Git and GitHub |

## Link to the course (Microprocessor, Microcontroller and Embedded Systems)
| Course topic | Where it shows up |
|---|---|
| Microcontroller vs microprocessor | One-chip ATmega328P; a PC CPU needs external RAM and I/O |
| Memory (flash, SRAM) | 32 KB flash for code, 2 KB RAM that forced careful coding |
| I/O ports and peripherals | GPIO, timers, UART |
| Timers and interrupts | `millis()`, PWM, SoftwareSerial |
| Serial communication | Bluetooth UART |
| Sensor interfacing | Ultrasonic sensor timing |
| Actuator control | Motors, servo, buzzer, LED |
| Real-time behaviour | The car must react in milliseconds |
| Sense, process, act | The structure of the whole system |
