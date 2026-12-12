#include "BoardGame_Framework.h"
#include "FourByFourTTT.h"
#include "PyramidTTT.h"
#include "InfinityTTT.h"
#include "MemoryTTT.h"

int main() {
    int choice = 0;

    while (true) {
        std::cout << "\n=== Board Games Menu ===\n"
                  << "1. 4x4 Tic-Tac-Toe\n"
                  << "2. Pyramid Tic-Tac-Toe\n"
                  << "3. Infinity Tic-Tac-Toe\n"
                  << "4. Memory Tic-Tac-Toe\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        if (choice == 1) {
            auto board = std::make_shared<FourByFourBoard>();
            auto ui = std::make_shared<FourByFourUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> engine(board, players, ui);
            engine.run();
        }
        else if (choice == 2) {
            auto board = std::make_shared<PyramidBoard>();
            auto ui = std::make_shared<PyramidUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> engine(board, players, ui);
            engine.run();
        }
        else if (choice == 3) {
            auto board = std::make_shared<InfinityBoard>();
            auto ui = std::make_shared<InfinityUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> engine(board, players, ui);
            engine.run();
        }
        else if (choice == 4) {
            auto board = std::make_shared<bgf::MemoryTTT_Board>();
            auto ui = std::make_shared<bgf::MemoryTTT_UI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> engine(board, players, ui);
            engine.run();
        }
        else {
            std::cout << "Invalid choice.\n";
        }
    }

    return 0;
}