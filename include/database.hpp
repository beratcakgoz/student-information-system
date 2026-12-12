#pragma once

#include "config.hpp"

#include <pqxx/pqxx>

class Database {
public:
    explicit Database(const DatabaseConfig& config);

    void verifyConnection();
    void initializeSchema();

private:
    pqxx::connection connection_;
};
