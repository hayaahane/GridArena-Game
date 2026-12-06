#include "NumericalTicTacToe.h"
#include <iostream>
#include <limits>

NumericalTicTacToe::NumericalTicTacToe() : bgf::Board<int>(3, 3, 0) {}

bool NumericalTicTacToe::update_board(const bgf::Move<int>& move) {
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



bool NumericalTicTacToe::is_win(const bgf::Player<int>& player) const {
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


bool NumericalTicTacToe::is_draw(const bgf::Player<int>& player) const {
    return n_moves >= 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalTicTacToe::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> valid_moves;
    bool is_odd = (symbol % 2 != 0);
    
    if ((n_moves % 2 == 0 && !is_odd) || (n_moves % 2 != 0 && is_odd)) {
        return valid_moves;
    }
    
    for (int num = is_odd ? 1 : 2; num <= 9; num += 2) {
        bool num_used = false;
        for (const auto& row : board) {
            for (const auto& cell : row) {
                if (cell == num) {
                    num_used = true;
                    break;
                }
            }
            if (num_used) break;
        }
        if (num_used) continue;
        
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == 0) {
                    valid_moves.emplace_back(i, j, num);
                }
            }
        }
    }
    
    return valid_moves;
}

bool NumericalTicTacToe::check(int a, int b, int c) const {
    return a != 0 && b != 0 && c != 0 && a + b + c == 15;
}

NumericalUI::NumericalUI()
: bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        
        switch (type) {
            case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
            case bgf::PlayerType::AI:
            std::cout << "Smart AI is not available for this game. Using Random Computer instead.\n";
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
    
    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    bool is_odd = (player.get_symbol() % 2 != 0);
    
    std::cout << "\n" << player.get_name()
    << (is_odd ? " (Odd: 1,3,5,7,9)" : " (Even: 2,4,6,8)")
    << ", enter x, y (0 to 2) and number: ";
    
    while (!(std::cin >> x >> y >> num)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter three numbers (x y number): ";
    }
    
    return bgf::Move<int>(x, y, num);
}