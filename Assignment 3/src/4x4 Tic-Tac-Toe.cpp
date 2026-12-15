#include "BoardGame_Framework.h"
#include "4x4 Tic-Tac-Toe.h"

#include <iostream>
#include <cmath>
#include <algorithm>
#include <limits>

using namespace std;

namespace {
    char get_opponent(char symbol) {
        return (symbol == 'X') ? 'O' : 'X';
    }

    // Evaluate the board for the AI player
    int evaluate_board(const bgf::Board<char>& board, char aiSymbol) {
        int score = 0;
        char opponent = get_opponent(aiSymbol);
        const auto& matrix = board.get_board_matrix();

        int directions[4][2] = {
            {0, 1},   // Horizontal
            {1, 0},   // Vertical
            {1, 1},   // Main diagonal
            {1, -1}   // Other diagonal
        };
        
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                for (int d = 0; d < 4; d++) {
                    int dx = directions[d][0];
                    int dy = directions[d][1];
                    int endX = i + 2 * dx;
                    int endY = j + 2 * dy;
                    if (!board.in_bounds(endX, endY))
                        continue;
                        int aiCount = 0;
                        int opponentCount = 0;

                    for (int k = 0; k < 3; k++) {
                        char cell = matrix[i + k * dx][j + k * dy];

                        if (cell == aiSymbol)
                            aiCount++;

                        else if (cell == opponent)
                            opponentCount++;
                    }
                    // Reward AI opportunities
                    if (opponentCount == 0) {
                        if (aiCount == 3)
                            score += 100;
                        else if (aiCount == 2)
                            score += 10;
                        else if (aiCount == 1)
                            score += 2;
                    }

                    // Penalize opponent opportunities
                    if (aiCount == 0) {
                        if (opponentCount == 3)
                            score -= 100;
                        else if (opponentCount == 2)
                            score -= 10;
                        else if (opponentCount == 1)
                            score -= 2;
                    }
                }
            }
        }
        return score;
    }


    // Minimax with Alpha-Beta Pruning
    int minimax(const bgf::Board<char>& board, char currentSymbol, char lastSymbol, char aiSymbol, int depth, int alpha, int beta){

        // Check if the previous move caused a win
        if (lastSymbol != ' ') {
            bgf::Player<char> lastPlayer("Last Player", lastSymbol, bgf::PlayerType::HUMAN);
            if (board.is_win(lastPlayer)){
                if (lastSymbol == aiSymbol)
                    return 1000 + depth;
                else
                    return -1000 - depth;
            }
        }

        // Get all legal moves
        vector<bgf::Move<char>> moves = board.get_valid_moves(currentSymbol);

        if (moves.empty())
            return 0;

        // Stop searching at the depth limit
        if (depth == 0)
            return evaluate_board(board, aiSymbol);
        bool maximizing = (currentSymbol == aiSymbol);
        int bestScore;
        if (maximizing)
            bestScore = numeric_limits<int>::min();
        else
            bestScore = numeric_limits<int>::max();
        for (const auto& move : moves) {

            // Create a copy of the board
            unique_ptr<bgf::Board<char>> newBoard = board.clone();
            if (!newBoard)
                continue;

            // Apply the move to the copied board
            if (!newBoard->update_board(move))
                continue;

            char nextSymbol = get_opponent(currentSymbol);
            int score = minimax( *newBoard, nextSymbol, currentSymbol, aiSymbol, depth - 1, alpha, beta);


            if (maximizing){
                bestScore = max(bestScore, score);
                alpha = max(alpha, bestScore);
            }

            else{
                bestScore = min(bestScore, score);
                beta = min(beta, bestScore);
            }

            // Alpha-Beta Pruning
            if (beta <= alpha)
                break;
        }
        return bestScore;
    }
}


FourByFourTicTacToe_Board::FourByFourTicTacToe_Board(): Board(4, 4, ' '){
    for (auto& row : board){
        for (auto& cell : row){
            cell = ' ';
        }
    }
    board[0][0] = 'X';
    board[0][1] = 'O';
    board[0][2] = 'X';
    board[0][3] = 'O';

    board[3][0] = 'O';
    board[3][1] = 'X';
    board[3][2] = 'O';
    board[3][3] = 'X';
}

// Update board
bool FourByFourTicTacToe_Board::update_board(const bgf::Move<char>& move){
    if (!move.has_origin())
    return false;

    int newX = move.get_x();
    int newY = move.get_y();
    int oldX = move.get_from_x().value();
    int oldY = move.get_from_y().value();
    char symbol = move.get_symbol();

    if (!in_bounds(oldX, oldY) || !in_bounds(newX, newY))
        return false;

    if (board[oldX][oldY] != symbol)
        return false;

    if (board[newX][newY] != ' ')
        return false;

    int dx = abs(newX - oldX);
    int dy = abs(newY - oldY);

    // Piece can move only one cell horizontally or vertically
    if (dx + dy != 1)
        return false;

    board[oldX][oldY] = ' ';
    board[newX][newY] = symbol;
    n_moves++;
    return true;
}

// Check three consecutive symbols
bool FourByFourTicTacToe_Board::has_three(char symbol) const{
    for (int i = 0; i < 4; i++){
        for (int j = 0; j < 2; j++){
            if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol)
                return true;

            if (board[j][i] == symbol && board[j + 1][i] == symbol && board[j + 2][i] == symbol)
                return true;
        }
    }

    for (int i = 0; i < 2; i++){
        for (int j = 0; j < 2; j++){
            if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol)
                return true;

            if (board[i][j + 2] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j] == symbol)
                return true;
        }
    }
    return false;
}

// Check win
bool FourByFourTicTacToe_Board::is_win(const bgf::Player<char>& player) const{
    return has_three(player.get_symbol());
}

// Check valid moves
bool FourByFourTicTacToe_Board::has_valid_move(char symbol) const{
    int dx[] = { -1, 1, 0, 0 };
    int dy[] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] == symbol) {
                for (int k = 0; k < 4; k++) {
                    int newX = i + dx[k];
                    int newY = j + dy[k];
                    
                    if (in_bounds(newX, newY) &&
                        board[newX][newY] == ' ')
                        return true;
                }
            }
        }
    }
    return false;
}

// Get All Valid Moves

std::vector<bgf::Move<char>>FourByFourTicTacToe_Board::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    int dx[] = { -1, 1, 0, 0 };
    int dy[] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++){
        for (int j = 0; j < 4; j++){
            if (board[i][j] == symbol){
                for (int k = 0; k < 4; k++){
                    int newX = i + dx[k];
                    int newY = j + dy[k];

                    if (in_bounds(newX, newY) && board[newX][newY] == ' '){
                        moves.push_back(bgf::Move<char>( newX, newY, symbol, i,j)
                        );
                    }
                }
            }
        }
    }
    return moves;
}

// Clone Board
unique_ptr<bgf::Board<char>> FourByFourTicTacToe_Board::clone() const{
    auto newBoard = make_unique<FourByFourTicTacToe_Board>();
    newBoard->board = board;
    newBoard->n_moves = n_moves;
    return newBoard;
}

// Check draw
bool FourByFourTicTacToe_Board::is_draw(const bgf::Player<char>& player) const{
    char opponent =(player.get_symbol() == 'X') ? 'O' : 'X';
    return !has_valid_move(opponent);
}

// Game over
bool FourByFourTicTacToe_Board::game_is_over(const bgf::Player<char>& player) const{
    return is_win(player) || is_draw(player);
}


FourByFourTicTacToe_UI::FourByFourTicTacToe_UI(): ConsoleUI<char>(3){
}

// Setup players
array<shared_ptr<bgf::Player<char>>, 2> FourByFourTicTacToe_UI::setup_players(){
    array<shared_ptr<bgf::Player<char>>, 2> players;
    string nameX = prompt_player_name("Player X");
    bgf::PlayerType typeX = prompt_player_type("Player X");
    string nameO = prompt_player_name("Player O");
    bgf::PlayerType typeO = prompt_player_type("Player O");

    // Player X
    if (typeX == bgf::PlayerType::HUMAN){
        players[0] = make_shared<bgf::Player<char>>(nameX, 'X', bgf::PlayerType::HUMAN);
    }

    else if (typeX == bgf::PlayerType::RANDOM){
        players[0] = make_shared<bgf::RandomPlayer<char>>(nameX, 'X');
    }

    else {
        players[0] = make_shared<FourByFourTicTacToe_SmartPlayer>(nameX, 'X');
    }

    // Player O
    if (typeO == bgf::PlayerType::HUMAN){
        players[1] = make_shared<bgf::Player<char>>(nameO, 'O', bgf::PlayerType::HUMAN);
    }

    else if (typeO == bgf::PlayerType::RANDOM) {
        players[1] = make_shared<bgf::RandomPlayer<char>>(nameO, 'O');
    }

    else{
        players[1] = make_shared<FourByFourTicTacToe_SmartPlayer>(nameO, 'O');
    }
    return players;
}

// Get human move
optional<bgf::Move<char>> FourByFourTicTacToe_UI::get_human_move(const bgf::Player<char>& player){
    int oldX, oldY;
    int newX, newY;
    cout << "\nPlayer " << player.get_symbol() << endl;
    cout << "Enter your piece coordinates (row column): ";
    cin >> oldX >> oldY;
    cout << "Enter destination coordinates (row column): ";
    cin >> newX >> newY;
    return bgf::Move<char>(newX, newY, player.get_symbol(), oldX, oldY);
}

// Smart AI Player
FourByFourTicTacToe_SmartPlayer::FourByFourTicTacToe_SmartPlayer(string name, char symbol) : Player<char>(name, symbol, bgf::PlayerType::AI){
}

// Choose Smart AI Move
optional<bgf::Move<char>> FourByFourTicTacToe_SmartPlayer::choose_move() {
    const bgf::Board<char>* currentBoard = get_board_ptr();
    if (!currentBoard)
        return nullopt;
    vector<bgf::Move<char>> moves = currentBoard->get_valid_moves(get_symbol());

    if (moves.empty())
        return nullopt;
    int bestScore = numeric_limits<int>::min();
    optional<bgf::Move<char>> bestMove;

    for (const auto& move : moves){
        unique_ptr<bgf::Board<char>> newBoard = currentBoard->clone();

        if (!newBoard)
            continue;

        if (!newBoard->update_board(move))
            continue;
        int score = minimax(
            *newBoard,
            get_opponent(get_symbol()),
            get_symbol(),
            get_symbol(),
            3,
            numeric_limits<int>::min(),
            numeric_limits<int>::max()
        );

        if (score > bestScore){
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}