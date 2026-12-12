#include "logger.hpp"

#include <ctime>
#include <iomanip>
#include <iostream>

namespace {

void writeLog(
    const std::string& level,
    const std::string& message
) {
    const std::time_t now = std::time(nullptr);
    const std::tm* timestamp = std::gmtime(&now);

    if (timestamp != nullptr) {
        std::clog << '['
                  << std::put_time(timestamp, "%Y-%m-%d %H:%M:%S")
                  << " UTC] ";
    }

    std::clog << '[' << level << "] "
              << message << std::endl;
}

}

void logInfo(const std::string& message) {
    writeLog("INFO", message);
}

void logError(const std::string& message) {
    writeLog("ERROR", message);
}
