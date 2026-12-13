#include "cli.hpp"
#include "config.hpp"
#include "database.hpp"
#include "logger.hpp"
#include "validation.hpp"

#include <exception>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void printHelp() {
    std::cout
        << "Student Information System\n\n"
        << "Usage:\n"
        << "  sis init\n"
        << "  sis add --id ID --name NAME --surname SURNAME "
        << "--dept DEPARTMENT --email EMAIL\n"
        << "  sis list\n"
        << "  sis update --id ID [--name NAME] [--surname SURNAME] "
        << "[--dept DEPARTMENT] [--email EMAIL]\n"
        << "  sis delete --id ID\n"
        << "  sis --help\n";
}

std::string commandName(CommandType type) {
    switch (type) {
        case CommandType::Initialize:
            return "Initialize";
        case CommandType::Help:
            return "Help";
        case CommandType::Add:
            return "Add student";
        case CommandType::List:
            return "List students";
        case CommandType::Update:
            return "Update student";
        case CommandType::Delete:
            return "Delete student";
    }

    return "Unknown command";
}

int reportError(
    const std::string& operation,
    const std::string& message
) {
    logError(operation + ": " + message);
    return 1;
}

}

int main(int argc, char* argv[]) {
    std::string operation = "Command processing";

    try {
        const std::vector<std::string> arguments(
            argv + 1,
            argv + argc
        );

        const Command command = parseCommandLine(arguments);

        operation = commandName(command.type);

        if (command.type == CommandType::Help) {
            printHelp();
            return 0;
        }

        std::optional<Student> student;
        std::optional<StudentUpdate> update;
        int id = 0;

        switch (command.type) {
            case CommandType::Add:
                student = validateAddCommand(command);
                break;

            case CommandType::Update:
                id = validateStudentId(command);
                update = validateUpdateCommand(command);
                break;

            case CommandType::Delete:
                id = validateStudentId(command);
                break;

            default:
                break;
        }

        DatabaseConfig config;

        try {
            config = loadDatabaseConfig();
        } catch (const std::runtime_error& error) {
            return reportError(operation, error.what());
        }

        Database database(config);

        database.verifyConnection();
        database.initializeSchema();

        switch (command.type) {
            case CommandType::Initialize:
                std::cout << "Student Information System\n";
                std::cout << "Database connection successful.\n";
                std::cout << "Database schema initialized successfully.\n";

                logInfo("Database initialization completed.");
                break;

            case CommandType::Add:
                database.addStudent(*student);

                std::cout << "Student added successfully.\n";

                logInfo("Student creation completed.");
                break;

            case CommandType::List: {
                const auto students = database.listStudents();

                if (students.empty()) {
                    std::cout << "No students found.\n";
                } else {
                    std::cout
                        << "ID\tName\tSurname\tDepartment\tEmail\n";

                    for (const auto& record : students) {
                        std::cout
                            << record.id << '\t'
                            << record.name << '\t'
                            << record.surname << '\t'
                            << record.department << '\t'
                            << record.email << '\n';
                    }
                }

                logInfo(
                    "Student listing completed. Records: " +
                    std::to_string(students.size())
                );

                break;
            }

            case CommandType::Update:
                if (!database.updateStudent(id, *update)) {
                    return reportError(operation, "Student not found.");
                }

                std::cout << "Student updated successfully.\n";

                logInfo("Student update completed.");
                break;

            case CommandType::Delete:
                if (!database.deleteStudent(id)) {
                    return reportError(operation, "Student not found.");
                }

                std::cout << "Student deleted successfully.\n";

                logInfo("Student deletion completed.");
                break;

            case CommandType::Help:
                break;
        }

        return 0;

    } catch (const std::invalid_argument& error) {
        return reportError(operation, error.what());

    } catch (const pqxx::unique_violation&) {
        return reportError(operation, "Student ID already exists.");

    } catch (const pqxx::broken_connection&) {
        return reportError(
            operation,
            "Unable to connect to the database."
        );

    } catch (const pqxx::sql_error&) {
        return reportError(operation, "Database operation failed.");

    } catch (const std::exception&) {
        return reportError(operation, "Unexpected application error.");
    }
}
