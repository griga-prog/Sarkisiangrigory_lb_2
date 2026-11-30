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

    double getIdlePercent() const;
    bool matchesName(const std::string& query) const;
    bool matchesIdlePercent(double minPercent) const;

    // Новые методы для управления (понадобятся для пакетного редактирования)
    void startWorkshop();
    void stopWorkshop();
};