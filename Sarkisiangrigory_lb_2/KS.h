#pragma once
#include <string>
#include <fstream>
#include <iostream>

class KS {
public:
    int id;
    std::string name;
    int factories;
    int factinwork;
    std::string clas;

    static int nextId;

    KS();
    void input();
    void print() const;
    void save(std::ofstream& out) const;
    bool load(std::ifstream& in);

    // Процент незадействованных цехов
    double getIdlePercent() const;

    // Для поиска
    bool matchesName(const std::string& query) const;
    bool matchesIdlePercent(double minPercent) const;
};