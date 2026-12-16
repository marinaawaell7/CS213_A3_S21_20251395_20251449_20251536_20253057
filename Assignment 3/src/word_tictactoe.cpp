#include "word_tictactoe.h"

#include <iostream>
#include <fstream>
#include <cctype>
#include <limits>
#include <random>

// Constructor
WordTicTacToeBoard::WordTicTacToeBoard(
    const std::string& dictionary_file)
    : bgf::Board<char>(3, 3, BLANK) {

    load_dictionary(dictionary_file);
}

// Load dictionary
bool WordTicTacToeBoard::load_dictionary(
    const std::string& filename) {

    std::ifstream input(filename);

    if (!input)
        return false;

    std::string word;

    while (input >> word) {

        if (word.size() != 3)
            continue;

        for (char& ch : word) {
            ch = static_cast<char>(
                std::toupper(static_cast<unsigned char>(ch))
            );
        }

        bool valid = true;

        for (char ch : word) {
            if (!std::isalpha(static_cast<unsigned char>(ch))) {
                valid = false;
                break;
            }
        }

        if (valid)
            valid_words.insert(word);
    }

    return !valid_words.empty();
}

// Check dictionary
bool WordTicTacToeBoard::dictionary_loaded() const {
    return !valid_words.empty();
}

// Get word from direction
std::string WordTicTacToeBoard::get_line_word(
    int row, int col, int dr, int dc) const {

    std::string word;

    for (int i = 0; i < 3; i++) {

        int r = row + i * dr;
        int c = col + i * dc;

        if (!in_bounds(r, c) || board[r][c] == BLANK)
            return "";

        word += board[r][c];
    }

    return word;
}

// Check valid word
bool WordTicTacToeBoard::has_valid_word() const {

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int row = 0; row < 3; row++) {

        for (int col = 0; col < 3; col++) {

            for (const auto& direction : directions) {

                std::string word = get_line_word(
                    row,
                    col,
                    direction[0],
                    direction[1]
                );

                if (!word.empty() &&
                    valid_words.find(word) != valid_words.end()) {

                    return true;
                }
            }
        }
    }

    return false;
}

// Place letter
bool WordTicTacToeBoard::update_board(
    const bgf::Move<char>& move) {

    int row = move.get_x();
    int col = move.get_y();

    char letter = move.get_symbol();

    letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(letter))
    );

    if (!in_bounds(row, col))
        return false;

    if (!std::isalpha(static_cast<unsigned char>(letter)))
        return false;

    if (board[row][col] != BLANK)
        return false;

    if (n_moves >= 9)
        return false;

    board[row][col] = letter;
    n_moves++;

    return true;
}

// Check winner
bool WordTicTacToeBoard::is_win(
    const bgf::Player<char>& player) const {

    return has_valid_word();
}

// Check draw
bool WordTicTacToeBoard::is_draw(
    const bgf::Player<char>& player) const {

    return n_moves == 9 && !has_valid_word();
}

// Undo move
bool WordTicTacToeBoard::undo_move(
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
WordTicTacToeBoard::clone() const {

    return std::make_unique<WordTicTacToeBoard>(*this);
}

// Get empty cells
std::vector<bgf::Move<char>>
WordTicTacToeBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    if (n_moves >= 9)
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

// Check if a move creates a winning word
bool creates_winning_word(
    WordTicTacToeBoard& board,
    const bgf::Move<char>& move) {

    auto copied_board = board.clone();

    copied_board->update_board(move);

    bgf::Player<char> dummy(
        "AI", 'A', bgf::PlayerType::HUMAN
    );

    return copied_board->is_win(dummy);
}

// Count possible winning positions
int count_opponent_winning_moves(
    WordTicTacToeBoard& board) {

    auto moves = board.get_valid_moves('A');

    int threats = 0;

    for (const auto& position : moves) {

        bool winning_position = false;

        for (char letter = 'A'; letter <= 'Z'; letter++) {

            bgf::Move<char> move(
                position.get_x(),
                position.get_y(),
                letter
            );

            if (creates_winning_word(board, move)) {
                winning_position = true;
                break;
            }
        }

        if (winning_position)
            threats++;
    }

    return threats;
}

// Smart AI constructor
WordTicTacToeAI::WordTicTacToeAI(
    const std::string& name,
    char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

// Smart AI move
std::optional<bgf::Move<char>>
WordTicTacToeAI::choose_move() {

    auto board =
        std::dynamic_pointer_cast<WordTicTacToeBoard>(
            this->boardPtr
        );

    if (!board)
        return std::nullopt;

    auto moves = board->get_valid_moves('A');

    if (moves.empty())
        return std::nullopt;

    int best_score = -100000;

    std::optional<bgf::Move<char>> best_move;

    for (const auto& position : moves) {

        for (char letter = 'A'; letter <= 'Z'; letter++) {

            bgf::Move<char> move(
                position.get_x(),
                position.get_y(),
                letter
            );

            if (creates_winning_word(*board, move))
                return move;

            auto copied_board = board->clone();

            copied_board->update_board(move);

            auto next_board =
                dynamic_cast<WordTicTacToeBoard*>(
                    copied_board.get()
                );

            if (!next_board)
                continue;

            int threats =
                count_opponent_winning_moves(*next_board);

            int score = -threats * 100;

            if (position.get_x() == 1 &&
                position.get_y() == 1) {

                score += 5;
            }

            if (score > best_score) {

                best_score = score;
                best_move = move;
            }
        }
    }

    return best_move;
}

// Random player constructor
WordTicTacToeRandomPlayer::WordTicTacToeRandomPlayer(
    const std::string& name,
    char symbol)
    : bgf::Player<char>(
        name, symbol, bgf::PlayerType::RANDOM) {
}

// Random player move
std::optional<bgf::Move<char>>
WordTicTacToeRandomPlayer::choose_move() {

    auto board =
        std::dynamic_pointer_cast<WordTicTacToeBoard>(
            this->boardPtr
        );

    if (!board)
        return std::nullopt;

    auto moves = board->get_valid_moves('A');

    if (moves.empty())
        return std::nullopt;

    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<> position_dist(
        0, static_cast<int>(moves.size()) - 1
    );

    std::uniform_int_distribution<> letter_dist('A', 'Z');

    auto position = moves[position_dist(gen)];

    char letter = static_cast<char>(letter_dist(gen));

    return bgf::Move<char>(
        position.get_x(),
        position.get_y(),
        letter
    );
}

// UI constructor
WordTicTacToeUI::WordTicTacToeUI()
    : bgf::ConsoleUI<char>(3) {
}

// Setup players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
WordTicTacToeUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        std::string label =
            "Player " + std::to_string(i + 1);

        std::string name = prompt_player_name(label);

        bgf::PlayerType type = prompt_player_type(label);

        char symbol = (i == 0) ? '1' : '2';

        if (type == bgf::PlayerType::HUMAN) {

            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
        else if (type == bgf::PlayerType::RANDOM) {

            players[i] = std::make_shared<WordTicTacToeRandomPlayer>(
                name, symbol
            );
        }
        else {

            players[i] = std::make_shared<WordTicTacToeAI>(
                name, symbol
            );
        }
    }

    return players;
}

// Read human move
std::optional<bgf::Move<char>>
WordTicTacToeUI::get_human_move(
    const bgf::Player<char>& player) {

    int row, col;
    char letter;

    std::cout << player.get_name()
              << " enter row, column and letter "
              << "(example: 1 2 A): ";

    if (!(std::cin >> row >> col >> letter)) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        return std::nullopt;
    }

    letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(letter))
    );

    return bgf::Move<char>(row, col, letter);
}

// Start Game 4
void play_word_tic_tac_toe() {

    auto board =
        std::make_shared<WordTicTacToeBoard>("dic.txt");

    if (!board->dictionary_loaded()) {

        std::cout << "Error: dic.txt not found or empty!\n";

        return;
    }

    auto ui =
        std::make_shared<WordTicTacToeUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(
        board, players, ui
    );

    game.run();
}