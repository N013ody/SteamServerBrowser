#ifndef LOGGER_H
#define LOGGER_H

#include <string>

class Logger {
public:
    Logger();
    ~Logger();
    
    static void log(const std::string& message);
    static void logError(const std::string& message, const std::string& error);
    
private:
    static std::string getCurrentTime();
};

#endif // LOGGER_H
