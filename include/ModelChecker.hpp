#pragma once

#include "StateSystem.hpp"
#include "LTLFormula.hpp"

#include <string>
#include <vector>
#include <cstddef>

class ModelChecker {
public:
    explicit ModelChecker(const StateSystem& system);

    bool evaluateOnPath(
        const LTLFormula& formula,
        const std::vector<std::string>& path,
        std::size_t position
    ) const;

    bool findViolatingPath(
        const LTLFormula& formula,
        const std::string& startState,
        std::vector<std::string>& counterexample,
        std::size_t maxDepth = 10
    ) const;

private:
    bool dfsFindViolation(
        const LTLFormula& formula,
        const std::string& currentState,
        std::vector<std::string>& currentPath,
        std::vector<std::string>& counterexample,
        std::size_t maxDepth
    ) const;

    const StateSystem& system;
};