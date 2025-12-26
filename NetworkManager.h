#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include "Network.h"
#include "Logger.h"
#include "InputUtils.h"

class NetworkManager {
private:
    Network network;
    
    void showMainMenu() const;
    void searchPipesMenu();
    void searchStationsMenu();
    void batchOperationsMenu();
    void networkOperationsMenu();
    void handleFileSave();
    void handleFileLoad();

public:
    void run();
};

#endif