#include "MemoryTicTacToe.h"
#include <iostream>
#include <limits>


MemoryBoard::MemoryBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;

    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    return std::vector<std::vector<char>>(3, std::vector<char>(3, BLANK));
}

MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
MemoryConsoleUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        std::string label = std::string("Player ") + symbols[i];
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
                break;

            case bgf::PlayerType::AI:
                std::cout << "Smart AI is not available for this game. Using Random Computer instead.\n";
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
                break;

            case bgf::PlayerType::HUMAN:
            default:
                players[i] = std::make_shared<bgf::Player<char>>(
                    name, symbols[i], bgf::PlayerType::HUMAN
                );
                break;
        }
    }

    return players;
}


std::optional<bgf::Move<char>>
MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter x and y (0 to 2): ";
    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}