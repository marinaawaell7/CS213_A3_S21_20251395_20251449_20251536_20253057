#include "BoardGame_Framework.h"
#include "Obstacles Tic Tac Toe.h"

#include <iostream>
#include <algorithm>
#include <limits>

using namespace std;

ObstaclesBoard::ObstaclesBoard(): bgf::Board<char>(6, 6, '.'), rng(random_device{}()) {
}

// Add two random obstacles
void ObstaclesBoard::add_random_obstacles(vector<pair<int, int>>& added) {
    
    vector<pair<int, int>> emptyCells;
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 6; c++) {
            if (board[r][c] == '.') {
                emptyCells.push_back({r, c});
            }
        }
    }
    
    shuffle(emptyCells.begin(), emptyCells.end(), rng);
    int count = min(2, (int)emptyCells.size());
    for (int i = 0; i < count; i++) {
        int r = emptyCells[i].first;
        int c = emptyCells[i].second;
        board[r][c] = '#';
        added.push_back({r, c});
    }
}

// Update board
bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x, y))
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (board[x][y] != '.')
        return false;

    board[x][y] = symbol;
    n_moves++;
    vector<pair<int, int>> added;

    // After one round
    if (n_moves % 2 == 0) {
        add_random_obstacles(added);
    }
    obstacleHistory.push_back(added);
    return true;
}

// delete last move
bool ObstaclesBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != symbol)
        return false;

    if (obstacleHistory.empty())
        return false;

    // Remove obstacles created by this move
    for (const auto& pos : obstacleHistory.back()) {
        int r = pos.first;
        int c = pos.second;
        board[r][c] = '.';
    }

    obstacleHistory.pop_back();
    board[x][y] = '.';
    n_moves--;
    return true;
}

// Check four consecutive symbols
bool ObstaclesBoard::has_four(char symbol) const {
    const int directions[4][2] = {
        {0, 1},   // Horizontal
        {1, 0},   // Vertical
        {1, 1},   // Diagonal
        {1, -1}   // Other diagonal
    };

    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 6; c++) {
            if (board[r][c] != symbol)
                continue;
                for (int d = 0; d < 4; d++) {
                    int count = 1;
                    int dr = directions[d][0];
                    int dc = directions[d][1];
                    
                    for (int k = 1; k < 4; k++) {
                    int nr = r + k * dr;
                    int nc = c + k * dc;
                    
                    if (nr < 0 || nr >= 6 || nc < 0 || nc >= 6)
                        break;

                    if (board[nr][nc] == symbol)
                    count++;
                    
                    else
                        break;
                }

                if (count == 4)
                    return true;
            }
        }
    }

    return false;
}

// Check the winner
bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

// Check the draw
bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 6; c++) {
            if (board[r][c] == '.')
                return false;
        }
    }

    return true;
}

// Clone the board
unique_ptr<bgf::Board<char>> ObstaclesBoard::clone() const {
    return make_unique<ObstaclesBoard>(*this);
}

// Get valid moves
vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    
    if (symbol != 'X' && symbol != 'O')
    return moves;

    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 6; c++) {
            if (board[r][c] == '.') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }

    return moves;
}

// Display the board
vector<vector<char>> ObstaclesBoard::get_display_matrix() const {
    return board;
}

ObstaclesUI::ObstaclesUI(): bgf::ConsoleUI<char>(3) {
}

// Setup players
array<shared_ptr<bgf::Player<char>>, 2> ObstaclesUI::setup_players() {
    string name1 = prompt_player_name("Player 1 (X)");
    string name2 = prompt_player_name("Player 2 (O)");

    auto player1 = make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    auto player2 = make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    return {player1, player2};
}

// Get human move
optional<bgf::Move<char>> ObstaclesUI::get_human_move(const bgf::Player<char>& player) {

    int row, col;
    while (true) {
        cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")" << ", enter row and column (0-5): ";
        if (!(cin >> row >> col)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (row < 0 || row >= 6 || col < 0 || col >= 6) {
            cout << "Position must be between 0 and 5.\n";
            continue;
        }

        const auto* board = player.get_board_ptr();
        if (board->get_cell(row, col) != '.') {
            cout << "This cell is occupied. Choose another cell.\n";
            continue;
        }

        return bgf::Move<char>(row, col, player.get_symbol());
    }
}

// Display the board
void ObstaclesUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    cout << "\n";
    cout << "     0   1   2   3   4   5\n";
    cout << "   -------------------------\n";

    for (int r = 0; r < 6; r++) {
        cout << r << "  |";
        for (int c = 0; c < 6; c++) {
            cout << " " << matrix[r][c] << " |";
        }

        cout << "\n";
        cout << "   -------------------------\n";
    }

    cout << "\n";
    cout << "X = Player 1\n";
    cout << "O = Player 2\n";
    cout << "# = Obstacle\n";
    cout << ". = Empty cell\n\n";
}