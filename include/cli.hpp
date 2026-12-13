#pragma once

#include <map>
#include <string>
#include <vector>

enum class CommandType {
    Initialize,
    Help,
    Add,
    List,
    Update,
    Delete
};

struct Command {
    CommandType type;
    std::map<std::string, std::string> options;
};

Command parseCommandLine(const std::vector<std::string>& arguments);
