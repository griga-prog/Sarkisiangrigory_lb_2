#include "Utils.h"

void logAction(const std::string& action) {
    std::ofstream log("log.txt", std::ios::app); // Открываем в режиме добавления
    if (log.is_open()) {
        log << action << "\n";
    }
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string getString(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            return value;
        }
        std::cout << "Error: empty input.\n";
        clearInput();
    }
}

bool getBool(const std::string& prompt) {
    while (true) {
        int value = getNumber<int>(prompt + " (0 - not repair, 1 - repair): ");
        if (value == 0 || value == 1) return value == 1;
        std::cout << "Error: only 0 or 1 allowed.\n";
    }
}   