#include "Tic-Tac-Toe(4x4).h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

// FourxFourBoard Implementation
FourxFourBoard::FourxFourBoard()
    : bgf::Board<char>(4, 4, ' ') {
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourxFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    int fx = move.get_from_x().value();
    int fy = move.get_from_y().value();
    int tx = move.get_x();
    int ty = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) {
        return false;
    }

    if (board[fx][fy] != s || board[tx][ty] != ' ') {
        return false;
    }

    if (std::abs(tx - fx) + std::abs(ty - fy) != 1) {
        return false;
    }

    board[fx][fy] = ' ';
    board[tx][ty] = s;
    n_moves++;
    return true;
}

bool FourxFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }

    int fx = move.get_from_x().value();
    int fy = move.get_from_y().value();
    int tx = move.get_x();
    int ty = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) {
        return false;
    }

    if (board[tx][ty] != s || board[fx][fy] != ' ') {
        return false;
    }

    board[tx][ty] = ' ';
    board[fx][fy] = s;
    n_moves--;
    return true;
}

// win & draw conditions
bool FourxFourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s) {
                return true;
            }
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s) {
                return true;
            }
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s) {
                return true;
            }
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 2; c < 4; ++c) {
            if (board[r][c] == s && board[r + 1][c - 1] == s && board[r + 2][c - 2] == s) {
                return true;
            }
        }
    }

    return false;
}

// Draw after 100 moves or if the opponent has no legal moves
bool FourxFourBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) {
        return false;
    }
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    return n_moves >= 100 || get_valid_moves(opp).empty();
}

std::unique_ptr<bgf::Board<char>> FourxFourBoard::clone() const {
    return std::make_unique<FourxFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourxFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dr[4] = { -1, 1, 0, 0 };
    const int dc[4] = { 0, 0, -1, 1 };

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == symbol) {
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];
                    if (in_bounds(nr, nc) && board[nr][nc] == ' ') {
                        moves.emplace_back(nr, nc, symbol, r, c);
                    }
                }
            }
        }
    }

    return moves;
}

// Smart AI
FourxFourAIPlayer::FourxFourAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourxFourAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FourxFourAIPlayer::evaluate(const bgf::Board<char>& sim_board) const {
    const auto& g = sim_board.get_board_matrix();
    char opp = opponent_symbol();
    int score = 0;

    auto score_line = [&](char a, char b, char c) {
        int my_cnt = (a == symbol) + (b == symbol) + (c == symbol);
        int opp_cnt = (a == opp) + (b == opp) + (c == opp);
        if (my_cnt == 2 && opp_cnt == 0) score += 10;
        if (opp_cnt == 2 && my_cnt == 0) score -= 10;
    };

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c <= 1; ++c) {
            score_line(g[r][c], g[r][c + 1], g[r][c + 2]);
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c < 4; ++c) {
            score_line(g[r][c], g[r + 1][c], g[r + 2][c]);
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            score_line(g[r][c], g[r + 1][c + 1], g[r + 2][c + 2]);
        }
    }

    for (int r = 0; r <= 1; ++r) {
        for (int c = 2; c < 4; ++c) {
            score_line(g[r][c], g[r + 1][c - 1], g[r + 2][c - 2]);
        }
    }

    for (int r = 1; r <= 2; ++r) {
        for (int c = 1; c <= 2; ++c) {
            if (g[r][c] == symbol) score += 2;
            else if (g[r][c] == opp) score -= 2;
        }
    }

    return score;
}

// Depth-limited Minimax with Alpha-Beta pruning
int FourxFourAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self("ai", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("opp", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self)) {
        return 100 - depth;
    }
    if (sim_board.is_win(opp)) {
        return depth - 100;
    }
    if (sim_board.is_draw(self) || sim_board.is_draw(opp)) {
        return 0;
    }
    if (depth >= MAX_DEPTH) {
        return evaluate(sim_board);
    }

    if (is_maximizing) {
        auto moves = sim_board.get_valid_moves(symbol);
        if (moves.empty()) {
            return 0;
        }
        int best = -10000;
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
        int best = 10000;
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

// Clone the board and pick the slide with the highest Minimax score
std::optional<bgf::Move<char>> FourxFourAIPlayer::choose_move() {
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

    int best_score = -10000;
    bgf::Move<char> best_move = moves[0];

    for (const auto& m : moves) {
        sim->update_board(m);
        int score = minimax(*sim, 1, -10000, 10000, false);
        sim->undo_move(m);
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}


// FourxFourUI
FourxFourUI::FourxFourUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourxFourUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourxFourAIPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> FourxFourUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, tx, ty;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from_x from_y to_x to_y (0 to 3): ";

    while (!(std::cin >> fx >> fy >> tx >> ty)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four numbers (from_x from_y to_x to_y): ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}