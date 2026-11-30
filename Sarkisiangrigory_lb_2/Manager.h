#pragma once
#include <map>
#include <vector>
#include <string>
#include "Pipe.h"
#include "KS.h"

void addPipe(std::map<int, Pipe>& pipes);
void addKS(std::map<int, KS>& stations);
void viewAll(const std::map<int, Pipe>& pipes, const std::map<int, KS>& stations);

// Пакетные функции
void batchEditPipes(std::map<int, Pipe>& pipes);
void batchEditStations(std::map<int, KS>& stations);

// Файлы
void saveData(const std::map<int, Pipe>& pipes, const std::map<int, KS>& stations);
void loadData(std::map<int, Pipe>& pipes, std::map<int, KS>& stations);