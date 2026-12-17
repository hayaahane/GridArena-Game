#include "BoardGame_Framework.h"
#include "NumericalTicTacToe.h"
#include "InfinityTicTacToe.h"
#include "MemoryTicTacToe.h"
#include "SUS.h"
#include "FourInARow.h"
#include "MisereTicTacToe.h"
#include "DiamondTicTacToe.h"
#include "Tic-Tac-Toe(5x5).h"
#include "Word Tic-tac-toe.h"
#include "Tic-Tac-Toe(4x4).h"
#include "PyramidTic-Tac-Toe.h"


void play_numerical() {
    auto ui = std::make_shared<NumericalUI>();
    auto board = std::make_shared<NumericalTicTacToe>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity_xo() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}



void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_five() {
    auto ui = std::make_shared<FiveConsoleUI>();
    auto board = std::make_shared<FiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    std::cout << "X: " << board->count_three_in_a_row('X')
              << "   O: " << board->count_three_in_a_row('O') << '\n';
}


void play_word() {
    auto board = std::make_shared<WordBoard>("dic.txt");
    if (!board->has_words()) {
        std::cout << "Could not load words from dic.txt\n";
        return;
    }
    auto ui = std::make_shared<WordConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_four_by_four() {
    auto ui = std::make_shared<FourxFourUI>();
    auto board = std::make_shared<FourxFourBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}


int main() {
    while (true) {
        std::cout << "\n==============================\n"
                  << "  GridArena Board Games Menu\n"
                  << "==============================\n"
                  << "1. Numerical Tic-Tac-Toe (3x3)\n"
                  << "2. Infinity Tic-Tac-Toe (3x3)\n"
                  << "3. Memory Tic-Tac-Toe (3x3)\n"
                  << "4. SUS Game\n"
                  << "5. Four in a Row\n"
                  << "6. Misere Tic-Tac-Toe (3x3)\n"
                  << "7. Diamond Tic-Tac-Toe\n"
                  << "8. Tic-Tac-Toe(5x5)\n"
                  << "9. Word Tic-tac-toe\n"
                  << "10. Tic-Tac-Toe(4x4)\n"
                  << "11. Pyramid Tic-Tac-Toe\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_numerical();
            break;
        case 2:
            play_infinity_xo();
            break;
        case 3:
            play_memory();
            break;
        case 4:
            play_sus();
            break;
        case 5:
            play_four_in_a_row();
            break;
        case 6:
            play_misere();
            break;
        case 7:
            play_diamond();
            break;
        case 8:
            play_five();
            break;
        case 9:
            play_word();
            break;
        case 10:
            play_four_by_four();
            break;
        case 11:
            play_pyramid();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
