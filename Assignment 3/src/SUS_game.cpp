
#include "SUS_game.h"

#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

// Count the number of SUS sequences in all rows,
// columns, and diagonals.
int SUSBoard::count_sus() const {

    int count = 0;

    // All possible rows, columns and diagonals
    const int lines[8][3][2] = {
        // Rows
        {{0,0}, {0,1}, {0,2}},
        {{1,0}, {1,1}, {1,2}},
        {{2,0}, {2,1}, {2,2}},

        // Columns
        {{0,0}, {1,0}, {2,0}},
        {{0,1}, {1,1}, {2,1}},
        {{0,2}, {1,2}, {2,2}},

        // Diagonals
        {{0,0}, {1,1}, {2,2}},
        {{0,2}, {1,1}, {2,0}}
    };

    for (const auto& line : lines) {

        char first  = board[line[0][0]][line[0][1]];
        char second = board[line[1][0]][line[1][1]];
        char third  = board[line[2][0]][line[2][1]];

        if (first == 'S' && second == 'U' && third == 'S') {
            count++;
        }
    }

    return count;
}

// Update the board and calculate the score
bool SUSBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = static_cast<char>(
        std::toupper(static_cast<unsigned char>(move.get_symbol()))
    );

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != BLANK)
        return false;

    if (symbol != 'S' && symbol != 'U')
        return false;

    // Count sequences before the move
    int oldCount = count_sus();

    // Place the player's letter
    board[x][y] = symbol;
    n_moves++;

    // Count sequences after the move
    int newCount = count_sus();

    // Award newly created sequences to the player
    int points = newCount - oldCount;

    if (symbol == 'S')
        scoreS += points;
    else
        scoreU += points;

    return true;
}

// Get score for a specific symbol
int SUSBoard::get_score(char symbol) const {

    if (symbol == 'S')
        return scoreS;

    if (symbol == 'U')
        return scoreU;

    return 0;
}

// Check whether the player has won
bool SUSBoard::is_win(const bgf::Player<char>& player) const {

    if (n_moves != 9)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) > get_score(opponent);
}

// Check whether the player has lost
bool SUSBoard::is_lose(const bgf::Player<char>& player) const {

    if (n_moves != 9)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) < get_score(opponent);
}

// The game is a draw when the board is full
// and both players have equal scores.
bool SUSBoard::is_draw(const bgf::Player<char>& player) const {

    if (n_moves != 9)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) == get_score(opponent);
}

// Return all empty cells for RandomPlayer
std::vector<bgf::Move<char>>
SUSBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {

            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

// Setup the two players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string name1, name2;
    char symbol1, symbol2;

    std::cout << "\nEnter Player 1 name: ";
    std::getline(std::cin >> std::ws, name1);

    std::cout << "Choose your letter (S/U): ";

    while (true) {
        std::cin >> symbol1;

        symbol1 = static_cast<char>(
            std::toupper(static_cast<unsigned char>(symbol1))
        );

        if (symbol1 == 'S' || symbol1 == 'U')
            break;

        std::cout << "Please choose S or U: ";
    }

    std::cout << "\nEnter Player 2 name: ";
    std::getline(std::cin >> std::ws, name2);

    symbol2 = (symbol1 == 'S') ? 'U' : 'S';

    std::cout << name2 << " will use " << symbol2 << ".\n";

    // Ask player types
    auto create_player = [](const std::string& name, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        int choice;

        std::cout << "\n" << name << " (" << symbol << ")\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "Choose player type: ";

        while (!(std::cin >> choice) || choice < 1 || choice > 2) {

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Choose 1 or 2: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    players[0] = create_player(name1, symbol1);
    players[1] = create_player(name2, symbol2);

    return players;
}

// Read a move from the human player
std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int x, y;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << ")"
              << ", enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 ||
           y < 0 || y > 2) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Enter two numbers from 0 to 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
