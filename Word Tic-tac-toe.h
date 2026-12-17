
#pragma once
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <set>
#include <string>
#include <vector>
#include "BoardGame_Framework.h"
 
class WordBoard : public bgf::Board<char> {
public:
    static constexpr char BLANK = '.';
 
    explicit WordBoard(const std::string& dictionary_path = "dic.txt");
    bool has_words() const { return !words.empty(); }
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool has_word() const;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
 
private:
    std::set<std::string> words;
};
 
class WordAIPlayer : public bgf::Player<char> {
public:
    WordAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;

private:
    int search(WordBoard& sim, int depth, int alpha, int beta) const;
    std::mt19937 rng{ std::random_device{}() };
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
