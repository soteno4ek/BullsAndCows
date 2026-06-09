#pragma once
#include <string>
#include <vector>
#include "LinkedList.h"

class BullsAndCowsGame {
private:
    std::vector<int> secretNumber;
    LinkedList history;
    bool gameActive;

    void generateSecretNumber();
    bool isValidGuess(const std::string& guess);
    void calculateBullsAndCows(const std::string& guess, int& bulls, int& cows);
    void showHistory();

public:
    BullsAndCowsGame();
    void start();
    void showMenu();
    void playGame();
};