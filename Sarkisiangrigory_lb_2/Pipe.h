#pragma once
#include <string>
#include <fstream>
#include <iostream>

class Pipe {
public:
    int id;
    std::string mark;
    double lenght;
    double diam;
    bool sig;

    static int nextId; // Статическая переменная для уникальных ID

    Pipe();
    void input();
    void print() const;
    void save(std::ofstream& out) const;
    bool load(std::ifstream& in);

    // Для поиска по фильтру
    bool matchesName(const std::string& query) const;
    bool matchesRepair(bool state) const;
};