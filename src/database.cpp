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

void Database::addStudent(const Student& student) {
    pqxx::work transaction(connection_);

    transaction.exec_params(
        "INSERT INTO students (id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.id,
        student.name,
        student.surname,
        student.department,
        student.email
    );

    transaction.commit();
}

std::vector<Student> Database::listStudents() {
    pqxx::work transaction(connection_);

    const auto result = transaction.exec(
        "SELECT id, name, surname, department, email "
        "FROM students ORDER BY id"
    );

    std::vector<Student> students;

    students.reserve(result.size());

    for (const auto& row : result) {
        students.push_back(Student{
            row["id"].as<int>(),
            row["name"].as<std::string>(),
            row["surname"].as<std::string>(),
            row["department"].as<std::string>(),
            row["email"].as<std::string>()
        });
    }

    transaction.commit();

    return students;
}

bool Database::updateStudent(int id, const StudentUpdate& update) {
    if (!update.name && !update.surname &&
        !update.department && !update.email) {
        throw std::invalid_argument("No fields provided for update.");
    }

    pqxx::work transaction(connection_);

    const auto result = transaction.exec_params(
        "UPDATE students SET "
        "name = COALESCE($2::text, name), "
        "surname = COALESCE($3::text, surname), "
        "department = COALESCE($4::text, department), "
        "email = COALESCE($5::text, email) "
        "WHERE id = $1",
        id,
        update.name,
        update.surname,
        update.department,
        update.email
    );

    const bool updated = result.affected_rows() == 1;

    transaction.commit();

    return updated;
}

bool Database::deleteStudent(int id) {
    pqxx::work transaction(connection_);

    const auto result = transaction.exec_params(
        "DELETE FROM students WHERE id = $1",
        id
    );

    const bool deleted = result.affected_rows() == 1;

    transaction.commit();

    return deleted;
}
