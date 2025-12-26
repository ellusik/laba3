#include "Station.h"
#include "InputUtils.h"

int Station::nextId = 1;

Station::Station() : id(nextId++), name(""), total_workshops(0), working_workshops(0) {}

Station::Station(int id, const std::string& name, int total, int working) 
    : id(id), name(name), total_workshops(total), working_workshops(working) {
    if (id >= nextId) nextId = id + 1;
}

double Station::getUnusedPercentage() const { 
    return total_workshops > 0 ? (getUnusedWorkshops() * 100.0 / total_workshops) : 0.0; 
}

void Station::setName(const std::string& newName) { 
    Logger::log("Station " + std::to_string(id) + " name changed from '" + name + "' to '" + newName + "'");
    name = newName; 
}

void Station::setWorkingWorkshops(int count) { 
    Logger::log("Station " + std::to_string(id) + " working workshops changed from " + 
               std::to_string(working_workshops) + " to " + std::to_string(count));
    working_workshops = count; 
}

void Station::input() {
    name = InputUtils::getStringInput("Station name: ");
    total_workshops = InputUtils::getValidInput("Total workshops: ", 1, 1000);
    working_workshops = InputUtils::getValidInput("Working workshops: ", 0, total_workshops);
    
    Logger::log("Station created - ID: " + std::to_string(id) + ", Name: " + name + 
               ", Workshops: " + std::to_string(working_workshops) + "/" + std::to_string(total_workshops));
}

void Station::display() const {
    double unusedPercent = getUnusedPercentage();
    std::cout << "STATION ID:" << id << " | " << name << " | " 
              << working_workshops << "/" << total_workshops << " working | "
              << "Unused: " << unusedPercent << "%" << std::endl;
}

void Station::edit() {
    std::cout << "Editing station ID: " << id << std::endl;
    int choice = InputUtils::getValidInput("1. Change name\n2. Change working workshops\nChoice: ", 1, 2);
    
    switch (choice) {
        case 1:
            name = InputUtils::getStringInput("New name: ");
            break;
        case 2:
            working_workshops = InputUtils::getValidInput(
                "New number of working workshops (0-" + std::to_string(total_workshops) + "): ", 0, total_workshops);
            break;
    }
}

void Station::startWorkshop() {
    if (working_workshops < total_workshops) {
        working_workshops++;
        std::cout << "Workshop started. Now: " << working_workshops << "/" << total_workshops << " working" << std::endl;
        Logger::log("Station " + std::to_string(id) + " started workshop. Now " + 
                   std::to_string(working_workshops) + "/" + std::to_string(total_workshops) + " working");
    } else {
        std::cout << "All workshops already working!" << std::endl;
    }
}

void Station::stopWorkshop() {
    if (working_workshops > 0) {
        working_workshops--;
        std::cout << "Workshop stopped. Now: " << working_workshops << "/" << total_workshops << " working" << std::endl;
        Logger::log("Station " + std::to_string(id) + " stopped workshop. Now " + 
                   std::to_string(working_workshops) + "/" + std::to_string(total_workshops) + " working");
    } else {
        std::cout << "No workshops working!" << std::endl;
    }
}

std::ostream& operator<<(std::ostream& os, const Station& station) {
    os << station.id << std::endl;
    os << station.name << std::endl;
    os << station.total_workshops << std::endl;
    os << station.working_workshops;
    return os;
}

std::istream& operator>>(std::istream& is, Station& station) {
    is >> station.id;
    is.ignore();
    std::getline(is, station.name);
    is >> station.total_workshops;
    is >> station.working_workshops;
    return is;
}