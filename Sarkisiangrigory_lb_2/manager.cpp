#include "Manager.h"
#include "Utils.h"
#include <iostream>
#include <sstream>
#include <algorithm>

// Вспомогательная функция для выбора: применить ко всем найденным или к конкретным?
// Вынесена отдельно, чтобы не дублировать код для труб и КС.
std::vector<int> selectTargets(const std::vector<int>& foundIds) {
    std::vector<int> targetIds;
    int mode = getNumber<int>("Apply to: 1 - All found, 2 - Specific IDs: ");

    if (mode == 1) {
        targetIds = foundIds;
    }
    else if (mode == 2) {
        std::string idsStr = getString("Enter IDs separated by space (e.g. 1 3 5): ");
        std::stringstream ss(idsStr);
        int id;
        while (ss >> id) {
            // Проверяем, что этот ID был в результатах поиска
            if (std::find(foundIds.begin(), foundIds.end(), id) != foundIds.end()) {
                targetIds.push_back(id);
            }
        }
    }
    return targetIds;
}

void addPipe(std::map<int, Pipe>& pipes) {
    Pipe p;
    p.input();
    pipes.emplace(p.id, p);
    std::cout << "Pipe added (ID " << p.id << ")\n";
}

void addKS(std::map<int, KS>& stations) {
    KS k;
    k.input();
    stations.emplace(k.id, k);
    std::cout << "KS added (ID " << k.id << ")\n";
}

void viewAll(const std::map<int, Pipe>& pipes, const std::map<int, KS>& stations) {
    if (pipes.empty() && stations.empty()) {
        std::cout << "Nothing added yet.\n";
        return;
    }
    std::cout << "\n--- PIPES ---\n";
    if (pipes.empty()) std::cout << "No pipes.\n";
    for (const auto& pair : pipes) pair.second.print();

    std::cout << "\n--- STATIONS ---\n";
    if (stations.empty()) std::cout << "No stations.\n";
    for (const auto& pair : stations) pair.second.print();
}

// ==================== ПАКЕТНОЕ РЕДАКТИРОВАНИЕ ТРУБ ====================
void batchEditPipes(std::map<int, Pipe>& pipes) {
    if (pipes.empty()) {
        std::cout << "No pipes to edit.\n";
        return;
    }

    int filter = getNumber<int>("Filter: 1 - by name, 2 - by repair status: ");
    std::vector<int> foundIds;

    if (filter == 1) {
        std::string query = getString("Enter name part: ");
        for (const auto& pair : pipes) {
            if (pair.second.matchesName(query)) foundIds.push_back(pair.first);
        }
    }
    else if (filter == 2) {
        bool state = getBool("Search state: ");
        for (const auto& pair : pipes) {
            if (pair.second.matchesRepair(state)) foundIds.push_back(pair.first);
        }
    }

    if (foundIds.empty()) {
        std::cout << "Nothing found.\n";
        logAction("Batch search pipes: nothing found");
        return;
    }

    std::cout << "Found " << foundIds.size() << " pipes:\n";
    for (int id : foundIds) pipes.at(id).print();

    // ПРОВЕРКА ВВОДА ACTION
    int action;
    while (true) {
        action = getNumber<int>("\nAction: 1 - Toggle Repair, 2 - Delete, 0 - Cancel: ");
        if (action >= 0 && action <= 2) break;
        std::cout << "Invalid action. Try again.\n";
    }

    if (action == 0) return;

    std::vector<int> targetIds = selectTargets(foundIds);

    int count = 0;
    for (int id : targetIds) {
        if (action == 1) {
            pipes.at(id).sig = !pipes.at(id).sig;
            logAction("Batch edited Pipe ID: " + std::to_string(id) + " repair toggled");
            count++;
        }
        else if (action == 2) {
            pipes.erase(id);
            logAction("Batch deleted Pipe ID: " + std::to_string(id));
            count++;
        }
    }
    std::cout << "Processed: " << count << " pipes.\n";
}

// ==================== ПАКЕТНОЕ РЕДАКТИРОВАНИЕ КС ====================
void batchEditStations(std::map<int, KS>& stations) {
    if (stations.empty()) {
        std::cout << "No stations to edit.\n";
        return;
    }

    int filter = getNumber<int>("Filter: 1 - by name, 2 - by idle percent: ");
    std::vector<int> foundIds;

    if (filter == 1) {
        std::string query = getString("Enter name part: ");
        for (const auto& pair : stations) {
            if (pair.second.matchesName(query)) foundIds.push_back(pair.first);
        }
    }
    else if (filter == 2) {
        double minPercent = getNumber<double>("Enter min idle percent (0-100): ");
        for (const auto& pair : stations) {
            if (pair.second.matchesIdlePercent(minPercent)) foundIds.push_back(pair.first);
        }
    }

    if (foundIds.empty()) {
        std::cout << "Nothing found.\n";
        logAction("Batch search KS: nothing found");
        return;
    }

    std::cout << "Found " << foundIds.size() << " stations:\n";
    for (int id : foundIds) stations.at(id).print();

    // ПРОВЕРКА ВВОДА ACTION
    int action;
    while (true) {
        action = getNumber<int>("\nAction: 1 - Start Workshop, 2 - Stop Workshop, 3 - Delete, 0 - Cancel: ");
        if (action >= 0 && action <= 3) break;
        std::cout << "Invalid action. Try again.\n";
    }

    if (action == 0) return;

    std::vector<int> targetIds = selectTargets(foundIds);

    int count = 0;
    for (int id : targetIds) {
        if (action == 1) {
            stations.at(id).startWorkshop();
            logAction("Batch edited KS ID: " + std::to_string(id) + " workshop started");
            count++;
        }
        else if (action == 2) {
            stations.at(id).stopWorkshop();
            logAction("Batch edited KS ID: " + std::to_string(id) + " workshop stopped");
            count++;
        }
        else if (action == 3) {
            stations.erase(id);
            logAction("Batch deleted KS ID: " + std::to_string(id));
            count++;
        }
    }
    std::cout << "Processed: " << count << " stations.\n";
}

// ==================== СОХРАНЕНИЕ И ЗАГРУЗКА ====================
void saveData(const std::map<int, Pipe>& pipes, const std::map<int, KS>& stations) {
    std::string filename = getString("Enter filename for saving: ");
    std::ofstream out(filename);

    if (!out.is_open()) {
        std::cout << "Cannot open file.\n";
        return;
    }

    out << pipes.size() << '\n';
    for (const auto& pair : pipes) pair.second.save(out);

    out << stations.size() << '\n';
    for (const auto& pair : stations) pair.second.save(out);

    std::cout << "Saved.\n";
    logAction("Saved data to " + filename);
}

void loadData(std::map<int, Pipe>& pipes, std::map<int, KS>& stations) {
    std::string filename = getString("Enter filename for loading: ");
    std::ifstream in(filename);

    if (!in.is_open()) {
        std::cout << "Cannot open file.\n";
        return;
    }

    pipes.clear();
    stations.clear();

    size_t pCount, kCount;
    if (!(in >> pCount)) { std::cout << "File error.\n"; return; }
    in.ignore();
    for (size_t i = 0; i < pCount; ++i) {
        Pipe p;
        if (p.load(in)) pipes.emplace(p.id, p);
    }

    if (!(in >> kCount)) { std::cout << "File error.\n"; return; }
    in.ignore();
    for (size_t i = 0; i < kCount; ++i) {
        KS k;
        if (k.load(in)) stations.emplace(k.id, k);
    }

    std::cout << "Loaded " << pipes.size() << " pipes, " << stations.size() << " stations.\n";
    logAction("Loaded data from " + filename);
}