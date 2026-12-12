#include "config.hpp"
#include "database.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        const auto config = loadDatabaseConfig();

        Database database(config);
        database.verifyConnection();

        std::cout << "Student Information System\n";
        std::cout << "Database connection successful.\n";

        database.initializeSchema();

        std::cout << "Database schema initialized successfully.\n";

        return 0;
    } catch (const pqxx::broken_connection&) {
        std::cerr << "Error: Unable to connect to the database.\n";
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
