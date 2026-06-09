#include "BullsAndCowsGame.h"
#include "Tester.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>

BullsAndCowsGame::BullsAndCowsGame() : gameActive(false) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void BullsAndCowsGame::generateSecretNumber() {
    secretNumber.clear();
    std::vector<int> digits;
    for (int i = 0; i <= 9; i++) digits.push_back(i);
    std::shuffle(digits.begin(), digits.end(), std::mt19937(std::random_device()()));
    if (digits[0] == 0) {
        for (int i = 1; i < 10; i++) {
            if (digits[i] != 0) {
                std::swap(digits[0], digits[i]);
                break;
            }
        }
    }
    for (int i = 0; i < 4; i++) secretNumber.push_back(digits[i]);
}

bool BullsAndCowsGame::isValidGuess(const std::string& guess) {
    if (guess.length() != 4) return false;
    bool used[10] = { false };
    for (char c : guess) {
        if (c < '0' || c > '9') return false;
        int d = c - '0';
        if (used[d]) return false;
        used[d] = true;
    }
    return true;
}

void BullsAndCowsGame::calculateBullsAndCows(const std::string& guess, int& bulls, int& cows) {
    bulls = cows = 0;
    for (int i = 0; i < 4; i++) {
        if (guess[i] - '0' == secretNumber[i]) bulls++;
        else {
            for (int j = 0; j < 4; j++) {
                if (guess[i] - '0' == secretNumber[j]) {
                    cows++;
                    break;
                }
            }
        }
    }
}

void BullsAndCowsGame::showHistory() {
    if (history.isEmpty()) {
        std::cout << "История попыток пуста.\n";
    } else {
        std::cout << "\n=== ИСТОРИЯ ПОПЫТОК ===\n";
        history.print();
        std::cout << "=======================\n";
    }
}

void BullsAndCowsGame::showMenu() {
    std::cout << "\n=== ИГРА КОРОВЫ И БЫКИ ===\n";
    std::cout << "1. Новая игра\n";
    std::cout << "2. Правила\n";
    std::cout << "3. Выход\n";
}

void BullsAndCowsGame::playGame() {
    generateSecretNumber();
    history.clear();
    gameActive = true;
    std::string input;
    int attempts = 0;

    std::cout << "\n=== НОВАЯ ИГРА ===\n";
    std::cout << "Компьютер загадал 4-значное число с уникальными цифрами.\n";
    std::cout << "Команды: history - показать историю, exit - выйти в меню\n";

    while (gameActive) {
        std::cout << "Ваше число: ";
        std::cin >> input;
        if (input == "exit") {
            std::cout << "Выход. Загаданное число: ";
            for (int d : secretNumber) std::cout << d;
            std::cout << std::endl;
            gameActive = false;
            break;
        }
        if (input == "history") {
            showHistory();
            continue;
        }
        if (!isValidGuess(input)) {
            std::cout << "Ошибка! Введите 4 уникальные цифры.\n";
            continue;
        }
        int bulls, cows;
        calculateBullsAndCows(input, bulls, cows);
        history.add(Attempt(input, bulls, cows));
        attempts++;
        std::cout << "Результат: Быки = " << bulls << ", Коровы = " << cows << std::endl;
        if (bulls == 4) {
            std::cout << "\nПОБЕДА! Вы угадали число! Загаданное число: ";
            for (int d : secretNumber) std::cout << d;
            std::cout << "\nКоличество попыток: " << attempts << std::endl;
            showHistory();
            gameActive = false;
        }
    }
}

void BullsAndCowsGame::start() {
    int choice;
    do {
        showMenu();
        choice = Tester::getInt("Выберите пункт: ");
        switch (choice) {
        case 1: playGame(); break;
        case 2:
            std::cout << "\n=== ПРАВИЛА ===\n";
            std::cout << "1. Компьютер загадывает 4-значное число с уникальными цифрами.\n";
            std::cout << "2. Бык - цифра угадана и стоит на правильной позиции.\n";
            std::cout << "3. Корова - цифра есть в числе, но не на своём месте.\n";
            std::cout << "4. Цель - угадать число.\n";
            std::cout << "5. Команды: history, exit.\n";
            break;
        case 3:
            break;
        default:
            std::cout << "Неверный выбор. Введите 1, 2 или 3.\n";
        }
    } while (choice != 3);
}