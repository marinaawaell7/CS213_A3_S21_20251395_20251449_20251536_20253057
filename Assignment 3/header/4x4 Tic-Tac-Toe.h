#pragma once

#include "BoardGame_Framework.h"
#include <string>

class FourByFourTicTacToe_Board : public bgf::Board<char> {
public:
    FourByFourTicTacToe_Board();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool game_is_over(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

private:
    bool has_three(char symbol) const;
    bool has_valid_move(char symbol) const;
};

class FourByFourTicTacToe_UI : public bgf::ConsoleUI<char> {
public:
    FourByFourTicTacToe_UI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

class FourByFourTicTacToe_SmartPlayer : public bgf::Player<char> {
public:
    FourByFourTicTacToe_SmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};