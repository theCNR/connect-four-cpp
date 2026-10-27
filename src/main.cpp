#include <iostream>
#include <limits>

#include "ConnectFourPlus.h"
#include "ConnectFourDiag.h"
#include "ConnectFourPlusUndo.h"

using namespace oophw4;

int main() {
    while (true) {
        int choice = 0;

        std::cout << "===== CONNECT FOUR =====\n";
        std::cout << "1 - ConnectFourPlus (Horizontal + Vertical)\n";
        std::cout << "2 - ConnectFourDiag (Diagonal Only)\n";
        std::cout << "3 - ConnectFourPlusUndo (Plus + Undo)\n";
        std::cout << "4 - Quit\n";
        std::cout << "Select game mode: ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof())
                break;
            std::cout << "Invalid choice. Enter a number from 1 to 4.\n";
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            continue;
        }

        if (choice == 1) {
            ConnectFourPlus game;
            game.playGame();
        }
        else if (choice == 2) {
            ConnectFourDiag game;
            game.playGame();
        }
        else if (choice == 3) {
            ConnectFourPlusUndo game;
            game.playGame();
        }
        else if (choice == 4) {
            std::cout << "Exiting...\n";
            break;
        }
        else {
            std::cout << "Invalid choice. Select 1, 2, 3, or 4.\n";
        }

        std::cout << "\n------------------------------\n\n";
    }

    return 0;
}