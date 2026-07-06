#include <iostream>
using namespace std;

char board[3][3];
char currentPlayer;

// Function to initialize the board
void initializeBoard() {
    char ch = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ch++;
        }
    }
    currentPlayer = 'X';
}

// Function to display the board
void displayBoard() {
    cout << "\n";
    cout << "-------------\n";
    for (int i = 0; i < 3; i++) {
        cout << "| ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " | ";
        }
        cout << "\n-------------\n";
    }
}

// Function to check winner
bool checkWinner() {

    // Rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return true;
    }

    // Columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return true;
    }

    // Diagonals
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return true;

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return true;

    return false;
}

// Function to check draw
bool checkDraw() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }
    return true;
}

// Function for player move
void playerMove() {
    int choice;
    cout << "\nPlayer " << currentPlayer << ", Enter position (1-9): ";
    cin >> choice;

    if (choice < 1 || choice > 9) {
        cout << "Invalid Position!\n";
        playerMove();
        return;
    }

    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if (board[row][col] == 'X' || board[row][col] == 'O') {
        cout << "Position already occupied!\n";
        playerMove();
        return;
    }

    board[row][col] = currentPlayer;

    if (currentPlayer == 'X')
        currentPlayer = 'O';
    else
        currentPlayer = 'X';
}

// Main Function
int main() {

    char replay;

    do {
        initializeBoard();

        while (true) {

            displayBoard();

            playerMove();

            if (checkWinner()) {
                displayBoard();

                if (currentPlayer == 'X')
                    cout << "\nPlayer O Wins!\n";
                else
                    cout << "\nPlayer X Wins!\n";

                break;
            }

            if (checkDraw()) {
                displayBoard();
                cout << "\nIt's a Draw!\n";
                break;
            }
        }

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> replay;

    } while (replay == 'Y' || replay == 'y');

    cout << "\nThank you for playing!\n";

    return 0;
}