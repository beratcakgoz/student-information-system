#pragma once

#include <functional>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>

using TestCases = std::map<std::string, std::function<void()>>;

inline void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

template <typename Exception, typename Function>
void expectThrows(Function function) {
    try {
        function();
    } catch (const Exception&) {
        return;
    }

    throw std::runtime_error("Expected exception was not thrown.");
}

inline int runTest(
    int argc,
    char* argv[],
    const TestCases& tests
) {
    if (argc != 2) {
        std::cerr << "A test name is required.\n";
        return 1;
    }

    const auto test = tests.find(argv[1]);

    if (test == tests.end()) {
        std::cerr << "Unknown test name.\n";
        return 1;
    }

    try {
        test->second();

        std::cout << "[PASS] " << test->first << '\n';

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "[FAIL] " << test->first
                  << ": " << error.what() << '\n';

        return 1;
    }
}
