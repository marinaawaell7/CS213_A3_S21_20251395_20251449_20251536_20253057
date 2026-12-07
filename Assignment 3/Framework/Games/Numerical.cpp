#include <iostream>
#include <memory>
#include <array>

#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalUI.h"

using namespace std;

int main() {

// Create the game board.
shared_ptr<NumericalBoard> board =
    make_shared<NumericalBoard>();

// Create the user interface.
shared_ptr<NumericalUI> ui =
    make_shared<NumericalUI>();

// Set up the two players.
array<shared_ptr<bgf::Player<int>>, 2> players =
    ui->setup_players();

// Create the game engine.
bgf::GameEngine<int> game(
    board,
    players,
    ui
);

// Start the game.
game.run();

return 0;
}