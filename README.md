# 💣 Bomb Defusal Unit — Number Guessing Game

A terminal-based C++ game where you race against a limited attempt count to guess a secret deactivation code. Built on a classic number guessing loop with a bomb defusal theme.

---

## Compilation

```bash
g++ -std=c++17 -o bomb bomb_defusal.cpp
./bomb
```

---

## How to Play

On launch you get three commands:

| Key | Action |
|-----|--------|
| `P` | Start a new mission (choose threat level) |
| `S` | View debrief / scoreboard for this session |
| `Q` | Quit and print final debrief |

### Flow

1. Press `P` → choose a threat level
2. Enter numeric codes when prompted
3. After each wrong guess you receive:
   - **Direction** — go higher or lower
   - **Signal reading** — proximity hint (see table below)
   - **Wire bar** — visual display of remaining attempts
4. Guess the code before attempts run out to defuse the bomb

---

## Threat Levels

| Level | Code Range | Attempts |
|-------|-----------|----------|
| Recruit | 1 – 50 | 9 |
| Operative | 1 – 100 | 7 |
| Critical | 1 – 200 | 6 |
| Black Site | 1 – 500 | 5 |

---

## Signal Readings

| Signal | Proximity (% of range) |
|--------|------------------------|
| `[CRITICAL]` | ≤ 2% |
| `[VERY HOT]` | ≤ 5% |
| `[HOT]` | ≤ 10% |
| `[WARM]` | ≤ 20% |
| `[COOL]` | ≤ 35% |
| `[COLD]` | ≤ 50% |
| `[STATIC]` | > 50% |

---

## Wire Bar

```
[####.......]  4 of 9 attempts remaining
 ^^^^  used
     ^^^^^^^ remaining
```

`#` = attempt remaining · `.` = attempt consumed

---

## Session Scoreboard

Tracked in memory for the current run. Displays on `S` or `Q`:

```
| Threat Level  | Outcome    | Attempts  |
| Operative     | DEFUSED    | 5         |
| Black Site    | DETONATED  | 5         |
```

---

## File Structure

```
bomb_defusal.cpp   — full source
README.md          — this file
```

---

## Notes

- Uses `srand(time(0))` — different secret each run
- Input validation rejects non-digits and out-of-range values without consuming an attempt
- Guess history is printed each turn so you don't repeat codes
