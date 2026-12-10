# LED headlight

![LED headlight](../images/components/led-headlight.svg)

## What it is
A **light-emitting diode**: a small component that glows when current flows through it in the right direction. It is polarised: the longer leg is the positive side (anode).

## How it works
An LED needs a **series resistor** to limit the current, or it burns out. With a 5 V pin, a typical LED (about 2 V) and a 220 ohm resistor, the current is roughly (5 - 2) / 220, about 14 mA, which is safe for an Arduino pin.

## Role in DuoDrive
It is the front headlight. Commands: `W` on, `w` off. Pin A0, used as a normal digital output.

## Things to know
- Always use a resistor.
- A brighter light needs a transistor or MOSFET, because an Arduino pin should not supply much more than 20 mA.

## Upgrade path
Several LEDs for brake lights and turn indicators, or a status LED that shows the current mode.

[Back to the component list](README.md)
