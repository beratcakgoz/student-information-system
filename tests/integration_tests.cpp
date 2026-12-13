#include "config.hpp"
#include "database.hpp"
#include "test_support.hpp"

#include <algorithm>
#include <cstdlib>
#include <string>

namespace {

Student sampleStudent(int id) {
    return Student{
        id,
        "John",
        "O'Neil",
        "CSE",
        "john@school.edu"
    };
}

Student findStudent(Database& database, int id) {
    const auto students = database.listStudents();

    for (const auto& student : students) {
        if (student.id == id) {
            return student;
        }
    }

    throw std::runtime_error("Expected student was not found.");
}

bool containsStudent(Database& database, int id) {
    const auto students = database.listStudents();

    return std::any_of(
        students.begin(),
        students.end(),
        [id](const Student& student) {
            return student.id == id;
        }
    );
}

}

int main(int argc, char* argv[]) {
    try {
        const auto config = loadDatabaseConfig();

        const char* mode = std::getenv("SIS_TEST_MODE");

        require(
            mode != nullptr &&
            std::string(mode) == "1" &&
            config.database == "sis_test_db",
            "Integration tests require an isolated test database."
        );

        Database database(config);

        database.initializeSchema();

        const TestCases tests{
            {"connection_schema", [&] {
                database.verifyConnection();
                database.initializeSchema();
                database.listStudents();
            }},

            {"add_list", [&] {
                const auto expected = sampleStudent(2101);

                database.addStudent(expected);

                const auto actual = findStudent(database, 2101);

                require(
                    actual.id == expected.id &&
                    actual.name == expected.name &&
                    actual.surname == expected.surname &&
                    actual.department == expected.department &&
                    actual.email == expected.email,
                    "Inserted student data does not match."
                );
            }},

            {"list_order", [&] {
                database.addStudent(sampleStudent(2202));
                database.addStudent(sampleStudent(2201));

                const auto students = database.listStudents();

                require(
                    containsStudent(database, 2201) &&
                    containsStudent(database, 2202),
                    "Inserted students were not found."
                );

                require(
                    std::is_sorted(
                        students.begin(),
                        students.end(),
                        [](const Student& first,
                           const Student& second) {
                            return first.id < second.id;
                        }
                    ),
                    "Students are not ordered by ID."
                );
            }},

            {"partial_update", [&] {
                database.addStudent(sampleStudent(2301));

                StudentUpdate update;
                update.email = "updated@school.edu";

                require(
                    database.updateStudent(2301, update),
                    "Student update failed."
                );

                const auto student = findStudent(database, 2301);

                require(
                    student.email == "updated@school.edu" &&
                    student.name == "John" &&
                    student.surname == "O'Neil" &&
                    student.department == "CSE",
                    "Partial update changed unexpected fields."
                );
            }},

            {"full_update", [&] {
                database.addStudent(sampleStudent(2401));

                StudentUpdate update;

                update.name = "Ali";
                update.surname = "Yilmaz";
                update.department = "EEE";
                update.email = "ali@school.edu";

                require(
                    database.updateStudent(2401, update),
                    "Full update failed."
                );

                const auto student = findStudent(database, 2401);

                require(
                    student.name == "Ali" &&
                    student.surname == "Yilmaz" &&
                    student.department == "EEE" &&
                    student.email == "ali@school.edu",
                    "Updated student information is incorrect."
                );
            }},

            {"duplicate_rollback", [&] {
                database.addStudent(sampleStudent(2501));

                auto duplicate = sampleStudent(2501);
                duplicate.name = "Duplicate";

                expectThrows<pqxx::unique_violation>([&] {
                    database.addStudent(duplicate);
                });

                require(
                    findStudent(database, 2501).name == "John",
                    "Failed transaction changed existing data."
                );

                database.addStudent(sampleStudent(2502));

                require(
                    containsStudent(database, 2502),
                    "Database operation failed after rollback."
                );
            }},

            {"invalid_id_rollback", [&] {
                expectThrows<pqxx::check_violation>([&] {
                    database.addStudent(sampleStudent(0));
                });

                require(
                    !containsStudent(database, 0),
                    "Invalid student was inserted."
                );

                database.addStudent(sampleStudent(2601));

                require(
                    containsStudent(database, 2601),
                    "Database operation failed after rollback."
                );
            }},

            {"missing_update", [&] {
                StudentUpdate update;
                update.name = "Test";

                require(
                    !database.updateStudent(2701, update),
                    "Nonexistent student was updated."
                );
            }},

            {"delete_student", [&] {
                database.addStudent(sampleStudent(2801));

                require(
                    database.deleteStudent(2801),
                    "Student deletion failed."
                );

                require(
                    !containsStudent(database, 2801),
                    "Deleted student still exists."
                );
            }},

            {"missing_delete", [&] {
                require(
                    !database.deleteStudent(2901),
                    "Nonexistent student deletion succeeded."
                );
            }}
        };

        return runTest(argc, argv, tests);

    } catch (const std::exception& error) {
        std::cerr << "[FAIL] Test setup: "
                  << error.what() << '\n';

        return 1;
    }
}
