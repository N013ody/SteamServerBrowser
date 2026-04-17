#include "utils/Logger.h"
#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>

Logger::Logger() {
}

Logger::~Logger() {
}

void Logger::log(const std::string& message) {
    std::string logMessage = getCurrentTime() + " [INFO] " + message;
    std::cout << logMessage << std::endl;

    std::ofstream logFile("app.log", std::ios_base::app);
    if (logFile.is_open()) {
        logFile << logMessage << std::endl;
        logFile.close();
    }
}

void Logger::logError(const std::string& message, const std::string& error) {
    std::string logMessage = getCurrentTime() + " [ERROR] " + message + ": " + error;
    std::cerr << logMessage << std::endl;

    std::ofstream logFile("app.log", std::ios_base::app);
    if (logFile.is_open()) {
        logFile << logMessage << std::endl;
        logFile.close();
    }
}

std::string Logger::getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    auto now_c = std::chrono::system_clock::to_time_t(now);
    std::tm localTime;
    localtime_s(&localTime, &now_c);

    char buffer[32];
    sprintf_s(buffer, "%04d-%02d-%02d %02d:%02d:%02d",
        localTime.tm_year + 1900,
        localTime.tm_mon + 1,
        localTime.tm_mday,
        localTime.tm_hour,
        localTime.tm_min,
        localTime.tm_sec);

    return std::string(buffer);
}