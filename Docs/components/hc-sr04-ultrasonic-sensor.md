# HC-SR04 ultrasonic (sonar) sensor

![HC-SR04 ultrasonic (sonar) sensor](../images/components/hc-sr04-ultrasonic.svg)

## What it is
A distance sensor that works like a **bat**. It sends out a burst of sound too high for humans to hear (40 kHz), and listens for the echo.

## The two "eyes"
The module has two metal cylinders:
- **Transmitter (TX):** a speaker. It sends the sound.
- **Receiver (RX):** a microphone. It listens for the sound coming back.

## How it works, step by step
1. The Arduino sets **TRIG** HIGH for 10 microseconds. This is the "go" signal.
2. The module sends **eight pulses of 40 kHz sound** from the transmitter.
3. The sound travels through the air, hits an object and bounces back.
4. The receiver hears the echo. While the sound is travelling, the **ECHO** pin is held HIGH.
5. The Arduino measures how long ECHO stayed HIGH (`pulseIn`). That is the round-trip time.
6. The distance is calculated:

```
distance (cm) = time (microseconds) x 0.0343 / 2
```

Sound travels about 343 m/s, which is 0.0343 cm per microsecond. We divide by 2 because the sound goes to the object **and back**.
Example: an echo time of 1166 microseconds gives 1166 x 0.0343 / 2, about **20 cm**.

![How the sonar measures distance](../images/sonar-principle.svg)

## Typical specifications
| Item | Value |
|---|---|
| Power | 5 V, about 15 mA |
| Range | about 2 cm to 400 cm |
| Beam | a cone of roughly 15 degrees |
| Accuracy | about 3 mm in ideal conditions |

## Role in DuoDrive
- **Obstacle detection:** while driving in automatic mode, the front reading is checked every 60 ms. Two readings below 30 cm in a row confirm an obstacle.
- **Scanning:** the sensor sits on a servo. The car stops, looks front, left and right, and chooses the side with more space.
- **Reliable readings:** while scanning, five readings are taken per direction and the **median** is used, so one wrong reading cannot cause a wrong turn.
- **Distance on demand:** the `D` command sends the distance to the phone, and `T` runs a test scan.

Pins: TRIG D7, ECHO D8. The sketch uses a 12 ms timeout, about 2 m, so a missing echo does not freeze the car.

## Limits and how the code deals with them
| Problem | Why | What we do |
|---|---|---|
| Soft surfaces (cloth, sofa) | They absorb sound | `NO_ECHO_IS_BLOCKED true` treats "no echo" as blocked |
| Angled walls | The echo bounces away | Same as above, plus a median of five readings |
| Thin or low objects | They miss the cone | Tilt the sensor down 5 to 10 degrees, add a low IR sensor |
| Two sonars at once | They hear each other | Ping them one at a time |

## Upgrade path
VL53L1X laser time-of-flight sensor (narrow beam, works on soft surfaces), or two or three fixed sonars (front-left, front-right, rear).

[Back to the component list](README.md)
