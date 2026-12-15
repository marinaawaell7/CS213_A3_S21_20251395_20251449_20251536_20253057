
#include "Diamond Tic-Tac-Toe.h"

#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, EMPTY) {

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (!is_playable(i, j)) {
                board[i][j] = BLOCKED;
            }
        }
    }
}

bool DiamondBoard::is_playable(int row, int col) const {

    if (!in_bounds(row, col))
        return false;

    if (row == 0 || row == 4)
        return col == 2;

    if (row == 1 || row == 3)
        return col >= 1 && col <= 3;

    return true;
}

bool DiamondBoard::update_board(
    const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!is_playable(x, y))
        return false;

    if (board[x][y] != EMPTY)
        return false;

    char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool DiamondBoard::undo_move(
    const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!is_playable(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = EMPTY;
    n_moves--;

    return true;
}

bool DiamondBoard::has_three_and_four(char symbol) const {

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    struct Line {
        int direction;
        vector<pair<int, int>> cells;
    };

    vector<Line> threeLines;
    vector<Line> fourLines;

    // Find all complete lines of length 3 and 4.

    for (int d = 0; d < 4; d++) {

        int dx = directions[d][0];
        int dy = directions[d][1];

        for (int row = 0; row < 5; row++) {
            for (int col = 0; col < 5; col++) {

                // Check a line of 3.
                bool validThree = true;
                Line lineThree;
                lineThree.direction = d;

                for (int k = 0; k < 3; k++) {

                    int r = row + k * dx;
                    int c = col + k * dy;

                    if (!is_playable(r, c) ||
                        board[r][c] != symbol) {

                        validThree = false;
                        break;
                    }

                    lineThree.cells.push_back({r, c});
                }

                if (validThree)
                    threeLines.push_back(lineThree);


                // Check a line of 4.
                bool validFour = true;
                Line lineFour;
                lineFour.direction = d;

                for (int k = 0; k < 4; k++) {

                    int r = row + k * dx;
                    int c = col + k * dy;

                    if (!is_playable(r, c) ||
                        board[r][c] != symbol) {

                        validFour = false;
                        break;
                    }

                    lineFour.cells.push_back({r, c});
                }

                if (validFour)
                    fourLines.push_back(lineFour);
            }
        }
    }

    // The two lines must have different directions.

    for (const auto& three : threeLines) {
        for (const auto& four : fourLines) {

            if (three.direction == four.direction)
                continue;

            return true;
        }
    }

    return false;
}

bool DiamondBoard::is_win(
    const bgf::Player<char>& player) const {

    return has_three_and_four(player.get_symbol());
}

bool DiamondBoard::is_draw(
    const bgf::Player<char>& player) const {

    if (n_moves < 13)
        return false;

    return !has_three_and_four('X') &&
           !has_three_and_four('O');
}

unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {

    return make_unique<DiamondBoard>(*this);
}

vector<bgf::Move<char>>
DiamondBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (is_playable(i, j) &&
                board[i][j] == EMPTY) {

                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}


// ==================== Diamond UI ====================

DiamondUI::DiamondUI()
    : bgf::ConsoleUI<char>(5) {}
    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    DiamondUI::setup_players() {

    std::string name1, name2;

    std::cout << "\n=== Diamond Tic-Tac-Toe ===\n";

    std::cout << "Enter Player 1 name (X): ";
    std::getline(std::cin >> std::ws, name1);

    std::cout << "Enter Player 2 name (O): ";
    std::getline(std::cin >> std::ws, name2);

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    players[0] = std::make_shared<bgf::Player<char>>(
        name1, 'X', bgf::PlayerType::HUMAN
    );

    players[1] = std::make_shared<bgf::Player<char>>(
        name2, 'O', bgf::PlayerType::HUMAN
    );

    return players;
}


optional<bgf::Move<char>>
DiamondUI::get_human_move(
    const bgf::Player<char>& player) {

    int row, col;

    cout << player.get_name()
         << " (" << player.get_symbol() << ")"
         << ", enter row and column (0-4): ";

    if (!(cin >> row >> col)) {

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        return nullopt;
    }

    return bgf::Move<char>(
        row, col, player.get_symbol()
    );
}
