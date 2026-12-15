#include "DiamondTicTacToe.h"
#include <algorithm>
#include <cstdlib>

DiamondBoard::DiamondBoard() : bgf::Board<char>(7, 7, ' ') {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (!inside_diamond(i, j)) {
                board[i][j] = '#';
            }
        }
    }
}

bool DiamondBoard::inside_diamond(int x, int y) {
    return std::abs(x - 3) + std::abs(y - 3) <= 3;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

bool DiamondBoard::has_line(char symbol, int length, int dir) const {
    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            int count = 0;
            while (count < length) {
                int x = i + count * dx[dir];
                int y = j + count * dy[dir];
                if (!in_bounds(x, y) || board[x][y] != symbol) {
                    break;
                }
                count++;
            }
            if (count == length) {
                return true;
            }
        }
    }

    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int four = 0; four < 4; four++) {
        if (!has_line(s, 4, four)) {
            continue;
        }
        for (int three = 0; three < 4; three++) {
            if (three != four && has_line(s, 3, three)) {
                return true;
            }
        }
    }

    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int DiamondMinimaxPlayer::evaluate(const bgf::Board<char>& board, char me, char opponent) const {
    const int dx[4] = { 0, 1, 1, 1 };
    const int dy[4] = { 1, 0, 1, -1 };
    const int points[5] = { 0, 1, 4, 16, 40 };
    int score = 0;

    for (int length = 3; length <= 4; length++) {
        for (int i = 0; i < 7; i++) {
            for (int j = 0; j < 7; j++) {
                for (int dir = 0; dir < 4; dir++) {
                    int mine = 0, theirs = 0, k = 0;
                    for (; k < length; k++) {
                        int x = i + k * dx[dir];
                        int y = j + k * dy[dir];
                        if (!board.in_bounds(x, y) || !DiamondBoard::inside_diamond(x, y)) {
                            break;
                        }
                        char cell = board.get_cell(x, y);
                        if (cell == me) mine++;
                        if (cell == opponent) theirs++;
                    }
                    if (k < length) {
                        continue;
                    }
                    if (theirs == 0) score += points[mine];
                    if (mine == 0) score -= points[theirs];
                }
            }
        }
    }

    return score;
}

std::vector<bgf::Move<char>> DiamondMinimaxPlayer::ordered_moves(const bgf::Board<char>& board, char symbol) const {
    auto moves = board.get_valid_moves(symbol);

    auto distance = [](const bgf::Move<char>& m) {
        return std::abs(m.get_x() - 3) + std::abs(m.get_y() - 3);
    };
    std::stable_sort(moves.begin(), moves.end(),
        [&](const bgf::Move<char>& a, const bgf::Move<char>& b) { return distance(a) < distance(b); });

    return moves;
}

int DiamondMinimaxPlayer::score_move(bgf::Board<char>& board, const bgf::Move<char>& move, char opponent,
                                     int depth, int alpha, int beta) const {
    char me = move.get_symbol();
    bgf::Player<char> mover("", me, bgf::PlayerType::AI);

    board.update_board(move);

    int score;
    if (board.is_win(mover)) {
        score = WIN_SCORE + depth;
    }
    else if (board.is_draw(mover)) {
        score = 0;
    }
    else if (depth == 1) {
        score = evaluate(board, me, opponent);
    }
    else {
        score = -negamax(board, opponent, me, depth - 1, -beta, -alpha);
    }

    board.undo_move(move);
    return score;
}

int DiamondMinimaxPlayer::negamax(bgf::Board<char>& board, char me, char opponent,
                                  int depth, int alpha, int beta) const {
    int best = -2 * WIN_SCORE;

    for (const auto& move : ordered_moves(board, me)) {
        best = std::max(best, score_move(board, move, opponent, depth, alpha, beta));
        alpha = std::max(alpha, best);
        if (alpha >= beta) {
            break;
        }
    }

    return best;
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    if (!boardPtr) {
        return std::nullopt;
    }

    auto copy = boardPtr->clone();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    std::optional<bgf::Move<char>> best_move;
    int best = -2 * WIN_SCORE;

    for (const auto& move : ordered_moves(*copy, symbol)) {
        int score = score_move(*copy, move, opponent, MAX_DEPTH, best, 2 * WIN_SCORE);
        if (score > best) {
            best = score;
            best_move = move;
        }
    }

    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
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
                players[i] = std::make_shared<DiamondMinimaxPlayer>(name, symbols[i]);
                break;
            case bgf::PlayerType::HUMAN:
            default:
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
                break;
        }
    }

    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column (0-6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 6: ";
    }
   
    return bgf::Move<char>(x, y, player.get_symbol());
}