# LiPo battery

![LiPo battery](../images/components/lipo-battery.svg)

## What it is
A **lithium-polymer** rechargeable battery. It is light and can deliver a high current, which is why it is common in RC cars and drones.

## How it works
Each cell is about **3.7 V nominal** (4.2 V full, around 3.3 V nearly empty). Cells in series add voltage: **1S = 3.7 V, 2S = 7.4 V, 3S = 11.1 V**. Check the label on your pack.

## Role in DuoDrive
It powers everything: the motors through the L298N, and the Arduino, Bluetooth module, servo and sonar.

## Things to know
- The L298N loses about 2 V, and the Arduino needs roughly 7 V or more on VIN, so a 2S pack is a practical minimum for this design.
- A weak battery makes the car slower and can reset the Arduino.
- A **buck converter** (set to exactly 5.0 V) gives the electronics a stable supply that does not sag when the motors start.

## Safety (important)
- Charge only with a charger made for LiPo, never unattended.
- Never short the leads or let the pack get punctured, crushed or hot.
- Do not run the pack flat: stop at about 3.3 V per cell, or use a low-voltage alarm or protection board.
- Store it partly charged, in a safe place.

## Upgrade path
Battery voltage monitor (two resistors and an analog pin) with a low-battery warning.

[Back to the component list](README.md)
