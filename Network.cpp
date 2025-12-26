#include "Network.h"
#include "InputUtils.h"
#include "Logger.h"
#include <fstream>
#include <algorithm>
#include <stack>
#include <queue>
#include <vector>
#include <iostream>

Network::Network() : nextPipeId(1), nextStationId(1) {}

bool Network::pipeExists(int id) const {
    return pipes.find(id) != pipes.end();
}

bool Network::stationExists(int id) const {
    return stations.find(id) != stations.end();
}

void Network::showNoPipesMessage() const {
    std::cout << "No pipes available!" << std::endl;
}

void Network::showNoStationsMessage() const {
    std::cout << "No stations available!" << std::endl;
}

void Network::addPipe() {
    Pipe pipe;
    pipe.input();
    pipes[pipe.getId()] = pipe;
}

void Network::editPipe() {
    if (pipes.empty()) {
        showNoPipesMessage();
        return;
    }
    
    displayAllPipes();
    int id = InputUtils::getValidInput("Enter pipe ID to edit: ", 1, nextPipeId - 1);
    
    if (pipeExists(id)) {
        pipes[id].edit();
    } else {
        std::cout << "Pipe with ID " << id << " not found!" << std::endl;
    }
}

void Network::deletePipe() {
    if (pipes.empty()) {
        showNoPipesMessage();
        return;
    }
    
    displayAllPipes();
    int id = InputUtils::getValidInput("Enter pipe ID to delete: ", 1, nextPipeId - 1);
    
    if (pipeExists(id)) {
        Logger::log("Pipe deleted - ID: " + std::to_string(id) + ", Name: " + pipes[id].getName());
        pipes.erase(id);
        std::cout << "Pipe deleted!" << std::endl;
    } else {
        std::cout << "Pipe not found!" << std::endl;
    }
}

void Network::displayAllPipes() const {
    if (pipes.empty()) {
        showNoPipesMessage();
        return;
    }
    
    std::cout << "\n=== ALL PIPES ===" << std::endl;
    for (const auto& pair : pipes) {
        pair.second.display();
    }
}

void Network::displayPipes(const std::unordered_map<int, Pipe>& pipesToDisplay) const {
    for (const auto& pair : pipesToDisplay) {
        pair.second.display();
    }
}

std::unordered_map<int, Pipe> Network::getAllPipes() const { 
    return pipes; 
}

std::unordered_map<int, Pipe> Network::searchPipesByName(const std::string& name) const {
    std::unordered_map<int, Pipe> result;
    for (const auto& pair : pipes) {
        if (pair.second.getName().find(name) != std::string::npos) {
            result[pair.first] = pair.second;
        }
    }
    return result;
}

std::unordered_map<int, Pipe> Network::searchPipesByRepairStatus(bool inRepair) const {
    std::unordered_map<int, Pipe> result;
    for (const auto& pair : pipes) {
        if (pair.second.isUnderRepair() == inRepair) {
            result[pair.first] = pair.second;
        }
    }
    return result;
}

std::vector<int> Network::selectPipesForBatch(const std::unordered_map<int, Pipe>& pipesToEdit) {
    std::vector<int> selectedIds;
    int mode = InputUtils::getValidInput("Choose editing mode:\n1. Edit all\n2. Select specific pipes\nChoice: ", 1, 2);
    
    if (mode == 1) {
        for (const auto& pair : pipesToEdit) {
            selectedIds.push_back(pair.first);
        }
    } else {
        std::cout << "Enter pipe IDs to edit (0 to finish):" << std::endl;
        while (true) {
            int id = InputUtils::getValidInput("Pipe ID: ", 0, nextPipeId - 1);
            if (id == 0) break;
            
            if (pipesToEdit.find(id) != pipesToEdit.end()) {
                selectedIds.push_back(id);
                std::cout << "Pipe " << id << " added to selection." << std::endl;
            } else {
                std::cout << "Pipe " << id << " not in search results!" << std::endl;
            }
        }
    }
    return selectedIds;
}

void Network::performBatchAction(const std::vector<int>& selectedIds, int action) {
    switch (action) {
        case 1: {
            bool repairStatus = InputUtils::getValidInput("Set repair status (1 - under repair, 0 - operational): ", 0, 1);
            for (int id : selectedIds) {
                if (pipeExists(id)) {
                    pipes[id].setRepairStatus(repairStatus);
                }
            }
            std::cout << "Repair status updated for " << selectedIds.size() << " pipes." << std::endl;
            break;
        }
        case 2: {
            int newDiameter = InputUtils::getValidInput("Enter new diameter: ", 10, 2000);
            for (int id : selectedIds) {
                if (pipeExists(id)) {
                    pipes[id].setDiameter(newDiameter);
                }
            }
            std::cout << "Diameter updated for " << selectedIds.size() << " pipes." << std::endl;
            break;
        }
        case 3: {
            int confirm = InputUtils::getValidInput("Are you sure you want to delete " + std::to_string(selectedIds.size()) + " pipes? (1 - yes, 0 - no): ", 0, 1);
            if (confirm == 1) {
                for (int id : selectedIds) {
                    if (pipeExists(id)) {
                        Logger::log("Pipe deleted - ID: " + std::to_string(id) + ", Name: " + pipes[id].getName());
                        pipes.erase(id);
                    }
                }
                std::cout << selectedIds.size() << " pipes deleted." << std::endl;
            }
            break;
        }
    }
}

void Network::batchEditPipes(const std::unordered_map<int, Pipe>& pipesToEdit) {
    if (pipesToEdit.empty()) {
        std::cout << "No pipes to edit!" << std::endl;
        return;
    }
    
    std::cout << "Pipes selected for batch editing:" << std::endl;
    displayPipes(pipesToEdit);
    
    std::vector<int> selectedIds = selectPipesForBatch(pipesToEdit);
    
    if (selectedIds.empty()) {
        std::cout << "No pipes selected!" << std::endl;
        return;
    }
    
    int action = InputUtils::getValidInput("Batch edit options:\n1. Toggle repair status\n2. Change diameter\n3. Delete pipes\nChoice: ", 1, 3);
    performBatchAction(selectedIds, action);
}

void Network::addStation() {
    Station station;
    station.input();
    stations[station.getId()] = station;
}

void Network::editStation() {
    if (stations.empty()) {
        showNoStationsMessage();
        return;
    }
    
    displayAllStations();
    int id = InputUtils::getValidInput("Enter station ID to edit: ", 1, nextStationId - 1);
    
    if (stationExists(id)) {
        int choice = InputUtils::getValidInput("1. Edit properties\n2. Start workshop\n3. Stop workshop\nChoice: ", 1, 3);
        
        switch (choice) {
            case 1: stations[id].edit(); break;
            case 2: stations[id].startWorkshop(); break;
            case 3: stations[id].stopWorkshop(); break;
        }
    } else {
        std::cout << "Station with ID " << id << " not found!" << std::endl;
    }
}

void Network::deleteStation() {
    if (stations.empty()) {
        showNoStationsMessage();
        return;
    }
    
    displayAllStations();
    int id = InputUtils::getValidInput("Enter station ID to delete: ", 1, nextStationId - 1);
    
    if (stationExists(id)) {
        Logger::log("Station deleted - ID: " + std::to_string(id) + ", Name: " + stations[id].getName());
        stations.erase(id);
        std::cout << "Station deleted!" << std::endl;
    } else {
        std::cout << "Station not found!" << std::endl;
    }
}

void Network::displayAllStations() const {
    if (stations.empty()) {
        showNoStationsMessage();
        return;
    }
    
    std::cout << "\n=== ALL STATIONS ===" << std::endl;
    for (const auto& pair : stations) {
        pair.second.display();
    }
}

void Network::displayStations(const std::unordered_map<int, Station>& stationsToDisplay) const {
    for (const auto& pair : stationsToDisplay) {
        pair.second.display();
    }
}

std::unordered_map<int, Station> Network::searchStationsByName(const std::string& name) const {
    std::unordered_map<int, Station> result;
    for (const auto& pair : stations) {
        if (pair.second.getName().find(name) != std::string::npos) {
            result[pair.first] = pair.second;
        }
    }
    return result;
}

std::unordered_map<int, Station> Network::searchStationsByUnusedPercentage(double minPercentage) const {
    std::unordered_map<int, Station> result;
    for (const auto& pair : stations) {
        if (pair.second.getUnusedPercentage() >= minPercentage) {
            result[pair.first] = pair.second;
        }
    }
    return result;
}

void Network::displayAll() const {
    displayAllPipes();
    displayAllStations();
}

std::vector<int> Network::findFreePipesByDiameter(int diameter) const {
    std::vector<int> freePipes;
    for (const auto& pair : pipes) {
        if (!pair.second.isConnected() && pair.second.getDiameter() == diameter && !pair.second.isUnderRepair()) {
            freePipes.push_back(pair.first);
        }
    }
    return freePipes;
}

bool Network::canConnectStations(int fromId, int toId) const {
    if (fromId == toId) return false;
    if (!stationExists(fromId) || !stationExists(toId)) return false;
    
    // Проверяем, нет ли уже соединения между этими станциями
    for (const auto& conn : connections) {
        if ((conn.fromStationId == fromId && conn.toStationId == toId) ||
            (conn.fromStationId == toId && conn.toStationId == fromId)) {
            return false;
        }
    }
    return true;
}

void Network::connectStations() {
    if (stations.size() < 2) {
        std::cout << "Need at least 2 stations to connect!" << std::endl;
        return;
    }
    
    displayAllStations();
    
    int fromId = InputUtils::getValidInput("Enter source station ID: ", 1, nextStationId - 1);
    int toId = InputUtils::getValidInput("Enter destination station ID: ", 1, nextStationId - 1);
    
    if (!canConnectStations(fromId, toId)) {
        std::cout << "Cannot connect these stations!" << std::endl;
        return;
    }
    
    int diameter = InputUtils::getValidInput("Enter pipe diameter (500/700/1000/1400): ", 500, 1400);
    while (diameter != 500 && diameter != 700 && diameter != 1000 && diameter != 1400) {
        std::cout << "Invalid diameter! Use 500, 700, 1000 or 1400: ";
        std::cin >> diameter;
    }
    
    // Ищем свободную трубу нужного диаметра
    std::vector<int> freePipes = findFreePipesByDiameter(diameter);
    
    if (!freePipes.empty()) {
        std::cout << "Available free pipes:" << std::endl;
        for (int id : freePipes) {
            pipes.at(id).display();
        }
        
        int pipeId = InputUtils::getValidInput("Select pipe ID to use (0 to create new): ", 0, nextPipeId - 1);
        
        if (pipeId == 0) {
            // Создаем новую трубу
            addPipe();
            pipeId = nextPipeId - 1;
        }
        
        if (pipeExists(pipeId) && !pipes[pipeId].isConnected() && 
            pipes[pipeId].getDiameter() == diameter && !pipes[pipeId].isUnderRepair()) {
            
            connections.push_back(Connection(pipeId, fromId, toId));
            pipes[pipeId].setConnected(true);
            
            Logger::log("Connected stations: " + std::to_string(fromId) + " -> " + 
                       std::to_string(toId) + " using pipe " + std::to_string(pipeId));
            std::cout << "Stations connected successfully!" << std::endl;
        } else {
            std::cout << "Invalid pipe selection!" << std::endl;
        }
    } else {
        std::cout << "No free pipes with diameter " << diameter << "mm found." << std::endl;
        int choice = InputUtils::getValidInput("1. Create new pipe\n2. Cancel\nChoice: ", 1, 2);
        
        if (choice == 1) {
            addPipe();
            int newPipeId = nextPipeId - 1;
            if (pipeExists(newPipeId)) {
                connections.push_back(Connection(newPipeId, fromId, toId));
                pipes[newPipeId].setConnected(true);
                
                Logger::log("Connected stations: " + std::to_string(fromId) + " -> " + 
                           std::to_string(toId) + " using newly created pipe " + std::to_string(newPipeId));
                std::cout << "Stations connected successfully!" << std::endl;
            }
        }
    }
}

void Network::disconnectPipe() {
    if (connections.empty()) {
        std::cout << "No connections to disconnect!" << std::endl;
        return;
    }
    
    displayConnections();
    int pipeId = InputUtils::getValidInput("Enter pipe ID to disconnect: ", 1, nextPipeId - 1);
    
    // Удаляем все соединения с этой трубой
    auto it = std::remove_if(connections.begin(), connections.end(),
        [pipeId](const Connection& conn) { return conn.pipeId == pipeId; });
    
    if (it != connections.end()) {
        connections.erase(it, connections.end());
        if (pipeExists(pipeId)) {
            pipes[pipeId].setConnected(false);
        }
        Logger::log("Pipe " + std::to_string(pipeId) + " disconnected from network");
        std::cout << "Pipe disconnected!" << std::endl;
    } else {
        std::cout << "Pipe not found in connections!" << std::endl;
    }
}

void Network::displayConnections() const {
    if (connections.empty()) {
        std::cout << "No connections in network!" << std::endl;
        return;
    }
    
    std::cout << "\n=== NETWORK CONNECTIONS ===" << std::endl;
    for (const auto& conn : connections) {
        std::cout << "Station " << conn.fromStationId << " -> Station " << conn.toStationId
                  << " via Pipe " << conn.pipeId;
        
        if (pipeExists(conn.pipeId)) {
            std::cout << " (" << pipes.at(conn.pipeId).getDiameter() << "mm)";
        }
        std::cout << std::endl;
    }
}

bool Network::hasCycleUtil(int stationId, std::unordered_map<int, bool>& visited,
                          std::unordered_map<int, bool>& recStack) const {
    if (!visited[stationId]) {
        visited[stationId] = true;
        recStack[stationId] = true;
        
        // Проверяем все исходящие соединения
        for (const auto& conn : connections) {
            if (conn.fromStationId == stationId) {
                if (!visited[conn.toStationId] && 
                    hasCycleUtil(conn.toStationId, visited, recStack)) {
                    return true;
                } else if (recStack[conn.toStationId]) {
                    return true;
                }
            }
        }
    }
    recStack[stationId] = false;
    return false;
}

bool Network::hasCycle() const {
    std::unordered_map<int, bool> visited;
    std::unordered_map<int, bool> recStack;
    
    for (const auto& pair : stations) {
        visited[pair.first] = false;
        recStack[pair.first] = false;
    }
    
    for (const auto& pair : stations) {
        if (hasCycleUtil(pair.first, visited, recStack)) {
            return true;
        }
    }
    return false;
}

void Network::topologicalSortUtil(int stationId, std::unordered_map<int, bool>& visited, 
                                 std::vector<int>& stack) const {
    visited[stationId] = true;
    
    // Рекурсивно посещаем все смежные вершины
    for (const auto& conn : connections) {
        if (conn.fromStationId == stationId && !visited[conn.toStationId]) {
            topologicalSortUtil(conn.toStationId, visited, stack);
        }
    }
    
    stack.push_back(stationId);
}

void Network::topologicalSort() const {
    if (connections.empty()) {
        std::cout << "No connections in network!" << std::endl;
        return;
    }
    
    if (hasCycle()) {
        std::cout << "Network contains cycles! Topological sort not possible." << std::endl;
        return;
    }
    
    std::unordered_map<int, bool> visited;
    std::vector<int> stack;
    
    // Инициализируем visited
    for (const auto& pair : stations) {
        visited[pair.first] = false;
    }
    
    // Выполняем топологическую сортировку для всех непосещенных узлов
    for (const auto& pair : stations) {
        if (!visited[pair.first]) {
            topologicalSortUtil(pair.first, visited, stack);
        }
    }
    
    std::cout << "\n=== TOPOLOGICAL ORDER ===" << std::endl;
    std::cout << "Processing order (from sources to sinks):" << std::endl;
    
    // Выводим в обратном порядке (stack хранит от sink к source)
    for (auto it = stack.rbegin(); it != stack.rend(); ++it) {
        if (stationExists(*it)) {
            std::cout << "Station " << *it << ": " << stations.at(*it).getName() << std::endl;
        }
    }
}

// Обновленные методы save/load
bool Network::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << pipes.size() << std::endl;
    for (const auto& pair : pipes) {
        file << pair.second << std::endl;
    }
    
    file << stations.size() << std::endl;
    for (const auto& pair : stations) {
        file << pair.second << std::endl;
    }
    
    file << connections.size() << std::endl;
    for (const auto& conn : connections) {
        file << conn.pipeId << " " << conn.fromStationId << " " << conn.toStationId << std::endl;
    }
    
    file.close();
    return true;
}

bool Network::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    pipes.clear();
    stations.clear();
    connections.clear();
    
    int pipeCount;
    file >> pipeCount;
    file.ignore();
    for (int i = 0; i < pipeCount; i++) {
        Pipe pipe;
        file >> pipe;
        pipes[pipe.getId()] = pipe;
    }
    
    int stationCount;
    file >> stationCount;
    file.ignore();
    for (int i = 0; i < stationCount; i++) {
        Station station;
        file >> station;
        stations[station.getId()] = station;
    }
    
    int connCount;
    file >> connCount;
    for (int i = 0; i < connCount; i++) {
        int pipeId, fromId, toId;
        file >> pipeId >> fromId >> toId;
        connections.push_back(Connection(pipeId, fromId, toId));
    }
    
    file.close();
    
    nextPipeId = 1;
    nextStationId = 1;
    for (const auto& pair : pipes) {
        if (pair.first >= nextPipeId) nextPipeId = pair.first + 1;
    }
    for (const auto& pair : stations) {
        if (pair.first >= nextStationId) nextStationId = pair.first + 1;
    }
    
    return true;
}