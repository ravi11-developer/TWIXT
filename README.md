# TWIXT - GUI Version

A graphical user interface implementation of the classic TWIXT board game, a two-player strategy game of connection and blockade.

## About TWIXT

TWIXT is a two-player abstract strategy board game where players aim to form an unbroken chain of their pieces connecting opposite sides of the board. The game combines elements of strategy, tactical thinking, and forward planning.

## Game Overview

- **Players**: 2 players (Red and Blue)
- **Board Size**: 8x8 grid
- **Objective**: Create an unbroken chain of your pieces connecting opposite sides of the board
- **Win Condition**: First player to connect their two opposite edges with an unbroken chain wins

## How to Play

### Game Basics
1. **Setup**: Players alternate placing their pieces on an 8x8 board
2. **Movement**: On your turn, place one of your pieces on an empty square
3. **Chain Formation**: Your pieces must form a connected path (horizontally, vertically, or diagonally adjacent)
4. **Blocking**: You can strategically place pieces to block your opponent's chains
5. **Victory**: The first player to form an unbroken chain from their starting edge to the opposite edge wins

### Piece Placement Rules
- You can only place pieces on empty squares
- Pieces cannot be moved once placed (they are permanent)
- Each piece must be placed strategically to advance your chain or block your opponent

### Winning Strategy Tips
- Plan multiple paths to increase your chances
- Block critical squares that could help your opponent
- Consider both offensive (building your chain) and defensive (blocking opponent) strategies
- Early piece placement is crucial for controlling board territory

## Building and Running

### Prerequisites
- C++ compiler (g++ or equivalent)
- Make utility
- SDL2 or compatible graphics library (for GUI support)

### Build Instructions

Build the project:
```bash
make
```

Run the game:
```bash
make run
```

Clean the build artifacts:
```bash
make clean
```

## Project Structure

```
twixt/
├── Header/
│   ├── Board.h          # Board game logic and state
│   └── TwixtGame.h      # Main game controller
├── src/
│   ├── Board.cpp        # Board implementation
│   ├── TwixtGame.cpp    # Game logic implementation
│   └── main.cpp         # Entry point and GUI
├── Makefile             # Build configuration
└── README.md            # This file
```

## Features

- **GUI Interface**: User-friendly graphical interface for playing TWIXT
- **Two-Player Mode**: Play against another player on the same system
- **Visual Feedback**: Clear visualization of board state and piece placements
- **Game Logic**: Full implementation of TWIXT rules and win conditions

## Controls

- **Mouse**: Click on an empty square to place your piece
- **Game Flow**: Players alternate turns automatically
- **Game Status**: Current player and game status displayed on screen

## Game Rules Summary

1. Players take turns placing one piece per turn
2. Pieces cannot be removed once placed
3. Chains are formed by adjacent pieces (horizontal, vertical, or diagonal)
4. A player wins by connecting their two opposite edges with an unbroken chain of their pieces
5. Game ends when one player achieves victory

## Development

This project is written in C++ with a focus on clear game logic implementation and user-friendly GUI design.

### Key Components
- **Board Manager**: Handles board state, piece placement, and validation
- **Game Controller**: Manages game flow, turn alternation, and win conditions
- **GUI**: Provides visual representation and user interaction


## Author
**Ravi Sahu**

## Contact Information

**ravisahu4615@gmail.com**

---

**Enjoy the game and may the best strategist win!**
