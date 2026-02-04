#ifndef LOGGING__HH
#define LOGGING__HH

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

class Logger {
public:
    enum LogLevel {
        INFO,
        WARNING,
        ERROR
    };

    Logger(std::ostream& outputStream, LogLevel level) 
        : logStream(outputStream), minLogLevel(level) {}

    // Overload the << operator for logging
    Logger& operator<<(const std::string& message) {
        log(message, currentLevel);
        return *this; // Return the current Logger object
    }

    // Set the current log level
    Logger& info() {
        currentLevel = INFO;
        return *this;
    }

    Logger& warn() {
        currentLevel = WARNING;
        return *this;
    }

    Logger& error() {
        currentLevel = ERROR;
        return *this;
    }

    LogLevel getLevel() {
      return minLogLevel;
    }

private:
    std::ostream& logStream;
    LogLevel minLogLevel;
    LogLevel currentLevel;

    void log(const std::string& message, LogLevel level) {
        if (level >= minLogLevel) {
            std::string levelStr;
            switch (level) {
                case INFO: levelStr = "Info"; break;
                case WARNING: levelStr = "Warning"; break;
                case ERROR: levelStr = "Error"; break;
            }

            std::string timestamp = getCurrentTime();
            std::string logMessage = "[" + timestamp + "][" + levelStr + "] " + message;

            // Log to the specified output stream
            logStream << logMessage << std::endl;
        }
    }

    std::string getCurrentTime() {
        std::time_t now = std::time(nullptr);
        char buf[100];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
        return buf;
    }
};

#endif // !LOGGING__HH
