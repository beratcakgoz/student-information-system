#include "database.hpp"

#include <stdexcept>
#include <string>

namespace {

std::string escapeConnectionValue(const std::string& value) {
    std::string escaped = "'";

    for (char character : value) {
        if (character == '\\' || character == '\'') {
            escaped += '\\';
        }

        escaped += character;
    }

    escaped += '\'';

    return escaped;
}

std::string buildConnectionString(const DatabaseConfig& config) {
    return "host=" + escapeConnectionValue(config.host) +
           " port=" + std::to_string(config.port) +
           " dbname=" + escapeConnectionValue(config.database) +
           " user=" + escapeConnectionValue(config.user) +
           " password=" + escapeConnectionValue(config.password) +
           " connect_timeout=5";
}

}

Database::Database(const DatabaseConfig& config)
    : connection_(buildConnectionString(config)) {
}

void Database::verifyConnection() {
    pqxx::work transaction(connection_);

    const auto result = transaction.exec("SELECT 1");

    if (result.size() != 1 || result[0][0].as<int>() != 1) {
        throw std::runtime_error("Database connection verification failed.");
    }

    transaction.commit();
}

void Database::initializeSchema() {
    pqxx::work transaction(connection_);

    transaction.exec(R"SQL(
        CREATE TABLE IF NOT EXISTS students (
            id INTEGER PRIMARY KEY CHECK (id > 0),
            name TEXT NOT NULL,
            surname TEXT NOT NULL,
            department TEXT NOT NULL,
            email TEXT NOT NULL
        )
    )SQL");

    transaction.commit();
}
