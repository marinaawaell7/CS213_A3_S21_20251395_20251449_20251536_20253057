
#include "SUS_game.h"

#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>
#include <climits>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

// Create a copy of the current board
std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

// Count all SUS sequences in rows, columns and diagonals
int SUSBoard::count_sus() const {

    int count = 0;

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

// Update board and calculate score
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

    int oldCount = count_sus();

    board[x][y] = symbol;
    n_moves++;

    int newCount = count_sus();
    int points = newCount - oldCount;

    if (symbol == 'S')
        scoreS += points;
    else
        scoreU += points;

    return true;
}

// Get score for a specific symbol
int SUSBoard::get_score(char symbol) const {

    symbol = static_cast<char>(
        std::toupper(static_cast<unsigned char>(symbol))
    );

    if (symbol == 'S')
        return scoreS;

    if (symbol == 'U')
        return scoreU;

    return 0;
}

// Check win
bool SUSBoard::is_win(const bgf::Player<char>& player) const {

    if (n_moves != 9)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) > get_score(opponent);
}

// Check lose
bool SUSBoard::is_lose(const bgf::Player<char>& player) const {

    if (n_moves != 9)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) < get_score(opponent);
}

// Check draw
bool SUSBoard::is_draw(const bgf::Player<char>& player) const {

    if (n_moves != 9)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'S') ? 'U' : 'S';

    return get_score(symbol) == get_score(opponent);
}

// Get all empty cells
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

// ==================== SUS Smart AI ====================

SUSSmartAI::SUSSmartAI(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

// Evaluate the board from the AI's point of view
static int evaluate_board(const SUSBoard& board, char aiSymbol) {

    char opponentSymbol = (aiSymbol == 'S') ? 'U' : 'S';

    return board.get_score(aiSymbol) -
           board.get_score(opponentSymbol);
}

// Minimax with Alpha-Beta Pruning
static int minimax(
    const SUSBoard& currentBoard,
    char currentSymbol,
    char aiSymbol,
    int alpha,
    int beta
) {

    std::vector<bgf::Move<char>> moves =
        currentBoard.get_valid_moves(currentSymbol);

    // Board is full
    if (moves.empty()) {
        return evaluate_board(currentBoard, aiSymbol);
    }

    bool maximizing = (currentSymbol == aiSymbol);

    if (maximizing) {

        int bestValue = INT_MIN;

        for (const auto& move : moves) {

            auto simulatedBoard = currentBoard.clone();

            if (!simulatedBoard->update_board(move))
                continue;

            const SUSBoard* nextBoard =
                dynamic_cast<const SUSBoard*>(simulatedBoard.get());

            if (!nextBoard)
                continue;

            char opponentSymbol =
                (currentSymbol == 'S') ? 'U' : 'S';

            int value = minimax(
                *nextBoard,
                opponentSymbol,
                aiSymbol,
                alpha,
                beta
            );

            bestValue = std::max(bestValue, value);
            alpha = std::max(alpha, bestValue);

            if (beta <= alpha)
                break;
        }

        return bestValue;
    }
    else {

        int bestValue = INT_MAX;

        for (const auto& move : moves) {

            auto simulatedBoard = currentBoard.clone();

            if (!simulatedBoard->update_board(move))
                continue;

            const SUSBoard* nextBoard =
                dynamic_cast<const SUSBoard*>(simulatedBoard.get());

            if (!nextBoard)
                continue;

            char nextSymbol =
                (currentSymbol == 'S') ? 'U' : 'S';

            int value = minimax(
                *nextBoard,
                nextSymbol,
                aiSymbol,
                alpha,
                beta
            );

            bestValue = std::min(bestValue, value);
            beta = std::min(beta, bestValue);

            if (beta <= alpha)
                break;
        }

        return bestValue;
    }
}

// Choose the best possible move
std::optional<bgf::Move<char>> SUSSmartAI::choose_move() {

    const bgf::Board<char>* baseBoard =
        this->get_board_ptr();

    if (!baseBoard)
        return std::nullopt;

    const SUSBoard* susBoard =
        dynamic_cast<const SUSBoard*>(baseBoard);

    if (!susBoard)
        return std::nullopt;

    char aiSymbol = this->get_symbol();

    std::vector<bgf::Move<char>> moves =
        susBoard->get_valid_moves(aiSymbol);

    if (moves.empty())
        return std::nullopt;

    int bestValue = INT_MIN;

    std::optional<bgf::Move<char>> bestMove;

    for (const auto& move : moves) {

        auto simulatedBoard = susBoard->clone();

        if (!simulatedBoard->update_board(move))
            continue;

        const SUSBoard* nextBoard =
            dynamic_cast<const SUSBoard*>(simulatedBoard.get());

        if (!nextBoard)
            continue;

        char opponentSymbol =
            (aiSymbol == 'S') ? 'U' : 'S';

        int value = minimax(
            *nextBoard,
            opponentSymbol,
            aiSymbol,
            INT_MIN,
            INT_MAX
        );

        if (value > bestValue) {

            bestValue = value;
            bestMove = move;
        }
    }

    return bestMove;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

// Setup players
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

    // Create player according to selected type
    auto create_player = [](const std::string& name, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        int choice;

        std::cout << "\n" << name << " (" << symbol << ")\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "3. Smart AI\n";
        std::cout << "Choose player type: ";

        while (!(std::cin >> choice) ||
               choice < 1 || choice > 3) {

            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Choose 1, 2 or 3: ";
        }

        if (choice == 2) {

            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }

        if (choice == 3) {

            return std::make_shared<SUSSmartAI>(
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

// Read human move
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

