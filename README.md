# Terminal UNO Card Game in C

A complete console-based implementation of the classic **UNO** card game built from scratch in C. Designed around clean modular functions and array/pointer-based deck state management, the game faithfully replicates standard tabletop rules including action cards, wild color selection, and draw-card stacking.

## Features
- **Full 108-Card Deck & Shuffling:** Initializes standard colored number cards (0–9 across Red, Yellow, Green, and Blue), Action cards, and Wild cards using randomized Fisher-Yates / `rand()` shuffling.
- **Draw-Card Stacking (`+2` & `+4`):** Supports chaining Draw Two and Wild Draw Four cards to pass accumulated penalties to the next player.
- **Action & Wild Mechanics:** Implements **Skip**, **Reverse** (turn-order inversion), **Wild**, and **Wild Draw Four** with interactive color prompts.
- **Turn & Deck Management:** Validates playable moves by color, value, or symbol, handles automatic draw-pile replenishment from the discard pile when the deck runs empty, and enforces UNO win-state detection.

## Project Structure
```text
├── uno.c                   # Core game loop, deck shuffling, rule engine, and CLI rendering
├── UNO_Project_Report.pdf  # Detailed system design, flowcharts, and implementation documentation
└── README.md               # Project overview and build instructions
```

## Prerequisites
- **GCC** (or any standard C99/C11 compiler such as Clang or MinGW on Windows)

## Build & Run

### Linux / macOS / WSL
```bash
gcc uno.c -o uno
./uno
```

### Windows (Command Prompt / MinGW)
```cmd
gcc uno.c -o uno.exe
uno.exe
```

## Gameplay Overview
1. Launch the executable in your terminal and select the number of players (or player vs. CPU mode, depending on your build).
2. On your turn, enter the index of a valid card from your hand that matches the top discard card's **color**, **number**, or **action symbol**—or play a **Wild** card.
3. If you have no playable cards, draw from the deck.
4. When facing a `+2` or `+4`, stack a matching draw card if available or accept the cumulative card penalty.
5. The first player to empty their hand wins the round.

## Documentation
Refer to [`UNO_Project_Report.pdf`](./UNO_Project_Report.pdf) in this repository for architecture diagrams, data structure breakdowns, and test cases.