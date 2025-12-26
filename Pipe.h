#ifndef PIPE_H
#define PIPE_H

#include <iostream>
#include <string>
#include "Logger.h"

class Pipe {
private:
    static int nextId;
    int id;
    std::string name;
    double length;
    int diameter;
    bool under_repair;
    bool connected; 

public:
    Pipe();
    Pipe(int id, const std::string& name, double length, int diameter, bool repair = false);
    
    int getId() const { return id; }
    std::string getName() const { return name; }
    double getLength() const { return length; }
    int getDiameter() const { return diameter; }
    bool isUnderRepair() const { return under_repair; }
    bool isConnected() const { return connected; }  // Новый метод
    
    void setName(const std::string& newName);
    void setLength(double newLength);
    void setDiameter(int newDiameter);
    void setRepairStatus(bool status);
    void setConnected(bool status) { connected = status; }  // Новый метод
    
    void input();
    void display() const;
    void edit();
    
    friend std::ostream& operator<<(std::ostream& os, const Pipe& pipe);
    friend std::istream& operator>>(std::istream& is, Pipe& pipe);
};

#endif