#include "cli.hpp"

#include <algorithm>
#include <stdexcept>

namespace {

CommandType parseCommandType(const std::string& value) {
    if (value == "init") {
        return CommandType::Initialize;
    }

    if (value == "help" || value == "--help" || value == "-h") {
        return CommandType::Help;
    }

    if (value == "add") {
        return CommandType::Add;
    }

    if (value == "list") {
        return CommandType::List;
    }

    if (value == "update") {
        return CommandType::Update;
    }

    if (value == "delete") {
        return CommandType::Delete;
    }

    throw std::invalid_argument(
        "Unknown command. Use --help for available commands."
    );
}

std::vector<std::string> allowedOptions(CommandType type) {
    switch (type) {
        case CommandType::Add:
        case CommandType::Update:
            return {
                "--id",
                "--name",
                "--surname",
                "--dept",
                "--email"
            };

        case CommandType::Delete:
            return {"--id"};

        default:
            return {};
    }
}

}

Command parseCommandLine(const std::vector<std::string>& arguments) {
    if (arguments.empty()) {
        return Command{CommandType::Initialize, {}};
    }

    Command command{parseCommandType(arguments.front()), {}};

    const auto allowed = allowedOptions(command.type);

    for (std::size_t i = 1; i < arguments.size(); i += 2) {
        const auto& option = arguments[i];

        if (std::find(allowed.begin(), allowed.end(), option) ==
            allowed.end()) {
            throw std::invalid_argument(
                "Invalid option for the selected command."
            );
        }

        if (command.options.count(option) != 0) {
            throw std::invalid_argument(
                "Duplicate option: " + option
            );
        }

        if (i + 1 >= arguments.size() ||
            arguments[i + 1].rfind("--", 0) == 0) {
            throw std::invalid_argument(
                "Missing value for option: " + option
            );
        }

        command.options.emplace(option, arguments[i + 1]);
    }

    return command;
}
