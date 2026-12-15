
#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    int scoreS = 0;
    int scoreU = 0;

    // Count all SUS sequences currently on the board
    int count_sus() const;

public:
    SUSBoard();
 
    // Smart AI 
    std::unique_ptr<bgf::Board<char>> clone() const override;

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const;
};

class SUSSmartAI : public bgf::Player<char> {
public:
    SUSSmartAI(const std::string& name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
