# Tuning guide

All settings are `#define` lines or variables at the top of `DuoDrive.ino`.

| Setting | Default | What it does | How to tune |
|---|---|---|---|
| `SERVO_REVERSED` | false | Swaps left and right scan directions | Put your hand on the car's left, send `T`; if the small number is under Right, set `true` |
| `FRONT_STOP_DIST` | 30 | Obstacle distance (cm) in automatic mode | Raise for a faster car |
| `FRONT_CLEAR_DIST` | 50 | Front must be this free to go straight after a scan | |
| `SIDE_OPEN_DIST` | 40 | A side needs this much space to turn into | Raise if it turns into tight gaps |
| `NO_ECHO_IS_BLOCKED` | true | Count "no echo" as blocked | Set `false` in very open areas |
| `LEFT_FWD_SPEED` | 255 | Left motor forward speed | Change in steps of 2 to 3 only |
| `LEFT_BACK_SPEED` | 255 | Left motor reverse speed | Trim reverse drift |
| `RIGHT_BACK_DUTY` | 255 | Right motor reverse trim | Lower it if reverse curves one way |
| `LEFT_CURVE_SPEED`, `RIGHT_CURVE_DUTY` | 200 | Inner wheel speed on G, I, H, J | Lower for sharper curves |
| `TURN_MS` | 600 | Time for about a 90 degree turn | Adjust on your floor and battery |
| `TURN_AROUND_MS` | 1200 | Time for about a 180 degree turn | Adjust |
| `BACK_MS` | 400 | Length of the back-up | |
| `PIVOT_TURNS` | false | `true` pivots on one wheel instead of spinning | Spin turns match the original code |
| `CONNECT_BEEP_MS` | 2000 | Long beep length (2000 to 3000) | |
| `USE_BT_STATE_PIN` | false | Beep at the moment of connection | Wire STATE to A3, then `true` |
| `USE_IR_BUMPER` | false | Enable the low IR sensor on A1 | |
| `MANUAL_SAFETY_BRAKE` | false | Stop in manual mode near obstacles | |

## Troubleshooting
| Problem | Likely cause | Fix |
|---|---|---|
| "programmer is not responding" on upload | Wrong port, charge-only cable, or a module on D0/D1 | Unplug anything from D0/D1 and the battery; use a data USB cable; pick the `usbmodem` or `usbserial` port, not the Bluetooth ones |
| No Arduino in Tools > Port (Mac) | Cable, adapter, or clone chip driver | Try another cable and USB-C adapter; for CH340 clones install the CH340 driver |
| Car drifts in a straight line | Motors differ, or the caster pulls | Trim speeds; fit a ball caster; keep the battery over the axle |
| Reverse curves but forward is straight | Caster trailing differently, or motors differ in reverse | Trim `RIGHT_BACK_DUTY` or `LEFT_BACK_SPEED` |
| Turns toward the wrong side | Servo scan direction | `SERVO_REVERSED`, and use `T` to test |
| Sonar misses objects | Beam too high, soft or angled surface | Tilt the sensor down; add a low IR sensor |
| Random resets | Voltage dips when motors start | Buck converter and a 470 to 1000 uF capacitor |
| Slow car | Voltage drop, low battery, low-RPM motors | Charged battery, higher RPM motors, TB6612FNG driver |
