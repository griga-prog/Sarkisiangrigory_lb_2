#include <iostream>
#include <unordered_map> // <-- Заменили
#include "Pipe.h"
#include "KS.h"
#include "Manager.h"
#include "Utils.h"

// Обрати внимание: тут тоже unordered_map
typedef void (*MenuAction)(std::unordered_map<int, Pipe>&, std::unordered_map<int, KS>&);

void doAddPipe(std::unordered_map<int, Pipe>& pipes, std::unordered_map<int, KS>&) { addPipe(pipes); }
void doAddKS(std::unordered_map<int, Pipe>&, std::unordered_map<int, KS>& stations) { addKS(stations); }
void doViewAll(std::unordered_map<int, Pipe>& pipes, std::unordered_map<int, KS>& stations) { viewAll(pipes, stations); }
void doBatchPipes(std::unordered_map<int, Pipe>& pipes, std::unordered_map<int, KS>&) { batchEditPipes(pipes); }
void doBatchStations(std::unordered_map<int, Pipe>&, std::unordered_map<int, KS>& stations) { batchEditStations(stations); }
void doSaveData(std::unordered_map<int, Pipe>& pipes, std::unordered_map<int, KS>& stations) { saveData(pipes, stations); }

int main() {
    std::ofstream clearLog("log.txt");
    clearLog.close();
    logAction("Program started");

    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, KS> stations;

    std::unordered_map<int, MenuAction> menu = {
        { 1, doAddPipe },
        { 2, doAddKS },
        { 3, doViewAll },
        { 4, doBatchPipes },
        { 5, doBatchStations },
        { 6, doSaveData },
        { 7, loadData } // loadData подходит по сигнатуре
    };

    int flag = 1;
    while (flag != 0) {
        std::cout << "\n 1. add pipe \n 2. add KS \n 3. View all \n"
            << " 4. Search & Batch edit pipes \n 5. Search & Batch edit KS \n"
            << " 6. Save \n 7. Load \n 0. exit\n";

        flag = getNumber<int>("> ");

        if (flag == 0) {
            std::cout << "exit\n";
            logAction("Program exited");
            break;
        }

        if (menu.find(flag) != menu.end()) {
            menu[flag](pipes, stations);
        }
        else {
            std::cout << "Error: no such menu item.\n";
        }
    }
    return 0;
}