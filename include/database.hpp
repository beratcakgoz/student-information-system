#pragma once

#include "config.hpp"
#include "student.hpp"

#include <pqxx/pqxx>
#include <vector>

class Database {
public:
    explicit Database(const DatabaseConfig& config);

    void verifyConnection();
    void initializeSchema();
    void addStudent(const Student& student);
    std::vector<Student> listStudents();
    bool updateStudent(int id, const StudentUpdate& update);
    bool deleteStudent(int id);

private:
    pqxx::connection connection_;
};
