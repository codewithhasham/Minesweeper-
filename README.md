# Minesweeper Game in C++

## About the Project

This is a Minesweeper game developed in C++ as a programming project. The game has a 9x9 board with 10 hidden mines. The main goal is to find safe cells without selecting a mine.

When a player selects a cell, the game shows the number of mines around that position. If a mine is selected, the game ends. Players get points for selecting safe cells.

## Features

- 9x9 game board
- 10 randomly placed mines
- Displays nearby mine numbers
- 60-second time limit for each turn
- 10 points for every safe cell
- Checks invalid and repeated inputs
- Displays current score
- Saves and displays the highest score
- Updates the high score automatically when a new record is made

## Technologies Used

- C++
- Visual Studio Code
- GCC Compiler

## Concepts Used

- Functions
- Two-dimensional arrays
- Nested loops
- If-else statements
- Random number generation
- File handling
- Variables and conditional statements
- Time-based input handling

## How to Run the Game

Follow these steps to run the project:

1. Clone or download this repository.
2. Open the project folder in Visual Studio Code.
3. Open the terminal.
4. Compile the program using:

```bash
g++ main.cpp -o minesweeper
```

5. Run the game using:

```powershell
.\minesweeper.exe
```

## How to Play

1. The game displays a 9x9 board.
2. Enter a row number from 1 to 9.
3. Enter a column number from 1 to 9.
4. The selected cell will be revealed if it is safe.
5. The number displayed shows how many mines are nearby.
6. Each safe selection gives 10 points.
7. Avoid selecting a mine.
8. Complete your moves within the 60-second time limit.

## High Score System

The game uses a file named `highscore.txt` to store the highest score.

When the game starts, it loads the previous high score. If a player achieves a higher score, the file is updated automatically. This allows the highest score to remain saved even after closing the game.

## Project Files

| File | Description |
|---|---|
| `main.cpp` | Contains the complete game code |
| `highscore.txt` | Stores the highest score |
| `README.md` | Contains project information |

## Conclusion

Making this game helped me practice C++ programming and understand how different concepts work together. I learned how to use two-dimensional arrays, functions, loops, random numbers and file handling in a practical project.

It was a good experience because I got to apply the concepts I learned in programming to make a working game.