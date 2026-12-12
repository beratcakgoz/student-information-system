#include "config.hpp"

#include <charconv>
#include <cstdlib>
#include <stdexcept>
#include <system_error>

namespace {

std::string getRequiredEnv(const char* name) {
    const char* value = std::getenv(name);

    if (value == nullptr || *value == '\0') {
        throw std::runtime_error(
            std::string("Missing environment variable: ") + name
        );
    }

    return value;
}

int parsePort(const std::string& value) {
    int port = 0;

    const auto result = std::from_chars(
        value.data(),
        value.data() + value.size(),
        port
    );

    if (result.ec != std::errc{} ||
        result.ptr != value.data() + value.size() ||
        port < 1 || port > 65535) {
        throw std::runtime_error("Invalid database port.");
    }

    return port;
}

}

DatabaseConfig loadDatabaseConfig() {
    return DatabaseConfig{
        getRequiredEnv("DB_HOST"),
        parsePort(getRequiredEnv("DB_PORT")),
        getRequiredEnv("POSTGRES_DB"),
        getRequiredEnv("POSTGRES_USER"),
        getRequiredEnv("POSTGRES_PASSWORD")
    };
}
