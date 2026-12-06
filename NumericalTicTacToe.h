#pragma once
#include "BoardGame_Framework.h"

class NumericalTicTacToe : public bgf::Board<int> {
   public:
        NumericalTicTacToe() : bgf::Board<int>(3, 3, 0) {}

        bool update_board(const bgf::Move<int>& move) override {
            if (!in_bounds(move.get_x(), move.get_y()) || board[move.get_x()][move.get_y()] != 0) {
                return false; 
            }
            if (move.get_symbol() < 1 || move.get_symbol() > 9) {
                return false; 
            }
          if (n_moves % 2 == 0) { 
               if (move.get_symbol() % 2 == 0) {
        return false;
              }
                   }
           else { 
              if (move.get_symbol() % 2 != 0) {
                       return false;
                       }
                   }
                   bool symbol_used = false;
                   for (const auto& row : board) {
                       for (const auto& cell : row) {
                           if (cell == move.get_symbol()) {
                               symbol_used = true;
                               break;
                           }
                       }
                       if (symbol_used) break;
                   }
                   if (symbol_used) {
                       return false;
                   }
            board[move.get_x()][move.get_y()] = move.get_symbol();
            n_moves++;
            return true;
        }

       bool is_win(const bgf::Player<int>& player) const override {
    if (
        check(board[0][0], board[0][1], board[0][2]) ||
        check(board[1][0], board[1][1], board[1][2]) ||
        check(board[2][0], board[2][1], board[2][2]) ||
        check(board[0][0], board[1][0], board[2][0]) ||
        check(board[0][1], board[1][1], board[2][1]) ||
        check(board[0][2], board[1][2], board[2][2]) ||
        check(board[0][0], board[1][1], board[2][2]) ||
        check(board[0][2], board[1][1], board[2][0])
    ) {
        return true;
    }

    return false;
}
        bool is_draw(const bgf::Player<int>& player) const override {
            return n_moves >= 9 && !is_win(player);
        }

        std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override {
            std::vector<bgf::Move<int>> valid_moves;
            bool symbol_used = false;
            for (const auto& row : board) {
                for (const auto& cell : row) {
                    if (cell == symbol) {
                        symbol_used = true;
                        break;
                    }
                }
                if (symbol_used) break;
            }
           if (symbol_used) {
                 return valid_moves;
                             }
             if ((n_moves % 2 == 0 && symbol % 2 == 0) || (n_moves % 2 != 0 && symbol % 2 != 0)) {
                    return valid_moves;  }             
            for (int i = 0; i < rows; ++i) {
                for (int j = 0; j < columns; ++j) {
                    if (board[i][j] == 0) { 
                        valid_moves.emplace_back(i, j, symbol);
                    }
                    
                }
            }
            return valid_moves;
        }
          private:
           bool check(int a, int b, int c) const {
              return a != 0 && b != 0 && c != 0 && a + b + c == 15;
               }
         };
