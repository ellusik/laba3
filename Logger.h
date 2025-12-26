#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>

class Logger {
private:
    static std::ofstream logFile;
    
public:
    static void initialize();
    static void log(const std::string& message);
    static void close();
};

#endif