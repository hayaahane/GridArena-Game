#include "MisereTicTacToe.h"
#include <algorithm>

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) {
            return true;
        }
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) {
            return true;
        }
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) {
        return true;
    }
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
        return true;
    }

    return false;
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

MisereMinimaxPlayer::MisereMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int MisereMinimaxPlayer::score_move(bgf::Board<char>& board, const bgf::Move<char>& move, char opponent) const {
    char me = move.get_symbol();
    bgf::Player<char> mover("", me, bgf::PlayerType::AI);

    board.update_board(move);

    int score;
    if (board.is_lose(mover)) {
        score = -(10 - board.get_n_moves());
    }
    else if (board.is_draw(mover)) {
        score = 0;
    }
    else {
        score = -negamax(board, opponent, me);
    }

    board.undo_move(move);
    return score;
}

int MisereMinimaxPlayer::negamax(bgf::Board<char>& board, char me, char opponent) const {
    int best = -100;

    for (const auto& move : board.get_valid_moves(me)) {
        best = std::max(best, score_move(board, move, opponent));
    }

    return best;
}

std::optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move() {
    if (!boardPtr) {
        return std::nullopt;
    }

    auto copy = boardPtr->clone();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    std::optional<bgf::Move<char>> best_move;
    int best = -100;

    for (const auto& move : copy->get_valid_moves(symbol)) {
        int score = score_move(*copy, move, opponent);
        if (score > best) {
            best = score;
            best_move = move;
        }
    }

    return best_move;
}

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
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
                players[i] = std::make_shared<MisereMinimaxPlayer>(name, symbols[i]);
                break;
            case bgf::PlayerType::HUMAN:
            default:
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
                break;
        }
    }

    return players;
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column (0-2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }
     

    return bgf::Move<char>(x, y, player.get_symbol());
}