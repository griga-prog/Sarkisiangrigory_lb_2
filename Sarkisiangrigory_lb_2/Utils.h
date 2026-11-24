#pragma once
#include <string>
#include <iostream>
#include <limits>
#include <fstream>

// Функция для записи в лог
void logAction(const std::string& action);

// Очистка потока ввода
void clearInput();

// Шаблонная функция для чисел (как в твоей прошлой лабе)
template <typename T>
T getNumber(const std::string& prompt) {
    T value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Error: enter a number, please.\n";
        clearInput();
    }
}

// Ввод строки
std::string getString(const std::string& prompt);

// Ввод 0 или 1 (для признака ремонта)
bool getBool(const std::string& prompt);