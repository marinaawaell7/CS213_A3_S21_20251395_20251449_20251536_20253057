#include "BoardGame_Framework.h"
#include "Pyramid Tic-Tac-Toe.h"

using namespace std;
using namespace bgf;

// Winning lines in the pyramid
const int winningLines[7][3][2]={
    // Middle horizontal
    {{1,1}, {1,2}, {1,3}},

    // Base horizontal
    {{2,0}, {2,1}, {2,2}},
    {{2,1}, {2,2}, {2,3}},
    {{2,2}, {2,3}, {2,4}},

    // Vertical
    {{0,2}, {1,2}, {2,2}},

    // Diagonals
    {{0,2}, {1,1}, {2,0}},
    {{0,2}, {1,3}, {2,4}}
};

// Pyramid Board
PyramidBoard::PyramidBoard() : Board<char>(3, 5){

    // Make all cells obstacles
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            board[i][j] = '#';
        }
    }

    // Empty valid cells
    board[0][2] = '.';
    board[1][1] = '.';
    board[1][2] = '.';
    board[1][3] = '.';

    for (int j = 0; j < 5; j++)
    board[2][j] = '.';
}

bool PyramidBoard::has_three(char symbol) const{
    for (int i = 0; i < 7; i++){
        bool match = true;
        for (int j = 0; j < 3; j++){
            int r = winningLines[i][j][0];
            int c = winningLines[i][j][1];
            if (board[r][c] != symbol){
                match = false;
                break;
            }
        }
        if (match)
        return true;
    }
    return false;
}

bool PyramidBoard::update_board(const Move<char>& move){
    int r = move.get_x();
    int c = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(r, c))
    return false;

    // Check whether the cell belongs to the pyramid
    if (board[r][c] == ' ')
        return false;
    if (board[r][c] != '.')
        return false;
    if (symbol != 'X' && symbol != 'O')
        return false;
    board[r][c] = symbol;
    n_moves++;
    return true;
}


bool PyramidBoard::is_win(const Player<char>& player) const{
    return has_three(player.get_symbol());
}

bool PyramidBoard::is_draw(const Player<char>& player) const{
    return n_moves == 9 && !has_three('X') && !has_three('O');
}

vector<Move<char>> PyramidBoard::get_valid_moves(char symbol) const{
    vector<Move<char>> moves;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] == '.') {
                moves.push_back(Move<char>(r, c, symbol));
            }
        }
    }
    return moves;
}

unique_ptr<Board<char>> PyramidBoard::clone() const{
    return make_unique<PyramidBoard>(*this);
}


//Smart AI Player
PyramidSmartPlayer::PyramidSmartPlayer(string name, char symbol) : Player<char>(name, symbol, PlayerType::AI){
}

// Minimax with Alpha-Beta Pruning
int minimax(PyramidBoard& currentBoard,char aiSymbol,char currentSymbol,int depth,int alpha,int beta
) {
    char opponent = (aiSymbol == 'X') ? 'O' : 'X';
    if (currentBoard.has_three(aiSymbol))
    return 10 + depth;

    if (currentBoard.has_three(opponent))
    return -10 - depth;

    if (currentBoard.is_draw(Player<char>("temp", 'X', PlayerType::HUMAN)))
    return 0;
    vector<Move<char>> moves = currentBoard.get_valid_moves(currentSymbol);

    if (currentSymbol == aiSymbol){
        int bestScore = -10000;
        for (const auto& move : moves){
            PyramidBoard nextBoard = currentBoard;
            nextBoard.update_board(move);
            int score = minimax(nextBoard,aiSymbol,opponent,depth - 1,alpha,beta);
            bestScore = max(bestScore, score);
            alpha = max(alpha, bestScore);
            if (beta <= alpha)
            break;
        }
        return bestScore;
    }

    else{
        int bestScore = 10000;
        for (const auto& move : moves){
            PyramidBoard nextBoard = currentBoard;
            nextBoard.update_board(move);
            int score = minimax(nextBoard,aiSymbol,aiSymbol,depth - 1,alpha,beta);
            bestScore = min(bestScore, score);
            beta = min(beta, bestScore);
            if (beta <= alpha)
            break;
        }
        return bestScore;
    }
}

optional<Move<char>> PyramidSmartPlayer::choose_move(){
    const Board<char>* baseBoard = get_board_ptr();
    if (!baseBoard)
    return nullopt;

    const PyramidBoard* pyramid = dynamic_cast<const PyramidBoard*>(baseBoard);

    if (!pyramid)
    return nullopt;
    vector<Move<char>> moves = pyramid->get_valid_moves(symbol);

    if (moves.empty())
    return nullopt;
    char opponent = (symbol == 'X') ? 'O' : 'X';
    int bestScore = -10000;
    optional<Move<char>> bestMove;

    for (const auto& move : moves){
        PyramidBoard nextBoard = *pyramid;
        nextBoard.update_board(move);
        int score = minimax(nextBoard,symbol,opponent,8,-10000,10000);

        if (score > bestScore){
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}

//Pyramid UI
PyramidUI::PyramidUI() : ConsoleUI<char>(3){
}
array<shared_ptr<Player<char>>, 2> PyramidUI::setup_players(){
    array<shared_ptr<Player<char>>, 2> players;
    for (int i = 0; i < 2; i++){
        string name = prompt_player_name(i == 0 ? "Player X" : "Player O");
        PlayerType type = prompt_player_type(i == 0 ? "Player X" : "Player O");
        char symbol = (i == 0) ? 'X' : 'O';

        if (type == PlayerType::HUMAN){
            players[i] = make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }

        else if (type == PlayerType::RANDOM) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbol);
        }

        else {
            players[i] = make_shared<PyramidSmartPlayer>(name, symbol);
        }
    }
    return players;
}

optional<Move<char>>PyramidUI::get_human_move(const Player<char>& player){
    int row, col;
    cout << player.get_name() << " (" << player.get_symbol() << ")" << ", enter row and column: ";

    if (!(cin >> row >> col))
    return nullopt;
    return Move<char>(row, col, player.get_symbol());
}