#pragma once
#include "BoardGame_Framework.h"

class NumericalTicTacToe : public bgf::Board<int> {
   public:
        NumericalTicTacToe();

        bool update_board(const bgf::Move<int>& move) override;

       bool is_win(const bgf::Player<int>& player) const override;

        bool is_draw(const bgf::Player<int>& player) const override;

        std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

          private:
           bool check(int a, int b, int c) const;
         };
         
class NumericalUI : public bgf::ConsoleUI<int> {
    public:
        NumericalUI();

        std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
        std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};