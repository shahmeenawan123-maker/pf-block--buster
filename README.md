# Block Buster

A classic brick-breaker game written in C++ with SFML 3. Bounce the ball off your paddle, break all the bricks, and don't let the ball fall.

## Features

- Main menu with New Game, Continue, and Exit
- Bricks with different durability, shown by color
- Score and lives HUD
- Angle control: where the ball hits the paddle changes its direction
- Save and resume your game
- Levels loaded from a text file
- Win and Game Over screens

## Requirements

- C++ compiler with C++17 support
- [SFML 3.x](https://www.sfml-dev.org/) (Graphics, Window, System)
- Windows (the font is loaded from `C:/Windows/Fonts/arial.ttf`)

## Building

Link against SFML Graphics, Window, and System.

**Visual Studio:** add the SFML include and lib folders to the project, link `sfml-graphics`, `sfml-window`, `sfml-system`, and copy the SFML DLLs next to the executable.

**g++ example:**

```bash
g++ main.cpp -o BlockBuster -lsfml-graphics -lsfml-window -lsfml-system
```

Run the game from the folder that contains `level.txt`, since files are read from the working directory.

## Controls

| Key | Action |
|---|---|
| Left / A | Move paddle left |
| Right / D | Move paddle right |
| Space | Launch the ball |
| Esc | Save the game and return to the menu |
| Up / Down | Move through the menu |
| Enter | Select a menu option / leave the Game Over screen |

## How to Play

1. Choose **New Game** from the menu.
2. The ball sits on the paddle. Move the paddle, then press **Space** to launch.
3. Break every brick to win.
4. You start with 3 lives. Losing the ball costs one life. At 0 lives the game is over.

### Bricks

Each hit lowers a brick's value by 1. The color shows how many hits remain.

| Value in level file | Color | Behavior |
|---|---|---|
| 0 | none | Empty space |
| 1 | Green | Destroyed in 1 hit |
| 2 | Yellow | 2 hits: turns green, then destroyed |
| 3 | Red | 3 hits: turns yellow, then green, then destroyed |

### Scoring

- Hitting a brick without destroying it: **10 points**
- Destroying a brick: **50 points**

### Paddle Bounce

The paddle is split into 4 zones. The ball's horizontal speed depends on the zone it hits: far left (-6), inner left (-3), inner right (+3), far right (+6).

## Level File Format (`level.txt`)

The first line holds the number of rows and columns, followed by the brick values.

```
3 10
3 3 3 3 3 3 3 3 3 3
2 2 2 2 2 2 2 2 2 2
1 1 1 1 1 1 1 1 1 1
```

Rules:
- Maximum 8 rows and 10 columns
- Values must be between 0 and 3
- If the file is missing or invalid, New Game will not start

## Save System

Pressing **Esc** during play writes `savegame.txt` (score, lives, and the state of every brick) and returns to the menu. **Continue** loads it. The file is cleared when you win or lose. If no valid save exists, the menu shows "No saved game".

Note: the paddle and ball are reset when a game is continued.

## Project Structure

Everything is in a single source file, organized by role:

| Section | Contents |
|---|---|
| Paddle and ball | Paddle movement, ball launch, wall and paddle bounces |
| Bricks and scoring | Brick collision, scoring, win check, lost-ball check |
| Menus and saving | HUD, menu, game over screen, save/load, input handling |
| Main loop | `handleInput` → `updateGame` → `drawGame` at 60 FPS |

## Possible Improvements

- Sound effects
- Multiple levels
- High score table
- Power-ups
- Cross-platform font loading