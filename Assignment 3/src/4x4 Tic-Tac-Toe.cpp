#include "BoardGame_Framework.h"
#include "4x4 Tic-Tac-Toe.h"

#include <iostream>
#include <cmath>
using namespace std;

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
    string nameO = prompt_player_name("Player O");

    players[0] = make_shared<bgf::Player<char>>(nameX, 'X', bgf::PlayerType::HUMAN);
    players[1] = make_shared<bgf::Player<char>>(nameO, 'O', bgf::PlayerType::HUMAN);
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