#include <iostream>
#include <limits>

using namespace std;

char board[3][3] = { {'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'} };
char currentPlayer = 'X';

// Displays the current state of the 3x3 board
void drawBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << "\n";
        if (i < 2) {
            cout << "---|---|---\n";
        }
    }
    cout << "\n";
}

// Checks rows, columns, and diagonals for a winner
bool checkWin() {
    for (int i = 0; i < 3; i++) {
        // Check horizontal and vertical lines
        if ((board[i][0] == currentPlayer && board[i][1] == currentPlayer && board[i][2] == currentPlayer) ||
            (board[0][i] == currentPlayer && board[1][i] == currentPlayer && board[2][i] == currentPlayer)) {
            return true;
        }
    }
    // Check diagonals
    if ((board[0][0] == currentPlayer && board[1][1] == currentPlayer && board[2][2] == currentPlayer) ||
        (board[0][2] == currentPlayer && board[1][1] == currentPlayer && board[2][0] == currentPlayer)) {
        return true;
    }
    return false;
}

// Handles player input and validates moves
void makeMove() {
    int choice;
    while (true) {
        cout << "Player " << currentPlayer << ", enter a slot number (1-9): ";
        
        // Prevent infinite loop if user enters a letter instead of a number
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        // Convert 1-9 input into 0-2 row and column coordinates
        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (choice >= 1 && choice <= 9 && board[row][col] != 'X' && board[row][col] != 'O') {
            board[row][col] = currentPlayer;
            break;
        } else {
            cout << "Slot already taken or out of range. Try again.\n";
        }
    }
}

int main() {
    int turns = 0;
    bool gameWon = false;

    cout << "=== TIC-TAC-TOE ===\n";

    while (turns < 9 && !gameWon) {
        drawBoard();
        makeMove();
        turns++;

        if (checkWin()) {
            drawBoard();
            cout << "Player " << currentPlayer << " wins!\n";
            gameWon = true;
        } else {
            // Switch between X and O
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }

    if (!gameWon) {
        drawBoard();
        cout << "It's a draw!\n";
    }

    return 0;
}

