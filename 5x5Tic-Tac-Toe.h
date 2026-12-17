#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class FiveBoard : public bgf::Board<char> {
public:
    static constexpr char BLANK = '.';
    static constexpr int MAX_MOVES = 24;
    FiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    int evaluate(char me) const;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    int count_three_in_a_row(char symbol) const;
};


class FiveAIPlayer : public bgf::Player<char> {
public:
    FiveAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;

private:
    int search(FiveBoard& sim, char turn, int depth, int alpha, int beta) const;
};

class FiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
