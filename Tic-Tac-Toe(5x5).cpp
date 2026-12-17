#include "Tic-Tac-Toe(5x5).h"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <utility>

char opponent_of(char symbol) {
    return (symbol == 'X') ? 'O' : 'X';
}


bool FiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (n_moves >= MAX_MOVES || !in_bounds(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}
// Every window of 3 cells counts, so 4 in a row = 2 and 5 in a row = 3
int FiveBoard::count_three_in_a_row(char symbol) const {
    int count = 0;

    // Check rows
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol) {
                ++count;
            }
        }
    }

    // Check columns
    for (int j = 0; j < 5; ++j) {
        for (int i = 0; i <= 2; ++i) {
            if (board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol) {
                ++count;
            }
        }
    }

    // Check diagonals
    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol) {
                ++count;
            }
            if (board[i][j + 2] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j] == symbol) {
                ++count;
            }
        }
    }

    return count;
}

// win & lose conditions
bool FiveBoard::is_win(const bgf::Player<char>& player) const {
const char s = player.get_symbol();
return n_moves >= MAX_MOVES && count_three_in_a_row(s) > count_three_in_a_row(opponent_of(s));
}

bool FiveBoard::is_lose(const bgf::Player<char>& player) const {
 const char s = player.get_symbol();
return n_moves >= MAX_MOVES && count_three_in_a_row(s) < count_three_in_a_row(opponent_of(s));
}

bool FiveBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= MAX_MOVES && count_three_in_a_row(player.get_symbol()) == count_three_in_a_row(opponent_of(player.get_symbol()));
}
 
bool FiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

 std::unique_ptr<bgf::Board<char>> FiveBoard::clone() const {
    return std::make_unique<FiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
          if (n_moves >= MAX_MOVES) return moves;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            
            }
        }
    }
    return moves;
}


int FiveBoard::evaluate(char me) const {
    const int dx[] = {0, 1, 1, 1}, dy[] = {1, 0, 1, -1};
    const int weight[] = {0, 1, 10, 100};
    int score = 0;
    for (int x = 0; x < rows; ++x)
        for (int y = 0; y < columns; ++y)
            for (int d = 0; d < 4; ++d) {
                if (!in_bounds(x + 2 * dx[d], y + 2 * dy[d])) continue;
                int mine = 0, theirs = 0;
                for (int k = 0; k < 3; ++k) {
                    char c = board[x + k * dx[d]][y + k * dy[d]];
                    if (c == me) ++mine;
                    else if (c != BLANK) ++theirs;
                }
                if (!theirs) score += weight[mine];
                if (!mine) score -= weight[theirs];
            }
    return score;
}

// AI Player Implementation

FiveAIPlayer::FiveAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}


int FiveAIPlayer::search(FiveBoard& sim, char turn, int depth, int alpha, int beta) const {
    if (depth == 0 || sim.get_n_moves() >= FiveBoard::MAX_MOVES) return sim.evaluate(turn);
    for (const auto& move : sim.get_valid_moves(turn)) {
        sim.update_board(move);
        int score = -search(sim, opponent_of(turn), depth - 1, -beta, -alpha);
        sim.undo_move(move);
        if (score > alpha) alpha = score;
        if (alpha >= beta) break;
    }
    return alpha;
}

std::optional<bgf::Move<char>> FiveAIPlayer::choose_move() {
    const auto* current = dynamic_cast<const FiveBoard*>(this->get_board_ptr());
    if (!current) return std::nullopt;

    FiveBoard sim = *current;
    int left = FiveBoard::MAX_MOVES - sim.get_n_moves();
    int depth = left <= 8 ? left : 4;

    std::optional<bgf::Move<char>> best;
    int best_score = -1000000;
    for (const auto& move : sim.get_valid_moves(symbol)) {
        sim.update_board(move);
        int score = -search(sim, opponent_of(symbol), depth - 1, -1000000, -best_score);
        sim.undo_move(move);
        if (score > best_score) {
            best_score = score;
            best = move;
        }
    }
    return best;
}

// Console UI Implementation

FiveConsoleUI::FiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveConsoleUI::setup_players() {
    auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<FiveAIPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    auto p1 = create("Player X", 'X');
    auto p2 = create("Player O", 'O');
    return {p1, p2};
}

std::optional<bgf::Move<char>> FiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4): ";
    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
