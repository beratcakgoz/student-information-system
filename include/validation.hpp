#pragma once

#include "cli.hpp"
#include "student.hpp"

int validateStudentId(const Command& command);
Student validateAddCommand(const Command& command);
StudentUpdate validateUpdateCommand(const Command& command);
