#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

int SUSBoard::count_sus(int x, int y) const {
    int count = 0;

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < 4; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];

        for (int k = -2; k <= 0; k++) {
            int x0 = x + k * dx;
            int y0 = y + k * dy;

            int x1 = x0 + dx;
            int y1 = y0 + dy;

            int x2 = x1 + dx;
            int y2 = y1 + dy;

            if (in_bounds(x0, y0) && in_bounds(x2, y2)) {
                if (board[x0][y0] == 'S' &&
                    board[x1][y1] == 'U' &&
                    board[x2][y2] == 'S') {
                    count++;
                }
            }
        }
    }

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) ||
        board[x][y] != BLANK ||
        (symbol != 'S' && symbol != 'U')) {
        return false;
    }

    board[x][y] = symbol;
    n_moves++;

    int points = count_sus(x, y);

    if (symbol == 'S')
        scoreS += points;
    else
        scoreU += points;

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    char symbol = board[x][y];
    int points = count_sus(x, y);

    if (symbol == 'S')
        scoreS -= points;
    else
        scoreU -= points;

    board[x][y] = BLANK;
    n_moves--;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    int mine = (player.get_symbol() == 'S') ? scoreS : scoreU;
    int other = (player.get_symbol() == 'S') ? scoreU : scoreS;
    return n_moves == 9 && mine > other;
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    int mine = (player.get_symbol() == 'S') ? scoreS : scoreU;
    int other = (player.get_symbol() == 'S') ? scoreU : scoreS;
    return n_moves == 9 && mine < other;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && scoreS == scoreU;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

SUSAIPlayer::SUSAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

int SUSAIPlayer::minimax(bgf::Board<char>& sim_board, bool is_maximizing) const {
    char opp_symbol = (symbol == 'S') ? 'U' : 'S';

    bgf::Player<char> me("me", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("opp", opp_symbol, bgf::PlayerType::HUMAN);

    if (sim_board.is_win(me)) return 1;
    if (sim_board.is_win(opp)) return -1;
    if (sim_board.is_draw(me)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opp_symbol)) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> SUSAIPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'S', 'U' };

    for (int i = 0; i < 2; i++) {
        std::string label = std::string("Player ") + symbols[i];
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
            break;

        case bgf::PlayerType::AI:
            players[i] = std::make_shared<SUSAIPlayer>(name, symbols[i]);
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
SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";
    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}