#include "cli.hpp"
#include "validation.hpp"
#include "test_support.hpp"

namespace {

Command validAddCommand() {
    return parseCommandLine({
        "add",
        "--id", "1001",
        "--name", "Ali",
        "--surname", "Yilmaz",
        "--dept", "CSE",
        "--email", "ali@school.edu"
    });
}

}

int main(int argc, char* argv[]) {
    const TestCases tests{
        {"parse_help_init", [] {
            require(
                parseCommandLine({"--help"}).type ==
                    CommandType::Help,
                "Help command was not recognized."
            );

            require(
                parseCommandLine({}).type ==
                    CommandType::Initialize,
                "Default initialization was not recognized."
            );
        }},

        {"parse_add", [] {
            const auto command = validAddCommand();

            require(command.type == CommandType::Add,
                    "Incorrect command type.");

            require(command.options.size() == 5,
                    "Incorrect option count.");

            require(command.options.at("--id") == "1001",
                    "Incorrect student ID.");
        }},

        {"unknown_command", [] {
            expectThrows<std::invalid_argument>([] {
                parseCommandLine({"unknown"});
            });
        }},

        {"invalid_option", [] {
            expectThrows<std::invalid_argument>([] {
                parseCommandLine({"list", "--id", "1001"});
            });
        }},

        {"duplicate_option", [] {
            expectThrows<std::invalid_argument>([] {
                parseCommandLine({
                    "delete",
                    "--id", "1001",
                    "--id", "1002"
                });
            });
        }},

        {"missing_value", [] {
            expectThrows<std::invalid_argument>([] {
                parseCommandLine({"delete", "--id"});
            });
        }},

        {"valid_student", [] {
            const auto student =
                validateAddCommand(validAddCommand());

            require(
                student.id == 1001 &&
                student.name == "Ali" &&
                student.surname == "Yilmaz" &&
                student.department == "CSE" &&
                student.email == "ali@school.edu",
                "Valid student information was not preserved."
            );
        }},

        {"invalid_ids", [] {
            for (const auto& value : {
                "0", "-1", "abc", "12abc", "",
                "999999999999999999999"
            }) {
                expectThrows<std::invalid_argument>([&] {
                    validateStudentId(
                        parseCommandLine({
                            "delete", "--id", value
                        })
                    );
                });
            }
        }},

        {"required_field", [] {
            auto command = validAddCommand();

            command.options.erase("--email");

            expectThrows<std::invalid_argument>([&] {
                validateAddCommand(command);
            });
        }},

        {"blank_field", [] {
            auto command = validAddCommand();

            command.options["--name"] = "   ";

            expectThrows<std::invalid_argument>([&] {
                validateAddCommand(command);
            });
        }},

        {"invalid_email", [] {
            for (const auto& email : {
                "invalid", "ali@", "@school.edu",
                "ali@school", "ali..test@school.edu"
            }) {
                auto command = validAddCommand();

                command.options["--email"] = email;

                expectThrows<std::invalid_argument>([&] {
                    validateAddCommand(command);
                });
            }
        }},

        {"control_character", [] {
            auto command = validAddCommand();

            command.options["--name"] = "Ali\nTest";

            expectThrows<std::invalid_argument>([&] {
                validateAddCommand(command);
            });
        }},

        {"partial_update", [] {
            const auto command = parseCommandLine({
                "update",
                "--id", "1001",
                "--email", "updated@school.edu"
            });

            const auto update = validateUpdateCommand(command);

            require(validateStudentId(command) == 1001,
                    "Incorrect update ID.");

            require(
                update.email.has_value() &&
                *update.email == "updated@school.edu",
                "Incorrect updated email."
            );

            require(
                !update.name &&
                !update.surname &&
                !update.department,
                "Unspecified fields should remain unchanged."
            );
        }},

        {"empty_update", [] {
            expectThrows<std::invalid_argument>([] {
                validateUpdateCommand(
                    parseCommandLine({
                        "update", "--id", "1001"
                    })
                );
            });
        }}
    };

    return runTest(argc, argv, tests);
}
