
#include "Misere Tic Tac Toe.h"
#include <iostream>
#include <limits>
#include <algorithm>

// ==================== Misere Board ====================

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

    return has_three_in_a_row(opponent);
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {

    return has_three_in_a_row(player.get_symbol());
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

// ==================== SMART AI ====================

MisereSmartAI::MisereSmartAI(std::string name, char symbol)
    : bgf::Player<char>(
        name,
        symbol,
        bgf::PlayerType::AI
    ) {
}

char MisereSmartAI::opponent_symbol() const {

    return (symbol == 'X') ? 'O' : 'X';
}

int MisereSmartAI::minimax(
    bgf::Board<char>& simBoard,
    char currentSymbol,
    int depth
) const {

    // Check the player who made the LAST move.
    char lastSymbol = (currentSymbol == 'X') ? 'O' : 'X';

    bgf::Player<char> lastPlayer(
        "Last Player",
        lastSymbol,
        bgf::PlayerType::AI
    );

    // In Misere, making three in a row means losing.
    if (simBoard.is_lose(lastPlayer)) {

        // If AI made the last move, AI loses.
        if (lastSymbol == symbol)
            return -100 + depth;

        // If the opponent made the last move, AI wins.
        return 100 - depth;
    }

    if (simBoard.is_draw(lastPlayer))
        return 0;

    std::vector<bgf::Move<char>> moves =
        simBoard.get_valid_moves(currentSymbol);

    if (moves.empty())
        return 0;

    bool maximizing = (currentSymbol == symbol);

    int bestScore = maximizing ? -10000 : 10000;

    for (const auto& move : moves) {

        if (!simBoard.update_board(move))
            continue;

        char nextSymbol =
            (currentSymbol == 'X') ? 'O' : 'X';

        int score = minimax(
            simBoard,
            nextSymbol,
            depth + 1
        );

        simBoard.undo_move(move);

        if (maximizing)
            bestScore = std::max(bestScore, score);
        else
            bestScore = std::min(bestScore, score);
    }

    return bestScore;
}

std::optional<bgf::Move<char>>
MisereSmartAI::choose_move() {

    const bgf::Board<char>* originalBoard = get_board_ptr();

    if (!originalBoard)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> simBoard =
        originalBoard->clone();

    if (!simBoard)
        return std::nullopt;

    std::vector<bgf::Move<char>> moves =
        simBoard->get_valid_moves(symbol);

    if (moves.empty())
        return std::nullopt;

    int bestScore = -10000;

    std::optional<bgf::Move<char>> bestMove;

    for (const auto& move : moves) {

        if (!simBoard->update_board(move))
            continue;

        int score = minimax(
            *simBoard,
            opponent_symbol(),
            1
        );

        simBoard->undo_move(move);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

// ==================== Misere UI ====================

MisereUI::MisereUI()
    : bgf::ConsoleUI<char>(3) {}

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

        return std::make_shared<bgf::Player<char>>(
            name,
            symbol,
            bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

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
