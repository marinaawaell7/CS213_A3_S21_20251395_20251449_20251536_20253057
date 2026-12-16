
#include "four-in-a-row.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <cstdlib>

using namespace std;

// ================= Helper Functions =================

namespace {

int get_lowest_row(const vector<vector<char>>& board, int col) {
    for (int row = 5; row >= 0; row--) {
        if (board[row][col] == ' ')
            return row;
    }
    return -1;
}

bool check_win(const vector<vector<char>>& board, char symbol) {

    // Horizontal
    for (int row = 0; row < 6; row++) {
        for (int col = 0; col <= 3; col++) {
            if (board[row][col] == symbol &&
                board[row][col + 1] == symbol &&
                board[row][col + 2] == symbol &&
                board[row][col + 3] == symbol)
                return true;
        }
    }

    // Vertical
    for (int row = 0; row <= 2; row++) {
        for (int col = 0; col < 7; col++) {
            if (board[row][col] == symbol &&
                board[row + 1][col] == symbol &&
                board[row + 2][col] == symbol &&
                board[row + 3][col] == symbol)
                return true;
        }
    }

    // Diagonal: top-left to bottom-right
    for (int row = 0; row <= 2; row++) {
        for (int col = 0; col <= 3; col++) {
            if (board[row][col] == symbol &&
                board[row + 1][col + 1] == symbol &&
                board[row + 2][col + 2] == symbol &&
                board[row + 3][col + 3] == symbol)
                return true;
        }
    }

    // Diagonal: bottom-left to top-right
    for (int row = 3; row < 6; row++) {
        for (int col = 0; col <= 3; col++) {
            if (board[row][col] == symbol &&
                board[row - 1][col + 1] == symbol &&
                board[row - 2][col + 2] == symbol &&
                board[row - 3][col + 3] == symbol)
                return true;
        }
    }

    return false;
}

int evaluate_window(
    const vector<vector<char>>& board,
    char symbol,
    int row,
    int col,
    int dr,
    int dc
) {
    char opponent = (symbol == 'X') ? 'O' : 'X';

    int own = 0;
    int enemy = 0;
    int empty = 0;

    for (int i = 0; i < 4; i++) {
        char cell = board[row + i * dr][col + i * dc];

        if (cell == symbol)
            own++;
        else if (cell == opponent)
            enemy++;
        else
            empty++;
    }

    if (own == 4) return 100000;
    if (own == 3 && empty == 1) return 100;
    if (own == 2 && empty == 2) return 10;

    if (enemy == 3 && empty == 1) return -120;
    if (enemy == 2 && empty == 2) return -10;

    return 0;
}

int evaluate_board(
    const vector<vector<char>>& board,
    char symbol
) {
    int score = 0;

    // Prefer the center column
    for (int row = 0; row < 6; row++) {
        if (board[row][3] == symbol)
            score += 6;
    }

    // Horizontal windows
    for (int row = 0; row < 6; row++) {
        for (int col = 0; col <= 3; col++) {
            score += evaluate_window(
                board, symbol, row, col, 0, 1
            );
        }
    }

    // Vertical windows
    for (int row = 0; row <= 2; row++) {
        for (int col = 0; col < 7; col++) {
            score += evaluate_window(
                board, symbol, row, col, 1, 0
            );
        }
    }

    // Diagonal windows
    for (int row = 0; row <= 2; row++) {
        for (int col = 0; col <= 3; col++) {
            score += evaluate_window(
                board, symbol, row, col, 1, 1
            );
        }
    }

    // Other diagonal direction
    for (int row = 3; row < 6; row++) {
        for (int col = 0; col <= 3; col++) {
            score += evaluate_window(
                board, symbol, row, col, -1, 1
            );
        }
    }

    return score;
}

}

// ================= FourBoard =================

FourBoard::FourBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

int FourBoard::get_next_row(int column) const {

    if (column < 0 || column >= 7)
        return -1;

    for (int row = 5; row >= 0; row--) {
        if (board[row][column] == BLANK)
            return row;
    }

    return -1;
}

bool FourBoard::update_board(const bgf::Move<char>& move) {

    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != BLANK)
        return false;

    if (row != get_next_row(col))
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    n_moves++;

    return true;
}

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

bool FourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42;
}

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

// ================= FourSmartAI =================

FourSmartAI::FourSmartAI(const string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

optional<bgf::Move<char>> FourSmartAI::choose_move() {

    const FourBoard* fourBoard =
        dynamic_cast<const FourBoard*>(this->get_board_ptr());

    if (!fourBoard)
        return nullopt;

    char symbol = this->get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    vector<bgf::Move<char>> moves =
        fourBoard->get_valid_moves(symbol);

    if (moves.empty())
        return nullopt;

    const auto& originalBoard = fourBoard->get_board_matrix();

    int bestScore = numeric_limits<int>::min();
    optional<bgf::Move<char>> bestMove;

    for (const auto& move : moves) {

        vector<vector<char>> simulatedBoard = originalBoard;

        int row = move.get_x();
        int col = move.get_y();

        simulatedBoard[row][col] = symbol;

        // Win immediately if possible
        if (check_win(simulatedBoard, symbol))
            return move;

        int score = evaluate_board(simulatedBoard, symbol);

        // Check whether the opponent can win on the next turn
        int opponentThreats = 0;

        for (int opponentCol = 0; opponentCol < 7; opponentCol++) {

            int opponentRow =
                get_lowest_row(simulatedBoard, opponentCol);

            if (opponentRow == -1)
                continue;

            vector<vector<char>> opponentBoard = simulatedBoard;

            opponentBoard[opponentRow][opponentCol] = opponent;

            if (check_win(opponentBoard, opponent))
                opponentThreats++;
        }

        // Strongly avoid moves that allow an immediate opponent win
        score -= opponentThreats * 100000;

        // Prefer central columns
        score += (3 - abs(3 - col)) * 4;

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

// ================= FourConsoleUI =================

FourConsoleUI::FourConsoleUI() {
    this->display_message(
        "Welcome to Four-in-a-Row!"
    );
}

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
        cout << "3. Smart AI\n";
        cout << "Your choice: ";

        while (!(cin >> choice) ||
               (choice < 1 || choice > 3)) {

            cout << "Invalid choice. Enter 1, 2, or 3: ";

            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );
        }

        char symbol = (i == 0) ? 'X' : 'O';

        if (choice == 1) {

            players[i] = make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );

        }
        else if (choice == 2) {

            players[i] = make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );

        }
        else {

            players[i] = make_shared<FourSmartAI>(
                name, symbol
            );
        }
    }

    return players;
}

// ================= Get Human Move =================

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
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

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
