#include "four-in-a-row.h"
#include <iostream>
#include <limits>

using namespace std;

// ================= FourBoard =================

FourBoard::FourBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

// Get the lowest empty row in a column
int FourBoard::get_next_row(int column) const {

    if (column < 0 || column >= 7)
        return -1;

    for (int row = 5; row >= 0; row--) {
        if (board[row][column] == BLANK)
            return row;
    }

    return -1;
}

// Update board
bool FourBoard::update_board(const bgf::Move<char>& move) {

    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != BLANK)
        return false;

    // The move must be in the lowest available cell
    if (row != get_next_row(col))
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    n_moves++;

    return true;
}

// Check four connected marks
bool FourBoard::is_win(const bgf::Player<char>& player) const {

    char symbol = player.get_symbol();

    // Horizontal
    for (int row = 0; row < 6; row++) {
        for (int col = 0; col <= 3; col++) {

            if (board[row][col] == symbol &&
                board[row][col + 1] == symbol &&
                board[row][col + 2] == symbol &&
                board[row][col + 3] == symbol) {
                return true;
            }
        }
    }

    // Vertical
    for (int row = 0; row <= 2; row++) {
        for (int col = 0; col < 7; col++) {

            if (board[row][col] == symbol &&
                board[row + 1][col] == symbol &&
                board[row + 2][col] == symbol &&
                board[row + 3][col] == symbol) {
                return true;
            }
        }
    }

    // Diagonal: top-left to bottom-right
    for (int row = 0; row <= 2; row++) {
        for (int col = 0; col <= 3; col++) {

            if (board[row][col] == symbol &&
                board[row + 1][col + 1] == symbol &&
                board[row + 2][col + 2] == symbol &&
                board[row + 3][col + 3] == symbol) {
                return true;
            }
        }
    }

    // Diagonal: bottom-left to top-right
    for (int row = 3; row < 6; row++) {
        for (int col = 0; col <= 3; col++) {

            if (board[row][col] == symbol &&
                board[row - 1][col + 1] == symbol &&
                board[row - 2][col + 2] == symbol &&
                board[row - 3][col + 3] == symbol) {
                return true;
            }
        }
    }

    return false;
}

// Check draw
bool FourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42;
}

// Return all valid moves for RandomPlayer
vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    for (int col = 0; col < 7; col++) {

        int row = get_next_row(col);

        if (row != -1) {
            moves.push_back(bgf::Move<char>(row, col, symbol));
        }
    }

    return moves;
}

// ================= FourConsoleUI =================

FourConsoleUI::FourConsoleUI() {
    this->display_message(
        "Welcome to Four-in-a-Row!"
    );
}

// Setup players
array<shared_ptr<bgf::Player<char>>, 2>
FourConsoleUI::setup_players() {

    array<shared_ptr<bgf::Player<char>>, 2> players;

    string name;
    int choice;

    for (int i = 0; i < 2; i++) {

        cout << "\nEnter Player " << i + 1 << " name: ";
        getline(cin >> ws, name);

        cout << "Choose player type:\n";
        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cout << "Your choice: ";

        while (!(cin >> choice) || (choice != 1 && choice != 2)) {
            cout << "Invalid choice. Enter 1 or 2: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        char symbol = (i == 0) ? 'X' : 'O';

        if (choice == 1) {
            players[i] = make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
        else {
            players[i] = make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }
    }

    return players;
}

// Get human move: ask for column only
optional<bgf::Move<char>>
FourConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int column;
    const FourBoard* fourBoard =
        dynamic_cast<const FourBoard*>(player.get_board_ptr());

    if (!fourBoard)
        return nullopt;

    while (true) {

        cout << player.get_name()
             << " (" << player.get_symbol()
             << "), choose a column (1-7): ";

        if (!(cin >> column)) {
            cout << "Invalid input. Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        column--;

        if (column < 0 || column >= 7) {
            cout << "Column must be between 1 and 7.\n";
            continue;
        }

        int row = fourBoard->get_next_row(column);

        if (row == -1) {
            cout << "This column is full. Choose another one.\n";
            continue;
        }

        return bgf::Move<char>(
            row, column, player.get_symbol()
        );
    }
}