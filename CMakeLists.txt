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

include(CTest)

if(BUILD_TESTING)
    add_executable(sis_unit_tests
        tests/unit_tests.cpp
        src/cli.cpp
        src/validation.cpp
    )

    target_include_directories(sis_unit_tests PRIVATE include)
    target_compile_options(
        sis_unit_tests PRIVATE -Wall -Wextra -Wpedantic
    )

    add_executable(sis_integration_tests
        tests/integration_tests.cpp
        src/config.cpp
        src/database.cpp
    )

    target_include_directories(
        sis_integration_tests PRIVATE include
    )

    target_link_libraries(
        sis_integration_tests PRIVATE PkgConfig::PQXX
    )

    target_compile_options(
        sis_integration_tests PRIVATE -Wall -Wextra -Wpedantic
    )

    foreach(test_case IN ITEMS
        parse_help_init
        parse_add
        unknown_command
        invalid_option
        duplicate_option
        missing_value
        valid_student
        invalid_ids
        required_field
        blank_field
        invalid_email
        control_character
        partial_update
        empty_update
    )
        add_test(
            NAME unit.${test_case}
            COMMAND sis_unit_tests ${test_case}
        )

        set_tests_properties(
            unit.${test_case}
            PROPERTIES LABELS unit TIMEOUT 30
        )
    endforeach()

    foreach(test_case IN ITEMS
        connection_schema
        add_list
        list_order
        partial_update
        full_update
        duplicate_rollback
        invalid_id_rollback
        missing_update
        delete_student
        missing_delete
    )
        add_test(
            NAME integration.${test_case}
            COMMAND sis_integration_tests ${test_case}
        )

        set_tests_properties(
            integration.${test_case}
            PROPERTIES LABELS integration
                       RUN_SERIAL TRUE
                       TIMEOUT 30
        )
    endforeach()
endif()
