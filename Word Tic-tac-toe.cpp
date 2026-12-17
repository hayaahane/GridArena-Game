#include "Word Tic-tac-toe.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
 

 
WordBoard::WordBoard(const std::string& dictionary_path) : bgf::Board<char>(3, 3, BLANK) {
    std::ifstream file(dictionary_path);
    std::string token;
    while (file >> token) {
        std::string word;
        for (unsigned char c : token)
            if (std::isalpha(c)) word += static_cast<char>(std::toupper(c));
        if (word.size() == 3) words.insert(word);
    }
}
 // Places a letter in the selected cell if the move is valid
bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char letter = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK || letter < 'A' || letter > 'Z') return false;
    board[x][y] = letter;
    ++n_moves;
    return true;
}
 
bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}
 
// Checks all rows, columns, and diagonals
bool WordBoard::has_word() const {
    auto check = [this](char a, char b, char c) {
        return words.count(std::string{ a, b, c }) > 0;
    };
    for (int i = 0; i < 3; ++i)
        if (check(board[i][0], board[i][1], board[i][2]) ||
            check(board[0][i], board[1][i], board[2][i]))
            return true;
    return check(board[0][0], board[1][1], board[2][2]) ||
           check(board[2][0], board[1][1], board[0][2]);
}
 

// A player wins when a valid dictionary word is formed.

bool WordBoard::is_win(const bgf::Player<char>&) const { return has_word(); }
 
bool WordBoard::is_draw(const bgf::Player<char>&) const { return n_moves == 9 && !has_word(); }
 
std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}
 

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == BLANK)
                for (char letter = 'A'; letter <= 'Z'; ++letter)
                    moves.emplace_back(i, j, letter);
    return moves;
}
 
// AI Player Implementation
WordAIPlayer::WordAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

int WordAIPlayer::search(WordBoard& sim, int depth, int alpha, int beta) const {
    if (depth == 0) return 0;
    for (const auto& move : sim.get_valid_moves(symbol)) {
        sim.update_board(move);
        int score = sim.has_word() ? 100 + depth : -search(sim, depth - 1, -beta, -alpha);
        sim.undo_move(move);
        if (score > alpha) alpha = score;
        if (alpha >= beta) break;
    }
    return alpha;
}

std::optional<bgf::Move<char>> WordAIPlayer::choose_move() {
    const auto* current = dynamic_cast<const WordBoard*>(this->get_board_ptr());
    if (!current) return std::nullopt;

    WordBoard sim = *current;
    auto moves = sim.get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;
    std::shuffle(moves.begin(), moves.end(), rng); 

    int empty = static_cast<int>(moves.size()) / 26;
    int depth = empty <= 4 ? empty : 3;

    std::optional<bgf::Move<char>> best;
    int best_score = -1000;
    for (const auto& move : moves) {
        sim.update_board(move);
        int score = sim.has_word() ? 100 + depth : -search(sim, depth - 1, -1000, -best_score);
        sim.undo_move(move);
        if (score > best_score) {
            best_score = score;
            best = move;
        }
    }
    return best;
}

// Console UI Implementation

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<WordAIPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    auto p1 = create("Player 1", '1');
    auto p2 = create("Player 2", '2');
    return { p1, p2 };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << ", enter x y letter (e.g. 0 2 A): ";
    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 ||
           !std::isalpha(static_cast<unsigned char>(letter))) {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers (0 to 2) and a letter: ";
    }
    return bgf::Move<char>(x, y, static_cast<char>(std::toupper(static_cast<unsigned char>(letter))));
}
