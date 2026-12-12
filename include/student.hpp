#pragma once

#include <optional>
#include <string>

struct Student {
    int id;
    std::string name;
    std::string surname;
    std::string department;
    std::string email;
};

struct StudentUpdate {
    std::optional<std::string> name;
    std::optional<std::string> surname;
    std::optional<std::string> department;
    std::optional<std::string> email;
};
