#include "BoardGame_Framework.h"
#include "Memory Tic-Tac-Toe.h"

#include <algorithm>
using namespace std;
using namespace bgf;

//Memory Board
MemoryBoard::MemoryBoard() : Board<char>(3, 3){
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
             board[i][j] = ' ';
        }
    }
}

// Update board
bool MemoryBoard::update_board(const Move<char>& move){
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != ' ')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    n_moves++;
    return true;
}

// Check winning lines
bool MemoryBoard::has_three(char symbol) const{
    // Rows
    for (int i = 0; i < 3; i++){
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
        return true;
    }
    // Columns
    for (int j = 0; j < 3; j++){
        if (board[0][j] == symbol && board[1][j] == symbol && board[2][j] == symbol)
        return true;
    }
    // Main diagonal
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
        return true;
    // Other diagonal
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
    return true;
    return false;
}

// Check win
bool MemoryBoard::is_win(const Player<char>& player) const{
    return has_three(player.get_symbol());
}

// Check draw
bool MemoryBoard::is_draw(const Player<char>& player) const{
    return n_moves == 9 && !has_three('X') && !has_three('O');
}

// Get valid moves
vector<Move<char>> MemoryBoard::get_valid_moves(char symbol) const{
    vector<Move<char>> moves;
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (board[i][j] == ' '){
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

// Clone board for AI
unique_ptr<Board<char>> MemoryBoard::clone() const{
    return make_unique<MemoryBoard>(*this);
}

// Hide all marks
vector<vector<char>> MemoryBoard::get_display_matrix() const{
    // Reveal the board when the game ends
    if (has_three('X') || has_three('O') || n_moves == 9)
        return board;
    // Hide X and O, but show a neutral marker
    vector<vector<char>> hiddenBoard(3, vector<char>(3, ' '));
    for (int r = 0; r < 3; r++){
        for (int c = 0; c < 3; c++){
            if (board[r][c] == 'X' || board[r][c] == 'O')
                hiddenBoard[r][c] = '*';
        }
    }
    return hiddenBoard;
}


//Smart Player
MemorySmartPlayer::MemorySmartPlayer(string name, char symbol) : Player<char>(name, symbol, PlayerType::AI){
}


int minimax(MemoryBoard& currentBoard, char aiSymbol, char currentSymbol, int depth, int alpha, int beta){
    char opponent = (aiSymbol == 'X') ? 'O' : 'X';
    if (currentBoard.has_three(aiSymbol))
    return 10 + depth;

    if (currentBoard.has_three(opponent))
    return -10 - depth;

    if (currentBoard.get_n_moves() == 9)
        return 0;
    vector<Move<char>> moves = currentBoard.get_valid_moves(currentSymbol);

    // AI maximizes score
    if (currentSymbol == aiSymbol){
        int bestScore = -10000;
        for (const auto& move : moves){
            MemoryBoard nextBoard = currentBoard;
            nextBoard.update_board(move);
            int score = minimax(nextBoard, aiSymbol, opponent, depth - 1, alpha, beta);
            bestScore = max(bestScore, score);
            alpha = max(alpha, bestScore);
            if (beta <= alpha)
                break;
        }
        return bestScore;
    }

// Opponent minimizes score
    else {
        int bestScore = 10000;
        for (const auto& move : moves){
            MemoryBoard nextBoard = currentBoard;
            nextBoard.update_board(move);
            int score = minimax(nextBoard, aiSymbol, aiSymbol, depth - 1, alpha, beta);
            bestScore = min(bestScore, score);
            beta = min(beta, bestScore);
            if (beta <= alpha)
            break;
        }
        return bestScore;
    }
}

// Choose best move
optional<Move<char>> MemorySmartPlayer::choose_move(){
    const Board<char>* baseBoard = get_board_ptr();
    if (!baseBoard)
    return nullopt;
    const MemoryBoard* memoryBoard = dynamic_cast<const MemoryBoard*>(baseBoard);

    if (!memoryBoard)
    return nullopt;
    vector<Move<char>> moves = memoryBoard->get_valid_moves(symbol);

    if (moves.empty())
    return nullopt;
    char opponent = (symbol == 'X') ? 'O' : 'X';
    int bestScore = -10000;
    optional<Move<char>> bestMove;

    for (const auto& move : moves){
        MemoryBoard nextBoard = *memoryBoard;
        nextBoard.update_board(move);
        int score = minimax( nextBoard, symbol, opponent, 8, -10000, 10000);

        if (score > bestScore){
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}


//Memory UI
MemoryUI::MemoryUI() : ConsoleUI<char>(3){
}

// Setup players
array<shared_ptr<Player<char>>, 2> MemoryUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    for (int i = 0; i < 2; i++){
        string name = prompt_player_name(i == 0 ? "Player X" : "Player O");
        PlayerType type = prompt_player_type(i == 0 ? "Player X" : "Player O");
        char symbol = (i == 0) ? 'X' : 'O';

        if (type == PlayerType::HUMAN){
            players[i] = make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }

        else if (type == PlayerType::RANDOM){
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }

        else{
            players[i] = make_shared<MemorySmartPlayer>(name, symbol);
        }
    }
    return players;
}

// Human move
optional<Move<char>> MemoryUI::get_human_move(const Player<char>& player){
    int row, col;
    cout << player.get_name() << " (" << player.get_symbol() << ")" << ", enter row and column: ";
    if (!(cin >> row >> col))
    return nullopt;
    return Move<char>(row, col, player.get_symbol());
}