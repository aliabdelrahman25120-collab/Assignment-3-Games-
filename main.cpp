#include <iostream>
#include <limits>
#include <memory>

#include "BoardGame_Framework.h"
#include "NumericalGame.h"
#include "MemoryTTT.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "FourByFourTTT.h"
#include "PyramidTTT.h"
#include "InfinityTTT.h"
#include "DiamondTTT.h"
#include "FiveByFive_Game.h"
#include "MisereTTT.h"
#include "WordTicTacToe_Game.h"

template <typename T, typename BoardType, typename UIType>
void start_game()
{
    auto board = std::make_shared<BoardType>();
    auto ui = std::make_shared<UIType>();
    auto players = ui->setup_players();

    bgf::GameEngine<T> engine(board, players, ui);
    engine.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n========================================\n";
        std::cout << "      FCAI Board Game Arcade (CS213)    \n";
        std::cout << "========================================\n";
        std::cout << " 1. Numerical Tic-Tac-Toe\n";
        std::cout << " 2. Memory Tic-Tac-Toe\n";
        std::cout << " 3. SUS Game\n";
        std::cout << " 4. Four-in-a-Row\n";
        std::cout << " 5. 4x4 Tic-Tac-Toe\n";
        std::cout << " 6. Pyramid Tic-Tac-Toe\n";
        std::cout << " 7. Infinity Tic-Tac-Toe\n";
        std::cout << " 8. Diamond Tic-Tac-Toe\n";
        std::cout << " 9. 5x5 Tic-Tac-Toe\n";
        std::cout << "10. Misere Tic-Tac-Toe\n";
        std::cout << "11. Word Tic-Tac-Toe\n";
        std::cout << " 0. Exit\n";
        std::cout << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            start_game<int, NumericalBoard, NumericalConsoleUI>();
            break;
        case 2:
            start_game<char, bgf::MemoryTTT_Board, bgf::MemoryTTT_UI>();
            break;
        case 3:
            start_game<char, SUSBoard, SUSConsoleUI>();
            break;
        case 4:
            start_game<char, FourInARowBoard, FourInARowConsoleUI>();
            break;
        case 5:
            start_game<char, FourByFourBoard, FourByFourUI>();
            break;
        case 6:
            start_game<char, PyramidBoard, PyramidUI>();
            break;
        case 7:
            start_game<char, InfinityBoard, InfinityUI>();
            break;
        case 8:
            start_game<char, DiamondBoard, DiamondUI>();
            break;
        case 9:
            start_game<char, FiveByFiveBoard, FiveByFiveConsoleUI>();
            break;
        case 10:
            start_game<char, MisereBoard, MisereUI>();
            break;
        case 11:
            start_game<char, WordTicTacToeBoard, WordTicTacToeConsoleUI>();
            break;
        case 0:
            std::cout << "Goodbye!\n";
            return 0;
        default:
            std::cout << "Invalid choice. Please select between 0 and 11.\n";
            break;
        }
    }
}