
#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <memory>
#include <array>
#include <optional>
#include <random>

class ObstaclesBoard : public bgf::Board<char> {

private:
    std::mt19937 rng;
    
    // Obstacles added after each player move
    std::vector<std::vector<std::pair<int, int>>> obstacleHistory;
    void add_random_obstacles(std::vector<std::pair<int, int>>& added);
    bool has_four(char symbol) const;

public:
    ObstaclesBoard();
    
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};

class ObstaclesUI : public bgf::ConsoleUI<char> {

public:
    ObstaclesUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};

class ObstaclesSmartPlayer : public bgf::Player<char>{
public:
    ObstaclesSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};