#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical Tic Tac Toe.h"
#include "Obstacles Tic Tac Toe.h"
#include "5x5Tic_Tac_Toe.h"
#include "word_tictactoe.h"
#include "Misere Tic Tac Toe.h"
#include "Diamond Tic-Tac-Toe.h"
#include "SUS_game.h"
#include "four-in-a-row.h"
#include "4x4 Tic-Tac-Toe.h"
#include "Pyramid Tic-Tac-Toe.h"
#include "Memory Tic-Tac-Toe.h"
#include <iostream>
#include <memory>
#include <limits>
using namespace std;

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical(){
    auto ui = std::make_shared<NumericalUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players,ui);
    game.run();
}

void play_obstacles() {
    auto ui = std::make_shared<ObstaclesUI>();
    auto board = std::make_shared<ObstaclesBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<MisereUI>();
    auto board = std::make_shared<MisereBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<DiamondUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {

    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}


void play_four() {
    auto ui = std::make_shared<FourConsoleUI>();
    auto board = std::make_shared<FourBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_4x4_tic_tac_toe() {
    auto ui = std::make_shared<FourByFourTicTacToe_UI>();
    auto board = std::make_shared<FourByFourTicTacToe_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid(){
    auto ui = std::make_shared<PyramidUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_memory(){
    auto ui = std::make_shared<MemoryUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Numerical Tic-Tac-Toe\n"
            << "3. Obstacles Tic-Tac-Toe\n"
            << "4. 5x5 Tic-Tac-Toe\n"
            << "5. Word Tic-Tac-Toe\n"
            << "6. Misere Tic-Tac-Toe\n"
            << "7. Diamond Tic-Tac-Toe\n"
            << "8. SUS\n"
            << "9. Four-in-a-Row\n"
            << "10. 4x4 Tic-Tac-Toe\n"
            << "11. Pyramid Tic-Tac-Toe\n"
            << "12. Memory Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;

        case 2:
            play_numerical();
            break;

        case 3:
            play_obstacles();
            break;

        case 4:
            play_5x5();
            break;

        case 5:
            play_word_tic_tac_toe();
            break;

        case 6:
            play_misere();
            break;

        case 7:
            play_diamond();
            break;

        case 8:
            play_sus();
            break;

        case 9:
            play_four();
            break;

        case 10:
            play_4x4_tic_tac_toe();
            break;

        case 11:
            play_pyramid();
            break;

        case 12:
            play_memory();
            break;

        default:    
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
