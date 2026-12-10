# Future plan

## Near-term upgrades
- Ball caster and a rigid, well-balanced custom chassis.
- Buck converter (5.0 V) for the Uno, servo and sensors.
- Two fixed front sonars (front-left, front-right) and a rear IR or sonar sensor for safe reversing.
- MPU6050 gyro for automatic drift correction and exact turns; N20 motors with encoders.
- TB6612FNG motor driver for more speed and battery life.
- Battery voltage monitor with a low-battery warning.

## Mode 3: Line following
**Goal:** the car follows a line (black tape on a light floor) by itself.

**Hardware:** 3 to 5 IR reflectance sensors (TCRT5000 type) mounted in a row under the front edge, pointing at the floor. Free pins A1 to A5 are enough.

**How it works:** a dark line reflects less infrared light than the floor. Each sensor tells whether it sees the line. The car steers to keep the line under the middle sensor.

**Algorithm outline:**
```
position = weighted average of the sensors that see the line   (for example -2 ... +2)
error    = position - 0                                          (0 = centred)
correction = Kp * error + Kd * (error - lastError)               (PD control)
leftSpeed  = baseSpeed - correction
rightSpeed = baseSpeed + correction
```
**Integration:** add a new command (for example `N` for line mode) and a new branch next to `autoMode`. The existing `drive()` function and motor trimming are reused. A test track and the `Kp`, `Kd` and base speed need tuning like the other settings.

## Mode 4: Flying mode for heavy traffic (long-term concept)
**Vision:** when a road is jammed, the vehicle lifts off and passes over the traffic.

**An honest engineering view:** a ground car built on an Arduino Uno and an L298N cannot fly. A flying mode needs a different kind of vehicle: lift motors and propellers (a multirotor), electronic speed controllers, a flight controller with an IMU, and a much bigger battery, because flight uses far more power than driving. Hybrid drive-and-fly robots exist in research, so this is a real direction, but it is a major step.

**A realistic path:**
1. **Mode manager (software):** make a clean structure where each mode (manual, automatic, line, flight) is a separate state, and a manager switches between them.
2. **Traffic-jam detection:** decide when to switch, for example from slow speed plus obstacles in all directions, or from traffic data on a phone.
3. **Simulation and a separate small drone:** learn flight control on a proven flight controller before combining it with the car.
4. **Hybrid prototype:** study ways to add lift to the chassis (ducted fans or a foldable frame), then test in a safe, open area.
5. **Safety and law:** collision avoidance, a safe landing and fail-safes, and the rules for flying in public airspace must be solved before any real use.

**Presenting it:** describe Mode 4 as research and vision, not as something DuoDrive can do today.

## Other ideas
Wi-Fi/ESP32 control with a phone web page, a camera (ESP32-CAM) for live video, a custom PCB shield, a phone app with a joystick and live distance display, mapping with encoders and a gyro.
