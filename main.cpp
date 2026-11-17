
#include <iostream>
using namespace std;

int main() {

    const int SIZE = 9;

    char board[SIZE][SIZE];

    // Initialize board with hidden cells
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '#';
        }
    }

    // Display board
    cout << "       MINESWEEPER GAME" << endl;
    cout << "-----------------------------" << endl;

    cout << "   ";
    for (int j = 0; j < SIZE; j++) {
        cout << j + 1 << " ";
    }

    cout << endl;

    for (int i = 0; i < SIZE; i++) {

        cout << i + 1 << "  ";

        for (int j = 0; j < SIZE; j++) {
            cout << board[i][j] << " ";
        }

        cout << endl;
    }

    return 0;
}
