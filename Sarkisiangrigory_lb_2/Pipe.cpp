#include "Pipe.h"
#include "Utils.h"

int Pipe::nextId = 1; // Инициализация счетчика ID

Pipe::Pipe() : id(nextId++), mark(""), lenght(0), diam(0), sig(false) {}

void Pipe::input() {
    mark = getString("Enter mark: ");
    lenght = getNumber<double>("Enter lenght: ");
    diam = getNumber<double>("Enter diam: ");
    sig = getBool("Enter sig");

    logAction("Added Pipe ID: " + std::to_string(id) + ", Mark: " + mark);
}

void Pipe::print() const {
    std::cout << " [" << id << "] mark: " << mark
        << " | " << lenght << "km | " << diam << "mm | "
        << "repair " << sig << "\n";
}

void Pipe::save(std::ofstream& out) const {
    out << id << '\n' << mark << '\n' << lenght << '\n' << diam << '\n' << sig << '\n';
}

bool Pipe::load(std::ifstream& in) {
    if (!(in >> id)) return false;
    in.ignore();
    std::getline(in, mark);
    if (!(in >> lenght)) return false;
    if (!(in >> diam)) return false;
    if (!(in >> sig)) return false;
    in.ignore();

    if (id >= nextId) nextId = id + 1; // Обновляем счетчик, чтобы новые ID не совпали
    return true;
}

bool Pipe::matchesName(const std::string& query) const {
    return mark.find(query) != std::string::npos; // Поиск подстроки
}

bool Pipe::matchesRepair(bool state) const {
    return sig == state;
}