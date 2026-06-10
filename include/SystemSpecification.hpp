#pragma once

#include "StateSystem.hpp"

#include <string>

struct SystemSpecification {
    StateSystem system;
    std::string property;
    std::string startState;
};