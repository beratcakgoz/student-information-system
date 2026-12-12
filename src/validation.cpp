#include "validation.hpp"

#include <algorithm>
#include <charconv>
#include <regex>
#include <stdexcept>
#include <system_error>

namespace {

const std::string& requireOption(
    const Command& command,
    const std::string& option
) {
    const auto iterator = command.options.find(option);

    if (iterator == command.options.end()) {
        throw std::invalid_argument(
            "Required option missing: " + option
        );
    }

    return iterator->second;
}

void validateText(
    const std::string& value,
    const std::string& field
) {
    if (value.empty() ||
        value.find_first_not_of(' ') == std::string::npos) {
        throw std::invalid_argument(
            field + " cannot be empty."
        );
    }

    const bool containsControlCharacter = std::any_of(
        value.begin(),
        value.end(),
        [](unsigned char character) {
            return character < 32 || character == 127;
        }
    );

    if (containsControlCharacter) {
        throw std::invalid_argument(
            field + " contains invalid characters."
        );
    }
}

void validateEmail(const std::string& email) {
    validateText(email, "Email");

    static const std::regex pattern(
        R"([A-Za-z0-9_+%-]+(\.[A-Za-z0-9_+%-]+)*@[A-Za-z0-9]([A-Za-z0-9-]*[A-Za-z0-9])?(\.[A-Za-z0-9]([A-Za-z0-9-]*[A-Za-z0-9])?)+)"
    );

    if (email.size() > 254 ||
        !std::regex_match(email, pattern)) {
        throw std::invalid_argument(
            "Invalid email address."
        );
    }
}

}

int validateStudentId(const Command& command) {
    const auto& value = requireOption(command, "--id");

    int id = 0;

    const auto result = std::from_chars(
        value.data(),
        value.data() + value.size(),
        id
    );

    if (result.ec != std::errc{} ||
        result.ptr != value.data() + value.size() ||
        id <= 0) {
        throw std::invalid_argument(
            "Student ID must be a positive integer."
        );
    }

    return id;
}

Student validateAddCommand(const Command& command) {
    Student student{
        validateStudentId(command),
        requireOption(command, "--name"),
        requireOption(command, "--surname"),
        requireOption(command, "--dept"),
        requireOption(command, "--email")
    };

    validateText(student.name, "Name");
    validateText(student.surname, "Surname");
    validateText(student.department, "Department");
    validateEmail(student.email);

    return student;
}

StudentUpdate validateUpdateCommand(const Command& command) {
    StudentUpdate update;

    if (command.options.count("--name") != 0) {
        update.name = command.options.at("--name");
        validateText(*update.name, "Name");
    }

    if (command.options.count("--surname") != 0) {
        update.surname = command.options.at("--surname");
        validateText(*update.surname, "Surname");
    }

    if (command.options.count("--dept") != 0) {
        update.department = command.options.at("--dept");
        validateText(*update.department, "Department");
    }

    if (command.options.count("--email") != 0) {
        update.email = command.options.at("--email");
        validateEmail(*update.email);
    }

    if (!update.name && !update.surname &&
        !update.department && !update.email) {
        throw std::invalid_argument(
            "At least one field must be provided for update."
        );
    }

    return update;
}
