#include "BoardGame_Framework.h"
#include "Obstacles Tic Tac Toe.h"

#include <iostream>
#include <algorithm>
#include <limits>

using namespace std;
using namespace bgf;


// Obstacles Board
ObstaclesBoard::ObstaclesBoard() : Board<char>(6, 6, '.'), rng(random_device{}()) {
}

// Add two random obstacles
void ObstaclesBoard::add_random_obstacles(vector<pair<int, int>>& added) {
    vector<pair<int, int>> emptyCells;
    for (int r = 0; r < 6; r++){
        for (int c = 0; c < 6; c++){
            if (board[r][c] == '.'){
                emptyCells.push_back({r, c});
            }
        }
    }
    shuffle(emptyCells.begin(), emptyCells.end(), rng);
    int count = min(2, (int)emptyCells.size());
    for (int i = 0; i < count; i++){
        int r = emptyCells[i].first;
        int c = emptyCells[i].second;
        board[r][c] = '#';
        added.push_back({r, c});
    }
}

// Update board
bool ObstaclesBoard::update_board(const Move<char>& move){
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

    // Add obstacles after every two moves
    if (n_moves % 2 == 0){
        add_random_obstacles(added);
    }
    obstacleHistory.push_back(added);
    return true;
}

// Undo last move
bool ObstaclesBoard::undo_move(const Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x, y))
    return false;

    if (board[x][y] != symbol)
    return false;

    if (obstacleHistory.empty())
    return false;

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
bool ObstaclesBoard::has_four(char symbol) const{
    const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    for (int r = 0; r < 6; r++){
        for (int c = 0; c < 6; c++){
            if (board[r][c] != symbol)
            continue;

            for (int d = 0; d < 4; d++){
                int count = 1;
                int dr = directions[d][0];
                int dc = directions[d][1];
                for (int k = 1; k < 4; k++){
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

// Check winner
bool ObstaclesBoard::is_win(const Player<char>& player) const{
    return has_four(player.get_symbol());
}

// Check draw
bool ObstaclesBoard::is_draw(const Player<char>& player) const{
    if (has_four('X') || has_four('O'))
    return false;

    for (int r = 0; r < 6; r++){
        for (int c = 0; c < 6; c++){
            if (board[r][c] == '.')
            return false;
        }
    }
    return true;
}

// Clone board
unique_ptr<Board<char>> ObstaclesBoard::clone() const{
    return make_unique<ObstaclesBoard>(*this);
}

// Get valid moves
vector<Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const{
    vector<Move<char>> moves;
    if (symbol != 'X' && symbol != 'O')
    return moves;

    for (int r = 0; r < 6; r++){
        for (int c = 0; c < 6; c++){
            if (board[r][c] == '.'){
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

// Display board
vector<vector<char>> ObstaclesBoard::get_display_matrix() const{
    return board;
}

// Smart AI
ObstaclesSmartPlayer::ObstaclesSmartPlayer(string name, char symbol) : Player<char>(name, symbol, PlayerType::AI) {
}

// Evaluate board
int evaluate_board(const ObstaclesBoard& currentBoard, char aiSymbol){
    char opponent = (aiSymbol == 'X') ? 'O' : 'X';
    vector<vector<char>> matrix = currentBoard.get_display_matrix();
    int score = 0;
    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int r = 0; r < 6; r++){
        for (int c = 0; c < 6; c++){
            for (int d = 0; d < 4; d++){
                int dr = directions[d][0];
                int dc = directions[d][1];
                int aiCount = 0;
                int opponentCount = 0;
                bool blocked = false;
                for (int k = 0; k < 4; k++){
                    int nr = r + k * dr;
                    int nc = c + k * dc;
                    if (nr < 0 || nr >= 6 || nc < 0 || nc >= 6){
                        blocked = true;
                        break;
                    }

                    if (matrix[nr][nc] == '#'){
                        blocked = true;
                        break;
                    }

                    if (matrix[nr][nc] == aiSymbol)
                    aiCount++;

                    else if (matrix[nr][nc] == opponent)
                    opponentCount++;
                }

                if (blocked)
                continue;

                if (aiCount > 0 && opponentCount > 0)
                continue;

                if (aiCount > 0)
                score += aiCount * aiCount * 10;

                if (opponentCount > 0)
                score -= opponentCount * opponentCount * 12;
            }
        }
    }
    return score;
}

// Minimax with Alpha-Beta Pruning
int minimax(ObstaclesBoard& currentBoard, char aiSymbol, char currentSymbol, int depth, int alpha, int beta) {
    char opponent = (aiSymbol == 'X') ? 'O' : 'X';
    Player<char> aiPlayer("AI", aiSymbol, PlayerType::AI);
    Player<char> opponentPlayer("Opponent", opponent, PlayerType::HUMAN);
    if (currentBoard.is_win(aiPlayer))
    return 100000 + depth;

    if (currentBoard.is_win(opponentPlayer))
    return -100000 - depth;

    if (currentBoard.is_draw(aiPlayer))
     return 0;

    if (depth == 0)
    return evaluate_board(currentBoard, aiSymbol);
    vector<Move<char>> moves = currentBoard.get_valid_moves(currentSymbol);

    if (moves.empty())
    return evaluate_board(currentBoard, aiSymbol);
    char nextSymbol = (currentSymbol == 'X') ? 'O' : 'X';

    // Maximizing
    if (currentSymbol == aiSymbol){
        int bestScore = -1000000;
        for (const auto& move : moves){
            ObstaclesBoard nextBoard = currentBoard;
            nextBoard.update_board(move);
            int score = minimax(nextBoard, aiSymbol, nextSymbol, depth - 1, alpha, beta);
            bestScore = max(bestScore, score);
            alpha = max(alpha, bestScore);
            if (beta <= alpha)
            break;
        }
        return bestScore;
    }

    // Minimizing
    else {
        int bestScore = 1000000;
        for (const auto& move : moves){
            ObstaclesBoard nextBoard = currentBoard;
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
optional<Move<char>> ObstaclesSmartPlayer::choose_move(){
    const Board<char>* baseBoard = get_board_ptr();
    if (!baseBoard)
    return nullopt;
    const ObstaclesBoard* obstaclesBoard = dynamic_cast<const ObstaclesBoard*>(baseBoard);

    if (!obstaclesBoard)
    return nullopt;
    vector<Move<char>> moves = obstaclesBoard->get_valid_moves(symbol);

    if (moves.empty())
    return nullopt;
    char opponent = (symbol == 'X') ? 'O' : 'X';
    int bestScore = -1000000;
    optional<Move<char>> bestMove;

    for (const auto& move : moves){
        ObstaclesBoard nextBoard = *obstaclesBoard;
        nextBoard.update_board(move);
        int score = minimax(nextBoard, symbol, opponent, 3, -1000000, 1000000);

        if (score > bestScore){
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}


// Obstacles UI
ObstaclesUI::ObstaclesUI() : ConsoleUI<char>(3) {
}

// Setup players
array<shared_ptr<Player<char>>, 2> ObstaclesUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;

    for (int i = 0; i < 2; i++){
        string name = prompt_player_name(i == 0 ? "Player 1 (X)" : "Player 2 (O)");
        PlayerType type = prompt_player_type(name);
        char symbol = (i == 0) ? 'X' : 'O';

        if (type == PlayerType::HUMAN){
            players[i] = make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }

        else if (type == PlayerType::RANDOM){
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }

        else{
            players[i] = make_shared<ObstaclesSmartPlayer>(name, symbol);
        }
    }
    return players;
}

// Get human move
optional<Move<char>>ObstaclesUI::get_human_move(const Player<char>& player){
    int row, col;

    while (true){
        cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")" << ", enter row and column (0-5): ";
        if (!(cin >> row >> col)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (row < 0 || row >= 6 || col < 0 || col >= 6){
            cout << "Position must be between 0 and 5.\n";
            continue;
        }
        const auto* board = player.get_board_ptr();

        if (board->get_cell(row, col) != '.'){
            cout << "This cell is occupied. Choose another cell.\n";
            continue;
        }
        return Move<char>(row, col, player.get_symbol());
    }
}

// Display board
void ObstaclesUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    cout << "\n";
    cout << "     0   1   2   3   4   5\n";
    cout << "   -------------------------\n";

    for (int r = 0; r < 6; r++){
        cout << r << "  |";

        for (int c = 0; c < 6; c++){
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