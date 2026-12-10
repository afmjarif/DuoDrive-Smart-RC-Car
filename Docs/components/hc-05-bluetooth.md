# HC-05 Bluetooth module

![HC-05 Bluetooth module](../images/components/hc-05-bluetooth.svg)

## What it is
A small radio module that creates a **wireless serial cable** between your phone and the Arduino. It uses classic Bluetooth (the *Serial Port Profile*, SPP).

## How it works
1. The module advertises itself. You pair your phone with it (the default pairing code is usually `1234` or `0000`).
2. After pairing, anything the phone sends is delivered to the module's **TXD** pin as normal serial data (UART). Anything the Arduino writes to **RXD** goes to the phone.
3. To the Arduino it looks like a serial port, so `Bluetooth.read()` returns the characters you press in the app.

## Typical specifications
| Item | Value |
|---|---|
| Bluetooth | Classic (2.0 + EDR), SPP |
| Default data speed | 9600 baud |
| Power | 3.6 to 6 V on most breakout boards (5 V works) |
| Logic level | **3.3 V** on the data pins |
| Range | roughly 10 m in open space |

## Role in DuoDrive
It carries every manual command (F, B, L, R, A, M and so on) from the phone to the car, and sends text back (`AUTO MODE ON`, `Left: 40 | Front: 25 | Right: 60`). Wired to D2 (receives from HC-05 TXD) and D3 (sends to HC-05 RXD).

## Wiring notes
- **RXD is a 3.3 V input.** The Arduino sends 5 V, so use a voltage divider (for example 1 kΩ in series, 2 kΩ to ground). Many modules survive without it, but the divider is the safe way.
- Some modules have a **STATE** pin that goes HIGH when a phone is connected. Connect it to A3 and set `USE_BT_STATE_PIN true` to play the long connect beep at the moment of connection.

## Common problems
- Garbled characters: baud rate mismatch (the sketch uses 9600).
- Cannot pair: module is in AT mode (LED blinks slowly), or already connected to another phone.
- Uploads fail: HC-05 attached to D0/D1. Use D2/D3 as in this project.

## Upgrade path
ESP32 (built-in Bluetooth and Wi-Fi) or HM-10 (Bluetooth Low Energy).

[Back to the component list](README.md)
