
#include "BoardGame_Framework.h"
#include "Diamond Tic-Tac-Toe.h"

#include <iostream>
#include <limits>
#include <memory>
#include <algorithm>

using namespace std;

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, EMPTY) {

    // Mark cells outside the diamond
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (!is_valid_cell(i, j)) {
                board[i][j] = '#';
            }
        }
    }
}

// Check whether a cell belongs to the diamond
bool DiamondBoard::is_valid_cell(int row, int col) const {

    if (!in_bounds(row, col))
        return false;

    if (row == 0 || row == 4)
        return col == 2;

    if (row == 1 || row == 3)
        return col >= 1 && col <= 3;

    return true;
}

// Update board
bool DiamondBoard::update_board(const bgf::Move<char>& move) {

    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!is_valid_cell(row, col))
        return false;

    if (board[row][col] != EMPTY)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    ++n_moves;

    return true;
}

// Undo move
bool DiamondBoard::undo_move(const bgf::Move<char>& move) {

    int row = move.get_x();
    int col = move.get_y();

    if (!is_valid_cell(row, col))
        return false;

    if (board[row][col] != move.get_symbol())
        return false;

    board[row][col] = EMPTY;
    --n_moves;

    return true;
}

// Check winning condition
bool DiamondBoard::has_winning_pattern(char symbol) const {

    // Horizontal, vertical, diagonal down-right, diagonal down-left
    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    struct Segment {
        vector<pair<int, int>> cells;
        int direction;
        int length;
    };

    vector<Segment> segments;

    // Find all complete lines of length 3 and 4
    for (int length : {3, 4}) {

        for (int d = 0; d < 4; d++) {

            int dr = directions[d][0];
            int dc = directions[d][1];

            for (int row = 0; row < 5; row++) {
                for (int col = 0; col < 5; col++) {

                    vector<pair<int, int>> current;
                    bool valid = true;

                    for (int k = 0; k < length; k++) {

                        int r = row + k * dr;
                        int c = col + k * dc;

                        if (!is_valid_cell(r, c) ||
                            board[r][c] != symbol) {
                            valid = false;
                            break;
                        }

                        current.push_back({r, c});
                    }

                    if (valid) {
                        segments.push_back({current, d, length});
                    }
                }
            }
        }
    }

    // Check two lines with different lengths and directions
    for (int i = 0; i < (int)segments.size(); i++) {

        for (int j = i + 1; j < (int)segments.size(); j++) {

            const Segment& a = segments[i];
            const Segment& b = segments[j];

            if (a.length == b.length)
                continue;

            if (a.direction == b.direction)
                continue;

            int common = 0;

            for (const auto& p : a.cells) {
                for (const auto& q : b.cells) {

                    if (p == q)
                        common++;
                }
            }

            if (common == 1)
                return true;
        }
    }

    return false;
}

// Check winner
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {

    return has_winning_pattern(player.get_symbol());
}

// Check draw
bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {

    return n_moves == 13 &&
           !has_winning_pattern('X') &&
           !has_winning_pattern('O');
}

// Clone board
unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {

    return make_unique<DiamondBoard>(*this);
}

// Get valid moves
vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (is_valid_cell(i, j) && board[i][j] == EMPTY) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// Get display matrix
vector<vector<char>> DiamondBoard::get_display_matrix() const {

    return board;
}

// UI constructor
DiamondUI::DiamondUI() : bgf::ConsoleUI<char>(5) {
}

// Setup players
array<shared_ptr<bgf::Player<char>>, 2>
DiamondUI::setup_players() {

    cout << "\n=== Diamond Tic-Tac-Toe ===\n";

    string name1, name2;

    cout << "Enter Player 1 name (X): ";
    getline(cin >> ws, name1);

    cout << "Enter Player 2 name (O): ";
    getline(cin >> ws, name2);

    array<shared_ptr<bgf::Player<char>>, 2> players;

    players[0] = make_shared<bgf::Player<char>>(
        name1, 'X', bgf::PlayerType::HUMAN
    );

    players[1] = make_shared<bgf::Player<char>>(
        name2, 'O', bgf::PlayerType::HUMAN
    );

    return players;
}

// Get human move
optional<bgf::Move<char>>
DiamondUI::get_human_move(const bgf::Player<char>& player) {

    int row, col;

    cout << "\n" << player.get_name()
         << "'s turn (" << player.get_symbol() << ")\n";

    cout << "Enter row (0-4): ";

    if (!(cin >> row)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    cout << "Enter column (0-4): ";

    if (!(cin >> col)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    if (row < 0 || row > 4 || col < 0 || col > 4) {
        cout << "Invalid position!\n";
        return nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}

// Display diamond board
void DiamondUI::display_board_matrix(
    const vector<vector<char>>& matrix
) const {

    cout << "\n       0   1   2   3   4\n";

    for (int i = 0; i < 5; i++) {

        cout << "   " << i << "   ";

        for (int j = 0; j < 5; j++) {

            if (matrix[i][j] == '#') {
                cout << "    ";
            }
            else if (matrix[i][j] == ' ') {
                cout << " .  ";
            }
            else {
                cout << " " << matrix[i][j] << "  ";
            }
        }

        cout << "\n";
    }

    cout << endl;
}
// ==================== DIAMOND SMART AI ====================

DiamondSmartAI::DiamondSmartAI(
    std::string name,
    char symbol
)
    : bgf::Player<char>(
        name,
        symbol,
        bgf::PlayerType::AI
    ) {
}

char DiamondSmartAI::opponent_symbol() const {

    return (symbol == 'X') ? 'O' : 'X';
}


int DiamondSmartAI::minimax(
    bgf::Board<char>& simBoard,
    char currentSymbol,
    int depth
) const {

    char lastSymbol =
        (currentSymbol == 'X') ? 'O' : 'X';

    bgf::Player<char> lastPlayer(
        "Last Player",
        lastSymbol,
        bgf::PlayerType::AI
    );

    // Check whether the last player won.
    if (simBoard.is_win(lastPlayer)) {

        if (lastSymbol == symbol)
            return 100 - depth;

        return -100 + depth;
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
DiamondSmartAI::choose_move() {

    const bgf::Board<char>* originalBoard =
        get_board_ptr();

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