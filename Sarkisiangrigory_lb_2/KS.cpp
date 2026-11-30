#include "KS.h"
#include "Utils.h"

int KS::nextId = 1;

KS::KS() : id(nextId++), name(""), factories(0), factinwork(0), clas("") {}

void KS::input() {
    name = getString("Enter name: ");
    factories = getNumber<int>("Enter factories: ");
    factinwork = getNumber<int>("Enter factories in work: ");
    clas = getString("Enter class: ");

    logAction("Added KS ID: " + std::to_string(id) + ", Name: " + name);
}

void KS::print() const {
    std::cout << " [" << id << "] name: " << name
        << " | " << factories << " factories | " << factinwork << " in work | "
        << clas << " class | Idle: " << getIdlePercent() << "%\n";
}

void KS::save(std::ofstream& out) const {
    out << id << '\n' << name << '\n' << factories << '\n' << factinwork << '\n' << clas << '\n';
}

bool KS::load(std::ifstream& in) {
    if (!(in >> id)) return false;
    in.ignore();
    std::getline(in, name);
    if (!(in >> factories)) return false;
    if (!(in >> factinwork)) return false;
    in.ignore();
    std::getline(in, clas);

    if (id >= nextId) nextId = id + 1;
    return true;
}

double KS::getIdlePercent() const {
    if (factories == 0) return 0.0;
    return ((factories - factinwork) * 100.0) / factories;
}

bool KS::matchesName(const std::string& query) const {
    return name.find(query) != std::string::npos;
}

bool KS::matchesIdlePercent(double minPercent) const {
    return getIdlePercent() >= minPercent;
}

void KS::startWorkshop() {
    if (factinwork < factories) factinwork++;
}

void KS::stopWorkshop() {
    if (factinwork > 0) factinwork--;
}