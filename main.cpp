
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
using namespace std;

const int SIZE = 9;
const int MINES = 10;

char board[SIZE][SIZE];
bool revealed[SIZE][SIZE];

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

        file << highScore;
        file.close();

        cout << "\nNEW HIGH SCORE!\n";
    }

    cout << "\nYour Score: " << score << endl;
    cout << "High Score: " << highScore << endl;
}

void initializeGame() {

    // Initialize board and hidden cells
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '0';
            revealed[i][j] = false;
        }
    }

    // Place 10 random mines
    int count = 0;

    while (count < MINES) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;

        if (board[row][col] != '*') {
            board[row][col] = '*';
            count++;
        }
    }

    // Calculate nearby mine numbers
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {

            if (board[i][j] == '*')
                continue;

            int mines = 0;

            for (int r = -1; r <= 1; r++) {
                for (int c = -1; c <= 1; c++) {

                    int nr = i + r;
                    int nc = j + c;

                    if (nr >= 0 && nr < SIZE &&
                        nc >= 0 && nc < SIZE &&
                        board[nr][nc] == '*') {
                        mines++;
                    }
                }
            }

            board[i][j] = '0' + mines;
        }
    }
}

void displayBoard(bool showMines = false) {

    cout << "\n     MINESWEEPER GAME\n";
    cout << "-------------------------\n";

    cout << "   ";

    for (int j = 0; j < SIZE; j++)
        cout << j + 1 << " ";

    cout << endl;

    for (int i = 0; i < SIZE; i++) {

        cout << i + 1 << "  ";

        for (int j = 0; j < SIZE; j++) {

            if (revealed[i][j] || (showMines && board[i][j] == '*'))
                cout << board[i][j] << " ";
            else
                cout << "# ";
        }

        cout << endl;
    }
}

int main() {

    srand(time(0));

    loadHighScore();

    initializeGame();

    int row, col;
    int safeCells = 0;

    cout << "Welcome to Minesweeper!\n";
    cout << "Find all safe cells and avoid mines.\n";

    cout << "\nPrevious High Score: " << highScore << endl;

    while (safeCells < SIZE * SIZE - MINES) {

        displayBoard();

        cout << "\nCurrent Score: " << score << endl;

        cout << "\nEnter row (1-9): ";
        cin >> row;

        if (cin.fail()) {
            cout << "Invalid input! Enter numbers only.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        cout << "Enter column (1-9): ";
        cin >> col;

        if (cin.fail()) {
            cout << "Invalid input! Enter numbers only.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        // Check position
        if (row < 1 || row > 9 || col < 1 || col > 9) {
            cout << "Invalid position! Try again.\n";
            continue;
        }

        row--;
        col--;

        // Check repeated selection
        if (revealed[row][col]) {
            cout << "Cell already opened! Choose another.\n";
            continue;
        }

        // Check mine
        if (board[row][col] == '*') {

            cout << "\nBOOM! You hit a mine!\n";
            cout << "GAME OVER!\n";

            displayBoard(true);

            saveHighScore();

            return 0;
        }

        // Reveal safe cell
        revealed[row][col] = true;
        safeCells++;

        // Add 10 points
        score += 10;

        cout << "\nSafe cell! Nearby mines: "
             << board[row][col] << endl;

        cout << "You earned 10 points!\n";
    }

    cout << "\nCONGRATULATIONS!\n";
    cout << "YOU WIN THE GAME!\n";

    displayBoard(true);

    saveHighScore();

    return 0;
}