#include "NetworkManager.h"
#include <iostream>

void NetworkManager::showMainMenu() const {
    std::cout << "\n=== GAS NETWORK MANAGER ===" << std::endl;
    std::cout << "1. Add pipe" << std::endl;
    std::cout << "2. Add station" << std::endl;
    std::cout << "3. View all objects" << std::endl;
    std::cout << "4. Edit pipe" << std::endl;
    std::cout << "5. Edit station" << std::endl;
    std::cout << "6. Delete pipe" << std::endl;
    std::cout << "7. Delete station" << std::endl;
    std::cout << "8. Search pipes" << std::endl;
    std::cout << "9. Search stations" << std::endl;
    std::cout << "10. Batch pipe operations" << std::endl;
    std::cout << "11. Network operations" << std::endl;
    std::cout << "12. Save to file" << std::endl;
    std::cout << "13. Load from file" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "Choice: ";
}

void NetworkManager::searchPipesMenu() {
    std::cout << "\n=== SEARCH PIPES ===" << std::endl;
    int choice = InputUtils::getValidInput("1. Search by name\n2. Search by repair status\nChoice: ", 1, 2);
    std::unordered_map<int, Pipe> foundPipes;
    
    if (choice == 1) {
        std::string name = InputUtils::getStringInput("Enter name to search: ");
        foundPipes = network.searchPipesByName(name);
    } else {
        bool inRepair = InputUtils::getValidInput("Search for pipes in repair? (1 - yes, 0 - no): ", 0, 1);
        foundPipes = network.searchPipesByRepairStatus(inRepair);
    }
    
    if (foundPipes.empty()) {
        std::cout << "No pipes found!" << std::endl;
    } else {
        std::cout << "Found " << foundPipes.size() << " pipes:" << std::endl;
        network.displayPipes(foundPipes);
    }
}

void NetworkManager::searchStationsMenu() {
    std::cout << "\n=== SEARCH STATIONS ===" << std::endl;
    int choice = InputUtils::getValidInput("1. Search by name\n2. Search by unused workshops percentage\nChoice: ", 1, 2);
    std::unordered_map<int, Station> foundStations;
    
    if (choice == 1) {
        std::string name = InputUtils::getStringInput("Enter name to search: ");
        foundStations = network.searchStationsByName(name);
    } else {
        double minPercentage = InputUtils::getValidInput("Enter minimum percentage of unused workshops: ", 0.0, 100.0);
        foundStations = network.searchStationsByUnusedPercentage(minPercentage);
    }
    
    if (foundStations.empty()) {
        std::cout << "No stations found!" << std::endl;
    } else {
        std::cout << "Found " << foundStations.size() << " stations:" << std::endl;
        network.displayStations(foundStations);
    }
}

void NetworkManager::batchOperationsMenu() {
    std::cout << "\n=== BATCH PIPE OPERATIONS ===" << std::endl;
    int choice = InputUtils::getValidInput("1. Search pipes for batch editing\n2. Edit all pipes\nChoice: ", 1, 2);
    std::unordered_map<int, Pipe> pipesToEdit;
    
    if (choice == 1) {
        int searchChoice = InputUtils::getValidInput("Search pipes by:\n1. Name\n2. Repair status\nChoice: ", 1, 2);
        
        if (searchChoice == 1) {
            std::string name = InputUtils::getStringInput("Enter name to search: ");
            pipesToEdit = network.searchPipesByName(name);
        } else {
            bool inRepair = InputUtils::getValidInput("Search for pipes in repair? (1 - yes, 0 - no): ", 0, 1);
            pipesToEdit = network.searchPipesByRepairStatus(inRepair);
        }
        
        if (pipesToEdit.empty()) {
            std::cout << "No pipes found for batch editing!" << std::endl;
            return;
        }
    } else {
        pipesToEdit = network.getAllPipes();
        if (pipesToEdit.empty()) {
            std::cout << "No pipes available!" << std::endl;
            return;
        }
    }
    
    network.batchEditPipes(pipesToEdit);
}

void NetworkManager::networkOperationsMenu() {
    std::cout << "\n=== NETWORK OPERATIONS ===" << std::endl;
    int choice = InputUtils::getValidInput(
        "1. Connect stations\n"
        "2. Disconnect pipe\n"
        "3. View connections\n"
        "4. Topological sort\n"
        "5. Check for cycles\n"
        "0. Back\n"
        "Choice: ", 0, 5);
    
    switch (choice) {
        case 1: network.connectStations(); break;
        case 2: network.disconnectPipe(); break;
        case 3: network.displayConnections(); break;
        case 4: network.topologicalSort(); break;
        case 5: 
            if (network.hasCycle()) {
                std::cout << "Network contains cycles!" << std::endl;
            } else {
                std::cout << "Network is acyclic!" << std::endl;
            }
            break;
        case 0: break;
    }
}

void NetworkManager::handleFileSave() {
    std::string filename = InputUtils::getStringInput("Enter filename: ");
    if (network.saveToFile(filename)) {
        Logger::log("Data saved to file: " + filename);
        std::cout << "Data saved successfully!" << std::endl;
    } else {
        std::cout << "Error saving to file!" << std::endl;
    }
}

void NetworkManager::handleFileLoad() {
    std::string filename = InputUtils::getStringInput("Enter filename: ");
    if (network.loadFromFile(filename)) {
        Logger::log("Data loaded from file: " + filename);
        std::cout << "Data loaded successfully!" << std::endl;
    } else {
        std::cout << "Error loading from file!" << std::endl;
    }
}

void NetworkManager::run() {
    int choice;
    
    Logger::initialize();
    Logger::log("Program started");
    
    while (true) {
        showMainMenu();
        choice = InputUtils::getValidInput("", 0, 13);
        
        switch (choice) {
            case 1: network.addPipe(); break;
            case 2: network.addStation(); break;
            case 3: network.displayAll(); break;
            case 4: network.editPipe(); break;
            case 5: network.editStation(); break;
            case 6: network.deletePipe(); break;
            case 7: network.deleteStation(); break;
            case 8: searchPipesMenu(); break;
            case 9: searchStationsMenu(); break;
            case 10: batchOperationsMenu(); break;
            case 11: networkOperationsMenu(); break;
            case 12: handleFileSave(); break;
            case 13: handleFileLoad(); break;
            case 0: 
                Logger::log("Program exited");
                Logger::close();
                std::cout << "Goodbye!" << std::endl;
                return;
        }
    }
}