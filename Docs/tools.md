# Tools

What we used to build, program, test and present DuoDrive, and how each one helps.

| Tool | What it is | How it helps in this project |
|---|---|---|
| **Arduino IDE** (on a MacBook) | The program where you write the sketch, compile it and upload it over USB | Writes `DuoDrive.ino`, checks for errors, uploads to the Uno. The `Tools > Board` and `Tools > Port` menus must point to the Uno |
| **Serial Monitor** | A text window inside the IDE that shows what the Arduino prints | The sketch prints `Front`, `Left`, `Right` distances and events, which is how we tune thresholds without guessing |
| **Bluetooth controller app** | Any phone app that sends single characters over Bluetooth serial | Sends the F, B, L, R, A, M and other commands. See [bluetooth-commands.md](bluetooth-commands.md) |
| **Multimeter** | Measures voltage, current and continuity | Checks the buck converter output (5.0 V) before connecting, the battery level, and broken wires |
| **Soldering iron** | Joins wires and parts permanently | Noise capacitors on the motors, battery connectors, solid joints that do not shake loose |
| **Jumper wires / breadboard** | Solderless connections | Fast prototyping and changing pins while testing |
| **Screwdrivers, hot glue, standoffs** | Mechanical assembly | Mount motors straight, fix the sonar so it cannot wobble |
| **Laser cutter / 3D printer** | Makes the custom chassis | Gives a flat, rigid board with exact motor and screw holes |
| **Git and GitHub** | Version control and hosting | Keeps every version of the code and shares the project |
| **PowerPoint** | Presentation software | Explains the project to the class |

## Useful habits
- Test one thing at a time: first motors, then sonar, then Bluetooth, then automatic mode.
- Change one setting, test, and write down the result.
- Keep the car on blocks (wheels in the air) the first time you test new code.
