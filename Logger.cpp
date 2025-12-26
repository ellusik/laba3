#include "Logger.h"

std::ofstream Logger::logFile;

void Logger::initialize() {
    logFile.open("network_log.txt", std::ios::app);
    if (logFile.is_open()) {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        logFile << "\n=== Session started: " << std::ctime(&time);
    }
}

void Logger::log(const std::string& message) {
    if (logFile.is_open()) {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        logFile << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S") << " - " << message << std::endl;
    }
    std::cout << "LOG: " << message << std::endl;
}

void Logger::close() {
    if (logFile.is_open()) {
        logFile.close();
    }
}