# Circuit Cascade (C++ Console Puzzle Game)

**Circuit Cascade** is an 8×8 grid puzzle game in C++ where you rotate and swap wire tiles to connect the **Source (`S`)** to **Batteries (`B`)**. Completing a circuit replaces powered wires with new random tiles, which can trigger chain-reaction **cascades** for up to a `×3` score multiplier.

**Authors:** Shahbaz Khuram (`26F-0715`) & Abdullah Sadiq (`26F-0711`)

---

## Project Structure

```text
Circuit-Cascade/
├── screenshots/                      # Terminal screenshots used in README & Report
│   ├── shot1_level1.png
│   ├── shot2_v1_stage1.png
│   ├── shot3_hint_v4.png
│   └── shot4_phase3_files.png
├── PH23_26F-0715_Shahbaz_Report.pdf  # Full project report (Parts A & B, test logs, reflection)
├── PH2_26F-0715_Shahbaz.cpp          # Phase 2: all logic inside main() (no functions, no files)
├── PH3_26F-0715_Shahbaz.cpp          # Phase 3: 35 functions + highscores.txt persistence
└── README.md
```

---

## Screenshots

### Level 1 Start & Board Colours
![Level 1 Start Screen](screenshots/shot1_level1.png)

### Completing a Circuit (`V1` — Stage 1)
![Test Board V1 Stage 1](screenshots/shot2_v1_stage1.png)

### Hint Search (`V4`)
![Hint on Test Board V4](screenshots/shot3_hint_v4.png)

### Phase 3 High-Score File Tests (`F3` & `F4`)
![Phase 3 File Tests](screenshots/shot4_phase3_files.png)

---

## How to Play

### Goal & Scoring
- Connect `S` to `B` by aligning open wire arms on adjacent tiles.
- **Stage Points:** `powered_wire_tiles × 10 × multiplier + powered_batteries × 100`
- **Cascades:** Stage 1 = `×1`, Stage 2 = `×2`, Stage 3+ = `×3` (max 10 stages per move).
- **Win:** Reach the level's target score before moves run out (`+10` bonus per move left).

### Commands (Case-Insensitive)
| Command | Action | Cost |
| :--- | :--- | :---: |
| `R row col` / `ROTATE row col` | Rotate tile 90° clockwise | 1 move |
| `S row col U/D/L/R` / `SWAP ...` | Swap tile with neighbour | 1 move |
| `H` / `HINT` | Suggests the best single move | Free (limited) |
| `HELP` | Show command & symbol guide | Free |
| `Q` / `QUIT` | Quit level (`Y/N` confirm, not saved) | Free |

### Colour Legend
- **Yellow (`*`):** Powered wire carrying energy
- **Red arm:** Powered wire's open end leading nowhere
- **White:** Connected wire with no energy yet
- **Grey arm:** Open side with no connection
- **Cyan:** Board coordinates (`1`–`8`) and hints

### Levels
| Level | Name | Moves | Target | Hints |
| :---: | :--- | :---: | :---: | :---: |
| 1 | First Spark | 25 | 400 | 3 |
| 2 | Twin Cells | 22 | 1000 | 3 |
| 3 | Power Grid | 20 | 1800 | 2 |

---

## How to Compile & Run

### g++
```bash
g++ -Wall -Wextra -o CircuitCascade_PH2 PH2_26F-0715_Shahbaz.cpp
./CircuitCascade_PH2

g++ -Wall -Wextra -o CircuitCascade_PH3 PH3_26F-0715_Shahbaz.cpp
./CircuitCascade_PH3
```

### Visual Studio
Create a **C++ Console App**, paste either `.cpp` file, build with **Ctrl+Shift+B** (`0 errors, 0 warnings`), and run with **Ctrl+F5**.

---

## High-Score File (`highscores.txt` — Phase 3)
Top 5 scores are saved automatically in `highscores.txt` (loaded with all-or-nothing validation; missing files start empty, damaged files show a warning and reset safely):
```text
3
Ayesha Khan
1850 3
Sam
1320 2
Bilal 7
720 1
```
