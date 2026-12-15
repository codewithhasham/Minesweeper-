# Minesweeper Game in C++

## About the Project
This is a simple Minesweeper game made in C++. The game has a 9x9 board with 10 hidden mines. The player has to find all the safe cells without selecting a mine.

Whenever the player selects a cell, the game shows how many mines are present around that cell. If the player selects a mine, the game ends.

## Features
- 9x9 game board
- 10 randomly placed mines
- Shows the number of nearby mines
- Checks invalid and repeated inputs
- Gives 10 points for every safe cell
- Saves the highest score in a file
- Displays the current score and high score

## Concepts Used
- C++ functions
- 2D arrays
- Loops
- If-else statements
- Random number generation
- File handling
- Variables and conditional statements

## How to Run the Game

1. Download or clone this repository.
2. Open the project folder in VS Code.
3. Open the terminal.
4. Compile the program using:

```bash
g++ main.cpp -o minesweeper
```

5. Run the game:

```bash
.\minesweeper.exe
```

## High Score
The game stores the highest score in a file named `highscore.txt`. When a player gets a higher score, the file is updated automatically. The saved score can also be displayed when the game starts again.

## Project Files
- `main.cpp` – Contains the complete game code.
- `highscore.txt` – Stores the highest score.

## Developed With
- Language: C++
- Editor: Visual Studio Code

## Conclusion
This project helped me understand how arrays, functions, loops, random numbers and file handling work in C++. It is a simple game, but it helped me practice different programming concepts.