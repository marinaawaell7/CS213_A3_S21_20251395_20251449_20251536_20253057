#include "Misere Tic Tac Toe.h"
#include <iostream>
#include <limits>
#include <algorithm>

#include <random>
#include <ctime>
#include <utility>

MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK) {}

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

bool MisereBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;
    n_moves--;

    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';
    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return has_three_in_a_row(opponent);
    return has_three_in_a_row(opponent);
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {

    return n_moves == 9 &&
           !has_three_in_a_row('X') &&
           !has_three_in_a_row('O');
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {

    return std::make_unique<MisereBoard>(*this);
}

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

// ==================== Misere UI ====================

MisereUI::MisereUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MisereUI::setup_players() {

    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
MisereUI::get_human_move(const bgf::Player<char>& player) {

    int x, y;

    std::cout << player.get_name()
              << " (" << player.get_symbol()
              << "), enter row and column (0-2): ";

    if (!(std::cin >> x >> y)) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        return std::nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}


bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

// ==================== Misere Smart AI ====================

namespace {

typedef std::array<std::array<char, 3>, 3> MisereGrid;

bool misere_has_line(const MisereGrid& g, char s) {
    for (int i = 0; i < 3; i++) {
        if (g[i][0] == s && g[i][1] == s && g[i][2] == s) return true;
        if (g[0][i] == s && g[1][i] == s && g[2][i] == s) return true;
    }
    return (g[0][0] == s && g[1][1] == s && g[2][2] == s) ||
           (g[0][2] == s && g[1][1] == s && g[2][0] == s);
}

// Value for the player `cur` who is about to move.
// positive = good for cur, negative = bad for cur.
int misere_negamax(MisereGrid& g, char cur, char other, int depth) {
    int best = -100;
    bool moved = false;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (g[i][j] != ' ')
                continue;

            moved = true;
            g[i][j] = cur;

            int value;

            if (misere_has_line(g, cur))
                value = -10 + depth;   // making a line = loss (a later loss is better)
            else
                value = -misere_negamax(g, other, cur, depth + 1);

            g[i][j] = ' ';

            best = std::max(best, value);
        }
    }

    return moved ? best : 0;           // full board = draw
}

} // namespace

MisereSmartPlayer::MisereSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::RANDOM) {}

std::optional<bgf::Move<char>> MisereSmartPlayer::choose_move() {

    auto board = this->get_board_ptr();

    if (!board)
        return std::nullopt;

    auto matrix = board->get_board_matrix();

    MisereGrid g;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            g[i][j] = matrix[i][j];

    char me = this->get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    int bestValue = -100;
    std::vector<std::pair<int, int>> bestCells;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (g[i][j] != ' ')
                continue;

            g[i][j] = me;

            int value = misere_has_line(g, me)
                ? -10
                : -misere_negamax(g, opp, me, 1);

            g[i][j] = ' ';

            if (value > bestValue) {
                bestValue = value;
                bestCells.clear();
            }

            if (value == bestValue)
                bestCells.push_back(std::make_pair(i, j));
        }
    }

    if (bestCells.empty())
        return std::nullopt;

    // random choice between equally good moves so games don't repeat
    static std::mt19937 rng((unsigned)std::time(nullptr));

    std::uniform_int_distribution<int> pick(0, (int)bestCells.size() - 1);
    std::pair<int, int> cell = bestCells[pick(rng)];

    return bgf::Move<char>(cell.first, cell.second, me);
}

// ==================== Misere UI ====================

MisereUI::MisereUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MisereUI::setup_players() {

    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<MisereSmartPlayer>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
MisereUI::get_human_move(const bgf::Player<char>& player) {

    int x, y;

    std::cout << player.get_name()
              << " (" << player.get_symbol()
              << "), enter row and column (0-2): ";

    if (!(std::cin >> x >> y)) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        return std::nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}