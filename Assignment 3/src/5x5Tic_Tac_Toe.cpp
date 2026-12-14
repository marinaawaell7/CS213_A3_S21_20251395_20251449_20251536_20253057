#include "5x5Tic_Tac_Toe.h"

#include <iostream>
#include <limits>

FiveByFiveBoard::FiveByFiveBoard()
: bgf::Board<char>(5, 5, BLANK) {
}

// Count all groups of three consecutive marks
int FiveByFiveBoard::count_sequences(char symbol) const {

const int directions[4][2] = {
    {0, 1},   // Horizontal
    {1, 0},   // Vertical
    {1, 1},   // Diagonal
    {1, -1}   // Other diagonal
};

int total = 0;

for (int row = 0; row < rows; row++) {
    for (int col = 0; col < columns; col++) {

        if (board[row][col] != symbol)
            continue;

        for (const auto& direction : directions) {

            int dr = direction[0];
            int dc = direction[1];

            int r2 = row + 2 * dr;
            int c2 = col + 2 * dc;

            if (!in_bounds(r2, c2))
                continue;

            if (board[row + dr][col + dc] == symbol &&
                board[r2][c2] == symbol) {

                total++;
            }
        }
    }
}

return total;
}

// Place X or O on the board
bool FiveByFiveBoard::update_board(
const bgf::Move<char>& move) {

int row = move.get_x();
int col = move.get_y();

char symbol = move.get_symbol();

if (!in_bounds(row, col))
    return false;

if (symbol != 'X' && symbol != 'O')
    return false;

if (board[row][col] != BLANK)
    return false;

// Stop after 24 moves
if (n_moves >= 24)
    return false;

board[row][col] = symbol;
n_moves++;

return true;
}

// Check winner
bool FiveByFiveBoard::is_win(
const bgf::Player<char>& player) const {

if (n_moves != 24)
    return false;

char me = player.get_symbol();

char opponent = (me == 'X') ? 'O' : 'X';

return count_sequences(me) >
       count_sequences(opponent);
}

// Check draw
bool FiveByFiveBoard::is_draw(
const bgf::Player<char>& player) const {

if (n_moves != 24)
    return false;

char me = player.get_symbol();

char opponent = (me == 'X') ? 'O' : 'X';

return count_sequences(me) ==
       count_sequences(opponent);
}

// Undo a move
bool FiveByFiveBoard::undo_move(
const bgf::Move<char>& move) {

int row = move.get_x();
int col = move.get_y();

if (!in_bounds(row, col))
    return false;

if (board[row][col] == BLANK)
    return false;

board[row][col] = BLANK;
n_moves--;

return true;
}

// Clone board
std::unique_ptr<bgf::Board<char>>
FiveByFiveBoard::clone() const {

return std::make_unique<FiveByFiveBoard>(*this);
}

// Get available moves
std::vector<bgf::Move<char>>
FiveByFiveBoard::get_valid_moves(char symbol) const {

std::vector<bgf::Move<char>> moves;

if (n_moves >= 24)
    return moves;

for (int row = 0; row < rows; row++) {
    for (int col = 0; col < columns; col++) {

        if (board[row][col] == BLANK) {

            moves.emplace_back(row, col, symbol);
        }
    }
}

return moves;
}

// UI constructor
FiveByFiveUI::FiveByFiveUI()
: bgf::ConsoleUI<char>(3) {
}

// Setup players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
FiveByFiveUI::setup_players() {

std::string name1, name2;

std::cout << "Enter Player 1 name (X): ";
std::getline(std::cin >> std::ws, name1);

std::cout << "Enter Player 2 name (O): ";
std::getline(std::cin >> std::ws, name2);

return {
    std::make_shared<bgf::Player<char>>(
        name1, 'X', bgf::PlayerType::HUMAN),

    std::make_shared<bgf::Player<char>>(
        name2, 'O', bgf::PlayerType::HUMAN)
};
}

// Read player move
std::optional<bgf::Move<char>>
FiveByFiveUI::get_human_move(
const bgf::Player<char>& player) {

int row, col;

std::cout << player.get_name()
          << " (" << player.get_symbol()
          << ") enter row and column (0-4): ";

if (!(std::cin >> row >> col)) {

    std::cin.clear();

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    return std::nullopt;
}

return bgf::Move<char>(
    row, col, player.get_symbol()
);
}

// Start Game 3
void play_5x5() {

auto board =
    std::make_shared<FiveByFiveBoard>();

auto ui =
    std::make_shared<FiveByFiveUI>();

auto players = ui->setup_players();

bgf::GameEngine<char> game(
    board, players, ui
);

game.run();
}