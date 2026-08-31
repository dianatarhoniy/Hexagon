<p align="center">
  <img src="banner.png" alt="Hexagon" width="100%">
</p>

# Hexagon

A small strategy game played on a hexagonal board, made with C++ and the SFML graphics library. Two teams of pawns fight over the board: you can move your pawns, spread to new hexes, and capture the other team's pawns. There is a mode for two players and a mode against a simple computer opponent.

I made this project to practice C++ and to learn how to draw and handle input with SFML, using a hexagonal grid instead of a normal square one.

## How the game works

- The board is made of purple hexagons. Each team starts with three pawns.
- Click one of your pawns to select it. The hexes you can move to light up.
- A **green** hex is right next to your pawn: your pawn copies itself there, so you get an extra pawn.
- A **yellow** hex is two steps away: your pawn jumps there and the original hex becomes empty.
- After you move, any of the other team's pawns next to your new hex are captured and turn into your color.
- You win when the other team has no pawns left.

## Game modes

- **Player vs Player** — two people take turns on the same computer.
- **Player vs Computer** — you play against a basic AI that picks its moves randomly.

## Project structure

```
hexagon/
├── main.cpp            the menu and the main game loop
├── menu.cpp / .h       runs the two game modes
├── coordinates.cpp/.h  hexagon shapes and the axial coordinate math
├── pawns.cpp / .h      pawns, teams, move logic and the computer player
├── gameState.h         the game states (menu, the two modes, exit)
├── CMakeLists.txt      build file
├── MASTOD__.ttf        font for the title
└── Courier Prime.ttf   font for the buttons
```

The hexagon coordinate math (axial coordinates and neighbours) is based on the guide at redblobgames.com.

## What you need

- A C++ compiler that supports C++20
- CMake 3.27 or newer
- SFML 2.6.1 and fmt — you do **not** need to install these yourself. CMake downloads them automatically the first time you build, so the first build takes a few minutes.

## How to build and run

**In CLion:** open the folder as a project and press the Run button. CMake handles everything.

**From the command line:**

```bash
cmake -B cmake-build-debug -S .
cmake --build cmake-build-debug
./cmake-build-debug/hexagon
```

### Important: the fonts

The program loads the two font files from the folder **above** where the program runs (the code uses `../`). When you build with CLion or with the commands above, the program runs from `cmake-build-debug/`, so the fonts need to sit in the project root, next to `CMakeLists.txt`. If the fonts are missing, the title and buttons just won't show up.

The button font is loaded as `Courier Prime.ttf` (with a space), so the file has to be named exactly that.

## Controls

Everything is done with the mouse. On the menu, click a mode to start or click EXIT to quit. During a game, click a pawn to select it, click a highlighted hex to move, and click the EXIT button in the corner to go back to the menu.
