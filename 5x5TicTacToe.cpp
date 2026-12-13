#pragma once
#include "BoardGame_Framework.h"

class TicTacToe5x5 : public bgf::Board<char> {
public:
    bool update_board(const bgf::Move<char>& move) override;
    bool is_draw(const bgf::Player<char>&player) const override;
    bool makeMove(int row, int col) ;
    bool is_win(const bgf::Player<char>& player) const override;
    bool isBoardFull() ;
    TicTacToe5x5() : bgf::Board<char> (5, 5, ' ') {}
};

update_board(const bgf::Move<char>& move) override {
    if (!in_bounds(move.get_x(), move.get_y()) || board[move.get_x()][move.get_y()] != ' ') {
        return false; 
    }
    board[move.get_x()][move.get_y()] = move.get_symbol();
    n_moves++;
    return true;
};

is_win(const bgf::Player<char>& player) const override {
    char symbol = player.get_symbol();
    // Check rows
    for (int i = 0; i < 5; ++i) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol && board[i][3] == symbol && board[i][4] == symbol) {
            return true;
        }
    }
    // Check columns
    for (int j = 0; j < 5; ++j) {
        if (board[0][j] == symbol && board[1][j] == symbol && board[2][j] == symbol && board[3][j] == symbol && board[4][j] == symbol) {
            return true;
        }
    }
    // Check diagonals
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol && board[3][3] == symbol && board[4][4] == symbol) {
        return true;
    }
    if (board[0][4] == symbol && board[1][3] == symbol && board[2][2] == symbol && board[3][1] == symbol && board[4][0] == symbol) {
        return true;
    }
    return false;
};
