# Bluetooth commands

The car reads **single characters** at 9600 baud. Any Bluetooth serial app that can send characters will work; the layout below is the common "Bluetooth RC car" style.

| Key | Action | Key | Action |
|---|---|---|---|
| `F` | Forward | `W` | Headlight on |
| `B` | Backward | `w` | Headlight off |
| `L` | Spin left | `V` | Horn on |
| `R` | Spin right | `v` | Horn off |
| `G` | Forward-left curve | `A` | **Automatic mode** |
| `I` | Forward-right curve | `M` | **Manual mode** (and stop) |
| `H` | Backward-left curve | `1` / `2` / `3` | Servo left / centre / right |
| `J` | Backward-right curve | `D` | Send the distance to the phone |
| `S` | Stop | `T` | Test scan (shows Left, Front, Right) |

## Messages the car sends back
`DUODRIVE READY`, `AUTO MODE ON`, `MANUAL MODE`, `OBSTACLE!`, `TURN LEFT`, `TURN RIGHT`, `ALL BLOCKED - BACK`, `TURN AROUND`, and scan results like `Left: 63 | Front: 49 | Right: 200 cm`.

## First connection
1. Power the car and pair the phone with the HC-05 (default code usually `1234` or `0000`).
2. Open the app and connect.
3. The car gives a **long beep** on the first command (or at the moment of connection if the STATE pin is wired).
