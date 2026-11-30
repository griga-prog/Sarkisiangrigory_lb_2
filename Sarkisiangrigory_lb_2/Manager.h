#pragma once
#include <unordered_map> 
#include <vector>
#include <string>
#include "Pipe.h"
#include "KS.h"


void addPipe(std::unordered_map<int, Pipe>& pipes);
void addKS(std::unordered_map<int, KS>& stations);
void viewAll(const std::unordered_map<int, Pipe>& pipes, const std::unordered_map<int, KS>& stations);

void batchEditPipes(std::unordered_map<int, Pipe>& pipes);
void batchEditStations(std::unordered_map<int, KS>& stations);

void saveData(const std::unordered_map<int, Pipe>& pipes, const std::unordered_map<int, KS>& stations);
void loadData(std::unordered_map<int, Pipe>& pipes, std::unordered_map<int, KS>& stations);