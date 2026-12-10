# Logic: how the code thinks

Everything described here lives in [`src/DuoDrive/DuoDrive.ino`](../src/DuoDrive/DuoDrive.ino).

## 1. The main loop never waits
`loop()` repeats thousands of times per second. Each pass it does a little work and returns:

```
readBluetooth()  ->  btConnectCheck()  ->  automaticDrive() or manual scan/safety
hornUpdate()     ->  servoIdleCheck()  ->  updateMotors()
```

The code avoids `delay()` and uses `millis()` timestamps instead ("do this when 400 ms have passed"). Because nothing blocks, the car still reads Bluetooth commands while it is turning, backing up or beeping. This is called **non-blocking timing**.

## 2. Commands (manual mode)
`readBluetooth()` reads one character at a time and `handleCommand()` runs a `switch`. Any movement command first calls `goManual()`, so a manual command always cancels automatic mode.

## 3. Motors
- `drive(leftDir, leftSpeed, rightDir, rightDuty)` is the single function that sets both motors. All movement functions (`forward`, `turnLeft`, ...) call it.
- Direction codes: `1` forward, `-1` backward, `0` stop, `2` brake.
- **Kick start:** for 120 ms after starting, both motors get full power so they begin moving, then settle to the set speed.
- **Reverse pause:** a 60 ms stop before reversing direction protects the L298N.
- **Software PWM on the right motor:** the Servo library disables hardware PWM on pin 9, so `updateMotors()` creates a 10 ms on/off pattern in code when the right motor needs less than full power.
- Trim values (`LEFT_FWD_SPEED`, `LEFT_BACK_SPEED`, `RIGHT_BACK_DUTY`) correct drift.

## 4. Reading the sonar reliably
- `pingOnce()` sends a 10 microsecond trigger and measures the echo with `pulseIn` (12 ms timeout). Returns 0 for "no echo".
- `getDistance()` takes **five** readings and returns the **median**. A single noise spike lands at the end of the sorted list and is ignored.
- While driving forward, one quick ping every 60 ms is used. **Two readings in a row** below 30 cm are needed, so one false reading does not stop the car.
- **No echo while driving counts as blocked** (`NO_ECHO_IS_BLOCKED true`), because soft or angled surfaces often return nothing.

## 5. The 3-direction scan
`startScan()` and `updateScan()` form a small step-by-step routine (also non-blocking): look front, then left, then right, then return to centre. `startScanSides()` skips the front and is used after backing up.

## 6. Automatic mode state machine
There are four states:

| State | What happens | Leaves when |
|---|---|---|
| `A_FORWARD` | Drive and watch the front sonar | Obstacle confirmed: stop, beep, go to `A_SCAN` |
| `A_SCAN` | Look front, left, right | Scan finished: `decideAfterScan()` |
| `A_BACK` | Reverse for `BACK_MS` | Time is up: scan left and right only |
| `A_TURN` | Turn for `turnMs` | Time is up: stop and drive forward |

### Decision rules (`decideAfterScan()`)
| Situation | Action |
|---|---|
| First look, front at least 50 cm and the clearest | Drive forward |
| First look, best side at least 40 cm | Turn about 90 degrees to the freer side |
| First look, everything blocked | Back up, then scan left and right only |
| After backing up, a side has at least 40 cm | Turn about 90 degrees to that side |
| After backing up, no side has space | Turn about 180 degrees and drive on |

The 50 cm "clear" and 30 cm "stop" thresholds are different on purpose (**hysteresis**). It stops the car from flip-flopping when the distance is close to a single limit.

![Automatic mode flowchart](images/auto-mode-flow.svg)

## 7. Extras
- **Servo idle detach:** the servo signal is stopped when not in use to avoid jitter.
- **Beeps:** `beep(ms)` turns the buzzer on and `hornUpdate()` turns it off later, without waiting.
- **Optional manual safety brake:** `MANUAL_SAFETY_BRAKE true` stops the car in manual mode if something is within 12 cm in front.
- **Optional IR bumper** on A1 for low objects the sonar misses.
