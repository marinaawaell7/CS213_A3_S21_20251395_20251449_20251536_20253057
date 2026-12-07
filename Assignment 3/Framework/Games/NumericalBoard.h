#pragma once

#include "BoardGame_Framework.h"
#include <vector>

class NumericalBoard : public bgf::Board<int> {
private:
bool used[10];
int lastMoveNumber;

bool has_sum_15() const {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 &&
            board[i][1] != 0 &&
            board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] != 0 &&
            board[1][j] != 0 &&
            board[2][j] != 0 &&
            board[0][j] + board[1][j] + board[2][j] == 15) {
            return true;
        }
    }

    // Check first diagonal
    if (board[0][0] != 0 &&
        board[1][1] != 0 &&
        board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }

    // Check second diagonal
    if (board[0][2] != 0 &&
        board[1][1] != 0 &&
        board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }

    return false;
}
public:
NumericalBoard()
: bgf::Board<int>(3, 3, 0), lastMoveNumber(0) {

    for (int i = 0; i < 10; i++) {
        used[i] = false;
    }
}

bool update_board(const bgf::Move<int>& move) override {
    int row = move.get_x();
    int col = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != 0)
        return false;

    if (number < 1 || number > 9)
        return false;

    if (used[number])
        return false;

    // Player 1 & 2 has  odd & even numbers.
    if (number % 2 != 1 && number % 2 != 0)
        return false;

    board[row][col] = number;
    used[number] = true;
    lastMoveNumber = number;
    n_moves++;

    return true;
}

bool is_win(const bgf::Player<int>& player) const override {
    if (!has_sum_15())
        return false;

   //symbols of players represent odd & even numbers
    return lastMoveNumber != 0 &&
           lastMoveNumber % 2 == player.get_symbol() % 2;
}

bool is_draw(const bgf::Player<int>& player) const override {
    if (n_moves < 9)
        return false;

    return !has_sum_15();
}

std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override {
    std::vector<bgf::Move<int>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] != 0)
                continue;

            for (int number = 1; number <= 9; number++) {

                if (used[number])
                    continue;

                if (number % 2 != symbol % 2)
                    continue;

                moves.emplace_back(i, j, number);
            }
        }
    }

    return moves;
}

std::vector<std::vector<int>> get_display_matrix() const override {
    std::vector<std::vector<int>> display = board;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (display[i][j] == 0)
                display[i][j] = -1;
        }
    }

    return display;
}
};