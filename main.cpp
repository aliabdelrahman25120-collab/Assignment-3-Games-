#include <iostream>
#include <limits>
#include <memory>
#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "NumericalGame.h"
#include "MemoryGame.h"

// Template helper to launch any board game using bgf::GameEngine<T>
template <typename T, typename BoardType, typename UIType>
void start_game() {
    auto board = std::make_shared<BoardType>();
    auto ui = std::make_shared<UIType>();
    auto players = ui->setup_players();

    bgf::GameEngine<T> engine(board, players, ui);
    engine.run();
}

int main() {
    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "      FCAI Board Game Arcade (CS213)    \n";
        std::cout << "========================================\n";
        std::cout << "1. Classic X-O (3x3)\n";
        std::cout << "2. Numerical Tic-Tac-Toe\n";
        std::cout << "3. Memory Tic-Tac-Toe\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                start_game<char, XOBoard, XOConsoleUI>();
                break;
            case 2:
                start_game<int, NumericalBoard, NumericalConsoleUI>();
                break;
            case 3:
                start_game<char, bgf::MemoryTTT_Board, bgf::MemoryTTT_UI>();
                break;
            case 0:
                std::cout << "Goodbye!\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please select 0, 1, 2, or 3.\n";
                break;
        }
    }
}