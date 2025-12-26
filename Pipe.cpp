#include "Pipe.h"
#include "InputUtils.h"

int Pipe::nextId = 1;

Pipe::Pipe() : id(nextId++), name(""), length(0), diameter(0), under_repair(false), connected(false) {}

Pipe::Pipe(int id, const std::string& name, double length, int diameter, bool repair) 
    : id(id), name(name), length(length), diameter(diameter), under_repair(repair), connected(false) {
    if (id >= nextId) nextId = id + 1;
}

void Pipe::setName(const std::string& newName) { 
    Logger::log("Pipe " + std::to_string(id) + " name changed from '" + name + "' to '" + newName + "'");
    name = newName; 
}

void Pipe::setLength(double newLength) { 
    Logger::log("Pipe " + std::to_string(id) + " length changed from " + std::to_string(length) + " to " + std::to_string(newLength));
    length = newLength; 
}

void Pipe::setDiameter(int newDiameter) { 
    Logger::log("Pipe " + std::to_string(id) + " diameter changed from " + std::to_string(diameter) + " to " + std::to_string(newDiameter));
    diameter = newDiameter; 
}

void Pipe::setRepairStatus(bool status) { 
    Logger::log("Pipe " + std::to_string(id) + " repair status changed to: " + std::string(status ? "under repair" : "operational"));
    under_repair = status; 
}

void Pipe::input() {
    name = InputUtils::getStringInput("Pipe name: ");
    length = InputUtils::getValidInput("Length (km): ", 0.1, 1000.0);
    
    // Исправленный ввод диаметра
    std::cout << "Diameter (mm) (500/700/1000/1400): ";
    std::cin >> diameter;
    std::cin.ignore();
    while (diameter != 500 && diameter != 700 && diameter != 1000 && diameter != 1400) {
        std::cout << "Invalid diameter! Use 500, 700, 1000 or 1400: ";
        std::cin >> diameter;
        std::cin.ignore();
    }
    
    under_repair = false;
    connected = false;
    
    Logger::log("Pipe created - ID: " + std::to_string(id) + ", Name: " + name + 
               ", Length: " + std::to_string(length) + "km, Diameter: " + std::to_string(diameter) + "mm");
}

void Pipe::display() const {
    std::cout << "PIPE ID:" << id << " | " << name << " | " << length << "km | " 
              << diameter << "mm | " << (under_repair ? "UNDER REPAIR" : "OPERATIONAL")
              << " | " << (connected ? "CONNECTED" : "FREE") << std::endl;
}

void Pipe::edit() {
    std::cout << "Editing pipe ID: " << id << std::endl;
    int choice = InputUtils::getValidInput(
        "1. Change name\n2. Change length\n3. Change diameter\n4. Toggle repair status\nChoice: ", 1, 4);
    
    switch (choice) {
        case 1:
            setName(InputUtils::getStringInput("New name: "));
            break;
        case 2:
            setLength(InputUtils::getValidInput("New length: ", 0.1, 1000.0));
            break;
        case 3:
            setDiameter(InputUtils::getValidInput("New diameter: ", 10, 2000));
            break;
        case 4:
            setRepairStatus(!under_repair);
            std::cout << "Repair status: " << (under_repair ? "UNDER REPAIR" : "OPERATIONAL") << std::endl;
            break;
    }
}

std::ostream& operator<<(std::ostream& os, const Pipe& pipe) {
    os << pipe.id << std::endl;
    os << pipe.name << std::endl;
    os << pipe.length << std::endl;
    os << pipe.diameter << std::endl;
    os << pipe.under_repair << std::endl;
    os << pipe.connected;
    return os;
}

std::istream& operator>>(std::istream& is, Pipe& pipe) {
    is >> pipe.id;
    is.ignore();
    std::getline(is, pipe.name);
    is >> pipe.length;
    is >> pipe.diameter;
    is >> pipe.under_repair;
    is >> pipe.connected;
    return is;
}