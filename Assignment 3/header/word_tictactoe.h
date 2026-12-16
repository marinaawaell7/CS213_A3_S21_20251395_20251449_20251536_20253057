#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <set>
#include <string>
#include <vector>
#include <optional>

class WordTicTacToeBoard : public bgf::Board<char> {

private:
    std::set<std::string> valid_words;

    bool load_dictionary(const std::string& filename);
    bool has_valid_word() const;

    std::string get_line_word(
        int row, int col, int dr, int dc) const;

public:
    static constexpr char BLANK = '.';

    explicit WordTicTacToeBoard(
        const std::string& dictionary_file = "dic.txt");

    bool dictionary_loaded() const;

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


class WordTicTacToeAI : public bgf::Player<char> {

public:
    WordTicTacToeAI(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


class WordTicTacToeRandomPlayer : public bgf::Player<char> {

public:
    WordTicTacToeRandomPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


class WordTicTacToeUI : public bgf::ConsoleUI<char> {

public:
    WordTicTacToeUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(
            const bgf::Player<char>& player) override;
};


void play_word_tic_tac_toe();