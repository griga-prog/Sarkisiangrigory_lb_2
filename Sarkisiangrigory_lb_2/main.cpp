#include <iostream>
#include <map>
#include "Pipe.h"
#include "KS.h"
#include "Manager.h"
#include "Utils.h"

// 1. Задаем тип: указатель на функцию, которая принимает 2 словаря и ничего не возвращает
typedef void (*MenuAction)(std::map<int, Pipe>&, std::map<int, KS>&);

// 2. Функции-обертки (чтобы подогнать все под один тип MenuAction)
void doAddPipe(std::map<int, Pipe>& pipes, std::map<int, KS>&) { addPipe(pipes); }
void doAddKS(std::map<int, Pipe>&, std::map<int, KS>& stations) { addKS(stations); }
void doBatchPipes(std::map<int, Pipe>& pipes, std::map<int, KS>&) { batchEditPipes(pipes); }
void doBatchStations(std::map<int, Pipe>&, std::map<int, KS>& stations) { batchEditStations(stations); }

int main() {
    std::ofstream clearLog("log.txt");
    clearLog.close();
    logAction("Program started");

    std::map<int, Pipe> pipes;
    std::map<int, KS> stations;

    // 3. Создаем меню: ключ (номер) -> значение (указатель на функцию)
    std::map<int, MenuAction> menu = {
        { 1, doAddPipe },
        { 2, doAddKS },
        { 3, viewAll },
        { 4, doBatchPipes },
        { 5, doBatchStations },
        { 6, saveData },
        { 7, loadData }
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

        // 4. Если такой пункт есть в меню - вызываем функцию через указатель!
        if (menu.find(flag) != menu.end()) {
            // menu[flag] — это функция. Добавляем (pipes, stations), чтобы её вызвать
            menu[flag](pipes, stations);
        }
        else {
            std::cout << "Error: no such menu item.\n";
        }
    }
    return 0;
}