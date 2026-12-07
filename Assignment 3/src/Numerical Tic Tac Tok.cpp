#include <iostream>
#include <memory>
#include <array>

#include "BoardGame_Framework.h"
#include "Numerical Tic Tac Tok.h"

NumericalBoard::NumericalBoard(): bgf::Board<int>(3, 3, 0) {
        for (int i = 0; i < 10; ++i) {
            used[i] = false;
        }
}

bool NumericalBoard::has_sum_15() const {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0 && board[i][0] + board[i][1] + board[i][2] == 15) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] != 0 && board[1][j] != 0 && board[2][j] != 0 && board[0][j] + board[1][j] + board[2][j] == 15) {
            return true;
        }
    }

    // first diagonal
    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 && board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }

    // second diagonal
    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 && board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }
    return false;
}
// update board 
bool NumericalBoard::update_board(const bgf::Move<int>& move) {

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

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {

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
//only undo the older move
    if (moveHistory.back() != number)
        return false;

    board[row][col] = 0;
    used[number] = false;
    moveHistory.pop_back();
    --n_moves;  
    return true;
}

// check the winner
bool NumericalBoard::is_win(
    const bgf::Player<int>& player
) const {

    if (moveHistory.empty())
        return false;

    if (!has_sum_15())
        return false;

    int lastNumber = moveHistory.back();

    return lastNumber % 2 == player.get_symbol() % 2;
}

//check draw
bool NumericalBoard::is_draw(
    const bgf::Player<int>& player
) const {

    return n_moves == 9 && !has_sum_15();
}

//clone the board
unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {

    return make_unique<NumericalBoard>(*this);
}

// Get valid moves
vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    vector<bgf::Move<int>> moves;
    if (symbol != 1 && symbol != 2)
        return moves;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] != 0)
                continue;
                for (int number = 1; number <= 9; number++) {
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

//display the board
vector<vector<int>> NumericalBoard::get_display_matrix() const {
    vector<vector<int>> display = board;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (display[i][j] == 0) {
                display[i][j] = -1;
            }
        }
    }

    return display;
}

NumericalUI::NumericalUI(): bgf::ConsoleUI<int>(3) {
}

//setup players
array<shared_ptr<bgf::Player<int>>, 2>
NumericalUI::setup_players() {
    cout << "\n=== Numerical Tic-Tac-Toe ===\n";

    string name1, name2;
    cout << "Enter Player 1 name (Odd numbers): ";
    getline(cin >> ws, name1);
    cout << "Enter Player 2 name (Even numbers): ";
    getline(cin >> ws, name2);
    
    array<shared_ptr<bgf::Player<int>>, 2> players;
    players[0] = make_shared<bgf::Player<int>>(name1, 1, bgf::PlayerType::HUMAN);

    players[1] = make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);

    return players;
}

//get human move
optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player) {
    
    int row, col, number;
    cout << "\n" << player.get_name() << "'s turn.\n";
    if (player.get_symbol() == 1) {
         cout << "Available numbers: 1 3 5 7 9\n";
    }

    else {
        cout << "Available numbers: 2 4 6 8\n";
    }
    cout << "Enter row (0-2): ";

    if (!(cin >> row)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    cout << "Enter column (0-2): ";

    if (!(cin >> col)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    cout << "Enter number: ";

    if (!(cin >> number)) {

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return nullopt;
    }
    
    //check coordinates
    if (row < 0 || row > 2 || col < 0 || col > 2) {
        cout << "Invalid position!\n";
        return nullopt;
    }
    
    //check number range
    if (number < 1 || number > 9) {
    cout << "Number must be between 1 and 9!\n";
    return nullopt;
    }
    
    //check player number ownership
    if (player.get_symbol() == 1 && number % 2 == 0) {
    cout << "You must choose an ODD number!\n";
    return nullopt;
    }
    
    if (player.get_symbol() == 2 && number % 2 != 0) {
    cout << "You must choose an EVEN number!\n";
    return nullopt;
    }
    return bgf::Move<int>(row, col, number);
}

//display the board
void NumericalUI::display_board_matrix(const vector<vector<int>>& matrix) const {
    cout << "\n       0     1     2\n";
    cout << "    -------------------\n";
    for (int i = 0; i < 3; i++) {
        cout << " " << i << "  |";
        for (int j = 0; j < 3; j++) {
            if (matrix[i][j] == -1) {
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


