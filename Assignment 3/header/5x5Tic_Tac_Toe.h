#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <string>
#include <vector>
#include <optional>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    int count_sequences(char symbol) const;

public:
    static constexpr char BLANK = '.';

    FiveByFiveBoard();

    bool update_board(
        const bgf::Move<char>& move) override;

    bool is_win(
        const bgf::Player<char>& player) const override;

    bool is_draw(
        const bgf::Player<char>& player) const override;

    bool undo_move(
        const bgf::Move<char>& move) override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>>
        get_valid_moves(char symbol) const override;
};


// Smart AI Player
class FiveByFiveAI : public bgf::Player<char> {
private:
    int evaluate_board(
        const bgf::Board<char>& board) const;

public:
    FiveByFiveAI(std::string name, char symbol);

    std::optional<bgf::Move<char>>
        choose_move() override;
};


// Game UI
class FiveByFiveUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(
            const bgf::Player<char>& player) override;
};

void play_5x5();