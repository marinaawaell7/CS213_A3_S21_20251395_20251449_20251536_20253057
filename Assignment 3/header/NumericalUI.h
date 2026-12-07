#pragma once

#include "BoardGame_Framework.h"
#include <iostream>
#include <limits>
#include <memory>
#include <array>

class NumericalUI : public bgf::ConsoleUI<int> {
public:
NumericalUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2>
setup_players() override {

    std::cout << "\n=== Numerical Tic-Tac-Toe ===\n";

    std::string name1, name2;

    std::cout << "Enter Player 1 name (Odd numbers): ";
    std::getline(std::cin >> std::ws, name1);

    std::cout << "Enter Player 2 name (Even numbers): ";
    std::getline(std::cin >> std::ws, name2);

    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;

    players[0] = std::make_shared<bgf::Player<int>>(
        name1, 1, bgf::PlayerType::HUMAN
    );

    players[1] = std::make_shared<bgf::Player<int>>(
        name2, 2, bgf::PlayerType::HUMAN
    );

    return players;
}

std::optional<bgf::Move<int>>
get_human_move(const bgf::Player<int>& player) override {

    int row, col, number;

    std::cout << "\n" << player.get_name() << "'s turn.\n";

    if (player.get_symbol() == 1) {
        std::cout << "Available numbers: 1 3 5 7 9\n";
    }
    else {
        std::cout << "Available numbers: 2 4 6 8\n";
    }

    std::cout << "Enter row (0-2): ";
    if (!(std::cin >> row)) {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
        return std::nullopt;
    }

    std::cout << "Enter column (0-2): ";
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
        return std::nullopt;
    }

    std::cout << "Enter number: ";
    if (!(std::cin >> number)) {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
        return std::nullopt;
    }

    // Check that the number belongs to the current player.
    if (player.get_symbol() == 1 && number % 2 == 0) {
        std::cout << "You must choose an ODD number!\n";
        return std::nullopt;
    }

    if (player.get_symbol() == 2 && number % 2 != 0) {
        std::cout << "You must choose an EVEN number!\n";
        return std::nullopt;
    }

    return bgf::Move<int>(row, col, number);
}

void display_board_matrix(
    const std::vector<std::vector<int>>& matrix
) const override {

    std::cout << "\n       0     1     2\n";
    std::cout << "    -------------------\n";

    for (int i = 0; i < 3; i++) {
        std::cout << " " << i << "  |";

        for (int j = 0; j < 3; j++) {

            if (matrix[i][j] == -1)
                std::cout << "     |";
            else
                std::cout << "  " << matrix[i][j] << "  |";
        }

        std::cout << "\n    -------------------\n";
    }

    std::cout << std::endl;
}
};