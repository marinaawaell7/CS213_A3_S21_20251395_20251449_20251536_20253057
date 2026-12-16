#pragma once

#include "BoardGame_Framework.h"
#include <iostream>
#include <vector>
#include <limits>
#include <memory>
#include <array>
#include <optional>
#include <string>
using namespace std;
class NumericalBoard : public bgf::Board<int> {
private:
    bool used[10];
    vector<int> moveHistory;
    bool has_sum_15() const;

public:
    NumericalBoard();
    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    unique_ptr<bgf::Board<int>> clone() const override;
    vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
    vector<vector<int>> get_display_matrix() const override;
};

class NumericalUI : public bgf::ConsoleUI<int>{
public:
    NumericalUI();
    array<shared_ptr<bgf::Player<int>>, 2> setup_players();
    optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
    void display_board_matrix(const vector<vector<int>>& matrix) const override;
};

class NumericalSmartPlayer : public bgf::Player<int>{
public:
    NumericalSmartPlayer(string name, int symbol);
    optional<bgf::Move<int>> choose_move() override;
};