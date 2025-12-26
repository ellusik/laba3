#ifndef STATION_H
#define STATION_H

#include <iostream>
#include <string>
#include "Logger.h"

class Station {
private:
    static int nextId;
    int id;
    std::string name;
    int total_workshops;
    int working_workshops;

public:
    Station();
    Station(int id, const std::string& name, int total, int working);
    
    int getId() const { return id; }
    std::string getName() const { return name; }
    int getTotalWorkshops() const { return total_workshops; }
    int getWorkingWorkshops() const { return working_workshops; }
    int getUnusedWorkshops() const { return total_workshops - working_workshops; }
    double getUnusedPercentage() const;
    
    void setName(const std::string& newName);
    void setWorkingWorkshops(int count);
    
    void input();
    void display() const;
    void edit();
    void startWorkshop();
    void stopWorkshop();
    
    friend std::ostream& operator<<(std::ostream& os, const Station& station);
    friend std::istream& operator>>(std::istream& is, Station& station);
};

#endif