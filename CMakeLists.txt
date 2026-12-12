cmake_minimum_required(VERSION 3.16)

project(StudentInformationSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_executable(sis
    src/main.cpp
    src/config.cpp
    src/database.cpp
    src/cli.cpp
    src/validation.cpp
    src/logger.cpp
)

target_include_directories(sis PRIVATE include)

target_link_libraries(sis PRIVATE PkgConfig::PQXX)

target_compile_options(sis PRIVATE -Wall -Wextra -Wpedantic)
