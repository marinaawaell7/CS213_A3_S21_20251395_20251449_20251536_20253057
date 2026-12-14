
#include "Misere Tic Tac Toe.h"
#include <iostream>
#include <limits>
#include <algorithm>

// Constructor
MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK) {}

// Check if a symbol has three in a row
bool MisereBoard::has_three_in_a_row(char symbol) const {

    for (int i = 0; i < 3; i++) {

        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol)
            return true;

        if (board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol)
            return true;
    }

    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
        return true;

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
        return true;

    return false;
}

// Update board
bool MisereBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != BLANK)
        return false;

    board[x][y] = move.get_symbol();
    n_moves++;

    return true;
}

// Undo move
bool MisereBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;
    n_moves--;

    return true;
}

// A player does not win by completing a line in Misere
bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

// A player loses if they complete three in a row
bool MisereBoard::is_lose(const bgf::Player<char>& player) const {

    return has_three_in_a_row(player.get_symbol());
}

// Draw
bool MisereBoard::is_draw(const bgf::Player<char>& player) const {

    return n_moves == 9 &&
           !has_three_in_a_row('X') &&
           !has_three_in_a_row('O');
}

// Clone board
std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {

    return std::make_unique<MisereBoard>(*this);
}

// Get valid moves
std::vector<bgf::Move<char>>
MisereBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// UI constructor
MisereUI::MisereUI() : bgf::ConsoleUI<char>(3) {}

// Setup players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
MisereUI::setup_players() {

    auto create_player = [this](
        const std::string& label,
        char symbol
    ) -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }

        if (type == bgf::PlayerType::AI) {
            display_message(
                "Smart AI is not implemented for Misere. "
                "Random Computer will be used instead."
            );

            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }

        return std::make_shared<bgf::Player<char>>(
            name,
            symbol,
            bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O')
    };
}

// Get human move
std::optional<bgf::Move<char>>
MisereUI::get_human_move(
    const bgf::Player<char>& player
) {

    int x, y;

    std::cout << player.get_name()
              << " (" << player.get_symbol()
              << "), enter row and column (0-2): ";

    if (!(std::cin >> x >> y)) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        return std::nullopt;
    }

    return bgf::Move<char>(
        x, y, player.get_symbol()
    );
}
