#include <iostream>
#include <map>
#include <clocale>
#include "Pipe.h"
#include "KS.h"
#include "Manager.h"
#include "Utils.h"

int main() {
    std::ofstream clearLog("log.txt"); // Очищаем лог при старте
    clearLog.close();
    logAction("Program started");

    std::map<int, Pipe> pipes;
    std::map<int, KS> stations;

    int flag = 1;
    while (flag != 0) {
        std::cout << "\n 1. add pipe \n 2. add KS \n 3. View all \n 4. Search & Batch edit pipes \n 5. Save \n 6. Load \n 0. exit\n";
        flag = getNumber<int>("> ");

        switch (flag) {
        case 1:
            addPipe(pipes);
            break;
        case 2:
            addKS(stations);
            break;
        case 3:
            viewAll(pipes, stations);
            break;
        case 4:
            batchEditPipes(pipes);
            break;
        case 5:
            saveData(pipes, stations);
            break;
        case 6:
            loadData(pipes, stations);
            break;
        case 0:
            std::cout << "exit\n";
            logAction("Program exited");
            break;
        default:
            std::cout << "Error: no such menu item.\n";
        }
    }
    return 0;
}