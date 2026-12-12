#pragma once

#include <string>

struct DatabaseConfig {
    std::string host;
    int port;
    std::string database;
    std::string user;
    std::string password;
};

DatabaseConfig loadDatabaseConfig();
