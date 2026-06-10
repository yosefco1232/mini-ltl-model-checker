#pragma once

#include "SystemSpecification.hpp"

#include <string>

class SystemParser {
public:
    SystemSpecification parseFile(const std::string& filename) const;
};