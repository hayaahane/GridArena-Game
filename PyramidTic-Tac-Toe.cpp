#include "PyramidTic-Tac-Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>

// PyramidBoard Implementation
PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, '#') {
    for (int r = 0; r < 3; ++r) {
        for (int c = 2 - r; c <= 2 + r; ++c) {
            board[r][c] = ' ';
        }
    }
}

bool PyramidBoard::is_valid_cell(int x, int y) const {
    return x >= 0 && x < 3 && y >= 2 - x && y <= 2 + x;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y) || board[x][y] == ' ') {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

// win & draw conditions
bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    auto line = [&](int r1, int c1, int r2, int c2, int r3, int c3) {
        return board[r1][c1] == s && board[r2][c2] == s && board[r3][c3] == s;
    };

    return line(0, 2, 1, 2, 2, 2) ||
           line(0, 2, 1, 1, 2, 0) ||
           line(0, 2, 1, 3, 2, 4) ||
           line(1, 1, 1, 2, 1, 3) ||
           line(2, 0, 2, 1, 2, 2) ||
           line(2, 1, 2, 2, 2, 3) ||
           line(2, 2, 2, 3, 2, 4);
}

// Draw when all 9 pyramid cells are filled with no winner
bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int r = 0; r < 3; ++r) {
        for (int c = 2 - r; c <= 2 + r; ++c) {
            if (board[r][c] == ' ') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }

    return moves;
}

// Smart AI
PyramidMinimaxPlayer::PyramidMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char PyramidMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

// Full-depth Minimax with Alpha-Beta pruning
int PyramidMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self("ai", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("opp", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self)) {
        return 10 - depth;
    }
    if (sim_board.is_win(opp)) {
        return depth - 10;
    }
    if (sim_board.is_draw(self)) {
        return 0;
    }

    if (is_maximizing) {
        auto moves = sim_board.get_valid_moves(symbol);
        if (moves.empty()) {
            return 0;
        }
        int best = -1000;
        for (const auto& m : moves) {
            sim_board.update_board(m);
            best = std::max(best, minimax(sim_board, depth + 1, alpha, beta, false));
            sim_board.undo_move(m);
            alpha = std::max(alpha, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    }
    else {
        auto moves = sim_board.get_valid_moves(opponent_symbol());
        if (moves.empty()) {
            return 0;
        }
        int best = 1000;
        for (const auto& m : moves) {
            sim_board.update_board(m);
            best = std::min(best, minimax(sim_board, depth + 1, alpha, beta, true));
            sim_board.undo_move(m);
            beta = std::min(beta, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    }
}

// Clone the board and pick the move with the highest Minimax score
std::optional<bgf::Move<char>> PyramidMinimaxPlayer::choose_move() {
    const bgf::Board<char>* b = get_board_ptr();
    if (!b) {
        return std::nullopt;
    }

    auto sim = b->clone();
    if (!sim) {
        return std::nullopt;
    }

    auto moves = sim->get_valid_moves(symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    int best_score = -1000;
    bgf::Move<char> best_move = moves[0];

    for (const auto& m : moves) {
        sim->update_board(m);
        int score = minimax(*sim, 1, -1000, 1000, false);
        sim->undo_move(m);
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

// PyramidUI
PyramidUI::PyramidUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<PyramidMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row (0-2) and column (0-4): ";

    while (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers (row col): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}