#include <iostream>
#include <memory>
#include <array>
#include <algorithm>
#include <limits>

#include "BoardGame_Framework.h"
#include "Numerical Tic Tac Tok.h"

using namespace std;
using namespace bgf;

//NUMERICAL BOARD
class NumericalBoard : public Board<int> {
private:
    array<bool, 10> used{};
    vector<int> moveHistory;

public:
    NumericalBoard();
    bool has_sum_15() const;
    bool update_board(const Move<int>& move) override;
    bool undo_move(const Move<int>& move) override;
    bool is_win(const Player<int>& player) const override;
    bool is_draw(const Player<int>& player) const override;
    unique_ptr<Board<int>> clone() const override;
    vector<Move<int>> get_valid_moves(int symbol) const override;
    vector<vector<int>> get_display_matrix() const override;
};

NumericalBoard::NumericalBoard() : Board<int>(3, 3, 0){
    for (int i = 0; i < 10; ++i) {
    used[i] = false;
    }
}

// Check sum 15
bool NumericalBoard::has_sum_15() const{
    // Rows
    for (int i = 0; i < 3; i++){
        if (board[i][0] != 0 &&
            board[i][1] != 0 &&
            board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15){
            return true;
        }
    }

    // Columns
    for (int j = 0; j < 3; j++){
        if (board[0][j] != 0 && board[1][j] != 0 && board[2][j] != 0 && board[0][j] + board[1][j] + board[2][j] == 15){
            return true;
        }
    }

    // Main diagonal
    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 && board[0][0] + board[1][1] + board[2][2] == 15){
        return true;
    }

    // Other diagonal
    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 && board[0][2] + board[1][1] + board[2][0] == 15){
        return true;
    }
    return false;
}

// Update board
bool NumericalBoard::update_board(const Move<int>& move){
    int row = move.get_x();
    int col = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(row, col))
    return false;

    if (board[row][col] != 0)
    return false;

    if (number < 1 || number > 9)
    return false;

    if (used[number])
    return false;
    board[row][col] = number;
    used[number] = true;
    moveHistory.push_back(number);
    ++n_moves;
    return true;
}

// Undo last move
bool NumericalBoard::undo_move(const Move<int>& move){
    int row = move.get_x();
    int col = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(row, col))
    return false;

    if (number < 1 || number > 9)
    return false;

    if (board[row][col] != number)
    return false;

    if (moveHistory.empty())
    return false;

    if (moveHistory.back() != number)
    return false;
    board[row][col] = 0;
    used[number] = false;
    moveHistory.pop_back();
    --n_moves;
    return true;
}

// Check winner
bool NumericalBoard::is_win(const Player<int>& player) const{
    if (moveHistory.empty())
    return false;

    if (!has_sum_15())
    return false;
    int lastNumber = moveHistory.back();
    return lastNumber % 2 == player.get_symbol() % 2;
}

// Check draw
bool NumericalBoard::is_draw(const Player<int>& player) const{
    return n_moves == 9 && !has_sum_15();
}

// Clone board
unique_ptr<Board<int>> NumericalBoard::clone() const{
    return make_unique<NumericalBoard>(*this);
}

// Get valid moves
vector<Move<int>> NumericalBoard::get_valid_moves(int symbol) const{
    vector<Move<int>> moves;
    if (symbol != 1 && symbol != 2)
    return moves;

    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (board[i][j] != 0)
            continue;
            for (int number = 1; number <= 9; number++){
                if (used[number])
                continue;
                if (number % 2 != symbol % 2)
                continue;
                moves.emplace_back(i, j, number);
            }
        }
    }
    return moves;
}

// Display matrix
vector<vector<int>> NumericalBoard::get_display_matrix() const{
    vector<vector<int>> display = board;
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (display[i][j] == 0)
            display[i][j] = -1;
        }
    }
    return display;
}


//SMART AI
NumericalSmartPlayer::NumericalSmartPlayer(string name, int symbol) : Player<int>(name, symbol, PlayerType::AI) {
}

// Minimax with Alpha-Beta Pruning
int minimax( NumericalBoard& currentBoard, int aiSymbol, int currentSymbol, int depth, int alpha, int beta) {
    Player<int> aiPlayer("AI", aiSymbol, PlayerType::AI);
    Player<int> opponent("Opponent", aiSymbol == 1 ? 2 : 1, PlayerType::HUMAN);

    // AI wins
    if (currentBoard.is_win(aiPlayer))
     return 100 + depth;

    // Opponent wins
    if (currentBoard.is_win(opponent))
    return -100 - depth;

    // Draw
    if (currentBoard.is_draw(aiPlayer))
    return 0;
    vector<Move<int>> moves = currentBoard.get_valid_moves(currentSymbol);

    if (moves.empty())
    return 0;
    int nextSymbol = (currentSymbol == 1) ? 2 : 1;

    // Maximizing player
    if (currentSymbol == aiSymbol){
        int bestScore = -10000;
        for (const auto& move : moves){
            NumericalBoard nextBoard = currentBoard;
            nextBoard.update_board(move);
            int score = minimax(nextBoard, aiSymbol, nextSymbol, depth - 1, alpha, beta);
            bestScore = max(bestScore, score);
            alpha = max(alpha, bestScore);
            if (beta <= alpha)
            break;
        }
        return bestScore;
    }

    // Minimizing player
    else {
        int bestScore = 10000;
        for (const auto& move : moves){
            NumericalBoard nextBoard = currentBoard;
            nextBoard.update_board(move);
            int score = minimax(nextBoard, aiSymbol, nextSymbol, depth - 1, alpha, beta);
            bestScore = min(bestScore, score);
            beta = min(beta, bestScore);
            if (beta <= alpha)
            break;
        }
        return bestScore;
    }
}


// Choose best move
optional<Move<int>> NumericalSmartPlayer::choose_move(){
    const Board<int>* baseBoard = get_board_ptr();
    if (!baseBoard)
    return nullopt;
    const NumericalBoard* numericalBoard = dynamic_cast<const NumericalBoard*>(baseBoard);

    if (!numericalBoard)
    return nullopt;
    vector<Move<int>> moves = numericalBoard->get_valid_moves(symbol);

    if (moves.empty())
    return nullopt;
    int opponentSymbol = (symbol == 1) ? 2 : 1;
    int bestScore = -10000;
    optional<Move<int>> bestMove;
    for (const auto& move : moves){
        NumericalBoard nextBoard = *numericalBoard;
        nextBoard.update_board(move);
        int score = minimax(nextBoard, symbol, opponentSymbol, 8, -10000, 10000);
        if (score > bestScore){
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}


// Numerical UI
NumericalUI::NumericalUI() : ConsoleUI<int>(3) {
}

// Setup players
array<shared_ptr<Player<int>>, 2> NumericalUI::setup_players() {
    cout << "\n=== Numerical Tic-Tac-Toe ===\n";
    array<shared_ptr<Player<int>>, 2> players;
    for (int i = 0; i < 2; i++){
        string name;
        cout << "Enter Player " << i + 1 << " name: ";
        getline(cin >> ws, name);
        int symbol = (i == 0) ? 1 : 2;
        cout << "\nChoose player type for " << name << ":\n";
        PlayerType type = prompt_player_type(name);
        if (type == PlayerType::HUMAN){
            players[i] = make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
        }

        else if (type == PlayerType::RANDOM){
            players[i] = make_shared<RandomPlayer<int>>(name, symbol);
        }

        else{
            players[i] = make_shared<NumericalSmartPlayer>(name, symbol);
        }
    }
    return players;
}

// Get human move
optional<Move<int>> NumericalUI::get_human_move(const Player<int>& player){
    int row, col, number;
    cout << "\n" << player.get_name() << "'s turn.\n";

    if (player.get_symbol() == 1){
        cout << "Available numbers: 1 3 5 7 9\n";
    }
    else{
        cout << "Available numbers: 2 4 6 8\n";
    }
    cout << "Enter row (0-2): ";

    if (!(cin >> row)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    cout << "Enter column (0-2): ";

    if (!(cin >> col)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    cout << "Enter number: ";

    if (!(cin >> number)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    if (row < 0 || row > 2 || col < 0 || col > 2){
        cout << "Invalid position!\n";
        return nullopt;
    }

    if (number < 1 || number > 9){
        cout << "Number must be between 1 and 9!\n";
        return nullopt;
    }

    if (player.get_symbol() == 1 && number % 2 == 0){
        cout << "You must choose an ODD number!\n";
        return nullopt;
    }

    if (player.get_symbol() == 2 && number % 2 != 0){
        cout << "You must choose an EVEN number!\n";
        return nullopt;
    }
    return Move<int>(row, col, number);
}

// Display board
void NumericalUI::display_board_matrix(const vector<vector<int>>& matrix) const{
    cout << "\n       0     1     2\n";
    cout << "    -------------------\n";
    for (int i = 0; i < 3; i++){
        cout << " " << i << "  |";
        for (int j = 0; j < 3; j++){
            if (matrix[i][j] == -1){
                cout << "     |";
            }
            else {
                cout << "  " << matrix[i][j] << "  |";
            }
        }
        cout << "\n    -------------------\n";
    }
    cout << endl;
}