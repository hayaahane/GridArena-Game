#include "FourInARow.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

int FourInARowBoard::lowest_empty_row(int col) const {
    for (int row = 5; row >= 0; row--) {
        if (board[row][col] == BLANK) {
            return row;
        }
    }
    return -1;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();

    if (col < 0 || col > 6) {
        return false;
    }

    int row = lowest_empty_row(col);
    if (row == -1) {
        return false;
    }

    board[row][col] = move.get_symbol();
    n_moves++;
    return true;
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();

    if (col < 0 || col > 6) {
        return false;
    }

    for (int row = 0; row < 6; row++) {
        if (board[row][col] != BLANK) {
            board[row][col] = BLANK;
            n_moves--;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] == s && board[r][c + 1] == s &&
                board[r][c + 2] == s && board[r][c + 3] == s) {
                return true;
            }
        }
    }

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 7; c++) {
            if (board[r][c] == s && board[r + 1][c] == s &&
                board[r + 2][c] == s && board[r + 3][c] == s) {
                return true;
            }
        }
    }

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] == s && board[r + 1][c + 1] == s &&
                board[r + 2][c + 2] == s && board[r + 3][c + 3] == s) {
                return true;
            }
        }
    }

    for (int r = 0; r < 3; r++) {
        for (int c = 3; c < 7; c++) {
            if (board[r][c] == s && board[r + 1][c - 1] == s &&
                board[r + 2][c - 2] == s && board[r + 3][c - 3] == s) {
                return true;
            }
        }
    }

    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int col = 0; col < 7; col++) {
        int row = lowest_empty_row(col);
        if (row != -1) {
            moves.emplace_back(row, col, symbol);
        }
    }
    return moves;
}

FourInARowAIPlayer::FourInARowAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

int FourInARowAIPlayer::evaluate(const bgf::Board<char>& board) const {
    char opp_symbol = (symbol == 'X') ? 'O' : 'X';
    const auto& g = board.get_board_matrix();
    int score = 0;

    for (int r = 0; r < 6; r++) {
        if (g[r][3] == symbol) score += 3;
        else if (g[r][3] == opp_symbol) score -= 3;
    }

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 7; c++) {
            for (int i = 0; i < 4; i++) {
                int dx = directions[i][0];
                int dy = directions[i][1];

                if (!board.in_bounds(r + 3 * dx, c + 3 * dy)) {
                    continue;
                }

                int mine = 0, theirs = 0;
                for (int k = 0; k < 4; k++) {
                    char cell = g[r + k * dx][c + k * dy];
                    if (cell == symbol) mine++;
                    else if (cell == opp_symbol) theirs++;
                }

                if (mine > 0 && theirs > 0) continue;

                if (mine == 3) score += 5;
                else if (mine == 2) score += 2;

                if (theirs == 3) score -= 4;
                else if (theirs == 2) score -= 1;
            }
        }
    }

    return score;
}

int FourInARowAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    char opp_symbol = (symbol == 'X') ? 'O' : 'X';

    bgf::Player<char> me("me", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("opp", opp_symbol, bgf::PlayerType::HUMAN);

    if (sim_board.is_win(me)) return 100000 + depth;
    if (sim_board.is_win(opp)) return -100000 - depth;
    if (sim_board.is_draw(me)) return 0;
    if (depth == 0) return evaluate(sim_board);

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth - 1, alpha, beta, false));
            sim_board.undo_move(move);

            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opp_symbol)) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth - 1, alpha, beta, true));
            sim_board.undo_move(move);

            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> FourInARowAIPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;

    std::sort(candidates.begin(), candidates.end(),
        [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
            return std::abs(a.get_y() - 3) < std::abs(b.get_y() - 3);
        });

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, MAX_DEPTH - 1,
            std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowConsoleUI::setup_players() {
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
            players[i] = std::make_shared<FourInARowAIPlayer>(name, symbols[i]);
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
FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter column (0 to 6): ";
    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number between 0 and 6: ";
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}