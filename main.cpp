
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
#include <windows.h>
#include <conio.h>
#include <limits>

using namespace std;

const int BOARD_SIZE = 9;
const int MINES = 10;

char board[BOARD_SIZE][BOARD_SIZE];
bool revealed[BOARD_SIZE][BOARD_SIZE];

int score = 0;
int highScore = 0;

// Load previous high score
void loadHighScore() {
    ifstream file("highscore.txt");

    if (file.is_open()) {
        file >> highScore;
        file.close();
    }
}

// Save high score
void saveHighScore() {
    if (score > highScore) {
        highScore = score;

        ofstream file("highscore.txt");

        if (file.is_open()) {
            file << highScore;
            file.close();
        }
    }
}

// Initialize the game board
void initializeGame() {

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = '0';
            revealed[i][j] = false;
        }
    }

    // Place mines randomly
    int placedMines = 0;

    while (placedMines < MINES) {

        int row = rand() % BOARD_SIZE;
        int col = rand() % BOARD_SIZE;

        if (board[row][col] != '*') {
            board[row][col] = '*';
            placedMines++;
        }
    }

    // Calculate nearby mines
    for (int i = 0; i < BOARD_SIZE; i++) {

        for (int j = 0; j < BOARD_SIZE; j++) {

            if (board[i][j] == '*') {
                continue;
            }

            int minesNearby = 0;

            for (int r = -1; r <= 1; r++) {

                for (int c = -1; c <= 1; c++) {

                    int nr = i + r;
                    int nc = j + c;

                    if (nr >= 0 && nr < BOARD_SIZE &&
                        nc >= 0 && nc < BOARD_SIZE &&
                        board[nr][nc] == '*') {

                        minesNearby++;
                    }
                }
            }

            board[i][j] = '0' + minesNearby;
        }
    }
}

// Display the board
void displayBoard(bool showMines = false) {

    cout << "\n     MINESWEEPER GAME\n";
    cout << "-------------------------\n";

    cout << "   ";

    for (int j = 0; j < BOARD_SIZE; j++) {
        cout << j + 1 << " ";
    }

    cout << endl;

    for (int i = 0; i < BOARD_SIZE; i++) {

        cout << i + 1 << "  ";

        for (int j = 0; j < BOARD_SIZE; j++) {

            if (revealed[i][j] ||
                (showMines && board[i][j] == '*')) {

                cout << board[i][j] << " ";

            } else {
                cout << "# ";
            }
        }

        cout << endl;
    }

    cout << "\nCurrent Score: " << score << endl;
}

// Read a number with a 60-second deadline
bool getTimedNumber(const string& prompt, int& number,
                    ULONGLONG deadline) {

    string input = "";

    cout << prompt;
    cout.flush();

    while (GetTickCount64() < deadline) {

        if (_kbhit()) {

            char ch = _getch();

            // Enter key
            if (ch == '\r') {

                cout << endl;

                if (input.empty()) {
                    cout << "Please enter a number.\n";
                    cout << prompt;
                    input = "";
                    continue;
                }

                try {
                    number = stoi(input);
                    return true;
                }
                catch (...) {
                    cout << "Invalid number. Try again.\n";
                    cout << prompt;
                    input = "";
                }
            }

            // Backspace key
            else if (ch == '\b') {

                if (!input.empty()) {
                    input.pop_back();
                    cout << "\b \b";
                }
            }

            // Accept digits only
            else if (ch >= '0' && ch <= '9') {

                input += ch;
                cout << ch;
                cout.flush();
            }
        }

        Sleep(10);
    }

    cout << "\nTIME'S UP!\n";

    return false;
}

// Get row and column within the same 60-second deadline
bool getTimedCoordinates(int& row, int& col) {

    ULONGLONG deadline = GetTickCount64() + 60000;

    while (GetTickCount64() < deadline) {

        int enteredRow, enteredCol;

        if (!getTimedNumber(
            "\nEnter row (1-9): ",
            enteredRow, deadline)) {

            return false;
        }

        if (!getTimedNumber(
            "Enter column (1-9): ",
            enteredCol, deadline)) {

            return false;
        }

        if (enteredRow < 1 || enteredRow > BOARD_SIZE ||
            enteredCol < 1 || enteredCol > BOARD_SIZE) {

            cout << "Invalid position! Enter values from 1 to 9.\n";
            continue;
        }

        row = enteredRow - 1;
        col = enteredCol - 1;

        if (revealed[row][col]) {

            cout << "You already selected this cell. Try another one.\n";
            continue;
        }

        return true;
    }

    cout << "\nTIME'S UP!\n";
    return false;
}

// Normal input for regular turns
void getNormalCoordinates(int& row, int& col) {

    while (true) {

        cout << "\nEnter row (1-9): ";

        if (!(cin >> row)) {
            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cout << "Enter column (1-9): ";

        if (!(cin >> col)) {
            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (row < 1 || row > BOARD_SIZE ||
            col < 1 || col > BOARD_SIZE) {

            cout << "Invalid position! Enter values from 1 to 9.\n";
            continue;
        }

        row--;
        col--;

        if (revealed[row][col]) {
            cout << "You already selected this cell. Try another one.\n";
            continue;
        }

        return;
    }
}

// Main function
int main() {

    srand(static_cast<unsigned int>(time(0)));

    loadHighScore();

    initializeGame();

    score = 0;

    int safeCells = 0;

    bool secondChanceUsed = false;
    bool gameOver = false;

    cout << "\nWELCOME TO MINESWEEPER!\n";
    cout << "Find all safe cells and avoid mines.\n";

    cout << "\nYou have one second chance if you hit your first mine!\n";

    cout << "\nPrevious High Score: " << highScore << endl;

    while (safeCells < BOARD_SIZE * BOARD_SIZE - MINES &&
           !gameOver) {

        displayBoard();

        int row, col;

        // Get normal input
        getNormalCoordinates(row, col);

        // Check whether selected cell contains a mine
        if (board[row][col] == '*') {

            // First mine: offer one second chance
            if (!secondChanceUsed) {

                secondChanceUsed = true;

                cout << "\nBOOM! You hit your first mine!\n";

                cout << "\nYOU HAVE ONE SECOND CHANCE!\n";

                cout << "\nSECOND CHANCE! YOU HAVE 60 SECONDS!\n";

                cout << "Select another cell before time runs out.\n";

                // Give the player 60 seconds
                if (!getTimedCoordinates(row, col)) {

                    cout << "\nGAME OVER! You ran out of time.\n";
                    gameOver = true;
                    break;
                }

                // Check the second selection
                if (board[row][col] == '*') {

                    cout << "\nBOOM! You hit another mine!\n";
                    cout << "GAME OVER!\n";

                    gameOver = true;
                    break;
                }

                // Second selection is safe
                revealed[row][col] = true;
                safeCells++;
                score += 10;

                cout << "\nAmazing! You survived your second chance!\n";
                cout << "Safe cell! Nearby mines: "
                     << board[row][col] << endl;

                cout << "You earned 10 points!\n";
            }

            // A mine after the second chance has been used
            else {

                cout << "\nBOOM! You hit a mine!\n";
                cout << "GAME OVER!\n";

                gameOver = true;
                break;
            }
        }

        // Safe cell
        else {

            revealed[row][col] = true;

            safeCells++;

            score += 10;

            cout << "\nSafe cell! Nearby mines: "
                 << board[row][col] << endl;

            cout << "You earned 10 points!\n";
        }
    }

    // Game completed successfully
    if (safeCells == BOARD_SIZE * BOARD_SIZE - MINES) {

        cout << "\nCONGRATULATIONS! YOU WON THE GAME!\n";
    }

    // Reveal all mines at the end
    cout << "\nFINAL BOARD:\n";

    displayBoard(true);

    // Save high score
    saveHighScore();

    cout << "\nYour Score: " << score << endl;
    cout << "High Score: " << highScore << endl;

    cout << "\nThanks for playing Minesweeper!\n";

    return 0;
}
