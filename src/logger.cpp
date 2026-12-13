#include "logger.hpp"

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

void writeLog(
    const std::string& level,
    const std::string& message
) {
    const std::time_t now = std::time(nullptr);
    const std::tm* timestamp = std::gmtime(&now);

    std::ostringstream entry;

    if (timestamp != nullptr) {
        entry << '['
              << std::put_time(timestamp, "%Y-%m-%d %H:%M:%S")
              << " UTC] ";
    }

    entry << '[' << level << "] "
          << message << '\n';

    const std::string line = entry.str();

    std::cout.flush();
    std::clog << line << std::flush;

    const char* logPath = std::getenv("SIS_LOG_FILE");

    if (logPath != nullptr && logPath[0] != '\0') {
        std::ofstream file(logPath, std::ios::app);

        if (file) {
            file << line;
            file.flush();
        }

        if (!file) {
            std::clog
                << "[WARNING] Unable to write to log file."
                << std::endl;
        }
    }
}

}

void logInfo(const std::string& message) {
    writeLog("INFO", message);
}

void logError(const std::string& message) {
    writeLog("ERROR", message);
}
