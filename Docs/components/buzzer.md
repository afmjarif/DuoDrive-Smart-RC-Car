# Buzzer (horn)

![Buzzer (horn)](../images/components/buzzer.svg)

## What it is
A small sound maker. An **active buzzer** contains its own oscillator: give it power and it beeps at a fixed pitch. A **passive buzzer** needs the Arduino to generate the tone.

## How it works
Inside is a thin piezo disc or a magnetic coil that vibrates when voltage is applied. The vibration moves the air and makes sound.

## Role in DuoDrive
The sketch drives it with simple HIGH/LOW, which suits an **active** buzzer. Pin D4. It is used for:
- a manual horn (`V` on, `v` off),
- a double beep at start-up,
- a long beep (2 to 3 seconds) when Bluetooth connects,
- a short beep when automatic mode detects an obstacle.

## Things to know
- If the buzzer makes only a click, it is probably a passive type. Use `tone(pin, frequency)`.
- Beeps in the sketch use `millis()` timing, so the car does not stop thinking while a beep plays.

## Upgrade path
Different beep patterns for different events (low battery, reverse), or a small speaker.

[Back to the component list](README.md)
