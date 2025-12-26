#ifndef NETWORK_H
#define NETWORK_H

#include <unordered_map>
#include <string>
#include <vector>
#include <functional>
#include <set>
#include "Pipe.h"
#include "Station.h"

struct Connection {
    int pipeId;
    int fromStationId;
    int toStationId;
    
    Connection(int pipe, int from, int to) : pipeId(pipe), fromStationId(from), toStationId(to) {}
};

class Network {
private:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, Station> stations;
    std::vector<Connection> connections;
    int nextPipeId;
    int nextStationId;

    bool pipeExists(int id) const;
    bool stationExists(int id) const;
    void showNoPipesMessage() const;
    void showNoStationsMessage() const;
    std::vector<int> selectPipesForBatch(const std::unordered_map<int, Pipe>& pipesToEdit);
    void performBatchAction(const std::vector<int>& selectedIds, int action);
    std::vector<int> findFreePipesByDiameter(int diameter) const;
    bool canConnectStations(int fromId, int toId) const;
    void topologicalSortUtil(int stationId, std::unordered_map<int, bool>& visited, std::vector<int>& stack) const;

public:
    Network();
    
    void addPipe();
    void editPipe();
    void deletePipe();
    void displayAllPipes() const;
    void displayPipes(const std::unordered_map<int, Pipe>& pipesToDisplay) const;
    std::unordered_map<int, Pipe> getAllPipes() const;
    std::unordered_map<int, Pipe> searchPipesByName(const std::string& name) const;
    std::unordered_map<int, Pipe> searchPipesByRepairStatus(bool inRepair) const;
    void batchEditPipes(const std::unordered_map<int, Pipe>& pipesToEdit);
    
    void addStation();
    void editStation();
    void deleteStation();
    void displayAllStations() const;
    void displayStations(const std::unordered_map<int, Station>& stationsToDisplay) const;
    std::unordered_map<int, Station> searchStationsByName(const std::string& name) const;
    std::unordered_map<int, Station> searchStationsByUnusedPercentage(double minPercentage) const;
    
    void displayAll() const;
    
    // Новые методы для работы с сетью
    void connectStations();
    void disconnectPipe();
    void displayConnections() const;
    void topologicalSort() const;
    bool hasCycle() const;
    bool hasCycleUtil(int stationId, std::unordered_map<int, bool>& visited, 
                     std::unordered_map<int, bool>& recStack) const;
    
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
};

#endif