#include <windows.h>
#include "BullsAndCowsGame.h"
#include <iostream>
#include <exception>

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try {
        BullsAndCowsGame game;
        game.start();
    }
    catch (...) {
        std::cerr << "Îøèáêà!" << std::endl;
        return 1;
    }

    return 0;
}