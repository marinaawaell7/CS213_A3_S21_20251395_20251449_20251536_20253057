#include "5x5Tic_Tac_Toe.h"

#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;


// ================= BOARD =================

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}


// Count sequences of three
int FiveByFiveBoard::count_sequences(char symbol) const {

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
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


// Update board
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

    if (n_moves >= 24)
        return false;

    board[row][col] = symbol;
    n_moves++;

    return true;
}


// Check win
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


// Undo move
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


// Clone
unique_ptr<bgf::Board<char>>
FiveByFiveBoard::clone() const {

    return make_unique<FiveByFiveBoard>(*this);
}


// Get valid moves
vector<bgf::Move<char>>
FiveByFiveBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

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


// ================= SMART AI =================


// Constructor
FiveByFiveAI::FiveByFiveAI(
    string name, char symbol)
    : bgf::Player<char>(
        name, symbol, bgf::PlayerType::AI) {
}


// Evaluate board
int FiveByFiveAI::evaluate_board(
    const bgf::Board<char>& board) const {

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    int score = 0;

    char me = this->symbol;

    char opponent = (me == 'X') ? 'O' : 'X';

    int rows = board.get_rows();
    int cols = board.get_columns();

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {

            for (const auto& direction : directions) {

                int dr = direction[0];
                int dc = direction[1];

                int r2 = row + 2 * dr;
                int c2 = col + 2 * dc;

                if (r2 < 0 || r2 >= rows ||
                    c2 < 0 || c2 >= cols)
                    continue;

                int my_count = 0;
                int opponent_count = 0;

                for (int k = 0; k < 3; k++) {

                    char cell = board.get_cell(
                        row + k * dr,
                        col + k * dc
                    );

                    if (cell == me)
                        my_count++;

                    else if (cell == opponent)
                        opponent_count++;
                }

                // Ignore mixed sequences
                if (my_count > 0 && opponent_count > 0)
                    continue;

                // AI score
                if (my_count == 3)
                    score += 1000;

                else if (my_count == 2)
                    score += 10;

                else if (my_count == 1)
                    score += 1;

                // Opponent score
                if (opponent_count == 3)
                    score -= 1000;

                else if (opponent_count == 2)
                    score -= 10;

                else if (opponent_count == 1)
                    score -= 1;
            }
        }
    }

    return score;
}


// Choose best move
optional<bgf::Move<char>>
FiveByFiveAI::choose_move() {

    const bgf::Board<char>* current =
        this->get_board_ptr();

    if (!current)
        return nullopt;

    char me = this->symbol;

    char opponent = (me == 'X') ? 'O' : 'X';

    vector<bgf::Move<char>> moves =
        current->get_valid_moves(me);

    if (moves.empty())
        return nullopt;

    int best_score = numeric_limits<int>::min();

    optional<bgf::Move<char>> best_move;

    // Try every possible AI move
    for (const auto& move : moves) {

        auto after_ai = current->clone();

        if (!after_ai->update_board(move))
            continue;

        vector<bgf::Move<char>> opponent_moves =
            after_ai->get_valid_moves(opponent);

        int worst_score =
            numeric_limits<int>::max();

        // Predict opponent response
        if (opponent_moves.empty()) {

            worst_score = evaluate_board(*after_ai);
        }

        else {

            for (const auto& opponent_move : opponent_moves) {

                auto after_opponent = after_ai->clone();

                if (!after_opponent->update_board(opponent_move))
                    continue;

                int score =
                    evaluate_board(*after_opponent);

                worst_score = min(worst_score, score);
            }
        }

        // Choose the move with the best worst-case result
        if (worst_score > best_score) {

            best_score = worst_score;

            best_move = move;
        }
    }

    return best_move;
}


// ================= UI =================


// Constructor
FiveByFiveUI::FiveByFiveUI()
    : bgf::ConsoleUI<char>(3) {
}


// Setup players
array<shared_ptr<bgf::Player<char>>, 2>
FiveByFiveUI::setup_players() {

    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        string name;

        if (i == 0)
            name = prompt_player_name("Player 1 (X)");
        else
            name = prompt_player_name("Player 2 (O)");

        bgf::PlayerType type =
            prompt_player_type(name);

        char symbol = (i == 0) ? 'X' : 'O';

        if (type == bgf::PlayerType::HUMAN) {

            players[i] =
                make_shared<bgf::Player<char>>(
                    name, symbol,
                    bgf::PlayerType::HUMAN
                );
        }

        else if (type == bgf::PlayerType::RANDOM) {

            players[i] =
                make_shared<bgf::RandomPlayer<char>>(
                    name, symbol
                );
        }

        else {

            players[i] =
                make_shared<FiveByFiveAI>(
                    name, symbol
                );
        }
    }

    return players;
}


// Get human move
optional<bgf::Move<char>>
FiveByFiveUI::get_human_move(
    const bgf::Player<char>& player) {

    int row, col;

    cout << player.get_name()
         << " (" << player.get_symbol()
         << ") enter row and column (0-4): ";

    if (!(cin >> row >> col)) {

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        return nullopt;
    }

    return bgf::Move<char>(
        row, col, player.get_symbol()
    );
}


// ================= START GAME =================


void play_5x5() {

    auto board =
        make_shared<FiveByFiveBoard>();

    auto ui =
        make_shared<FiveByFiveUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(
        board, players, ui
    );

    game.run();
}