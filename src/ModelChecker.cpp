#include "ModelChecker.hpp"

#include <stdexcept>

ModelChecker::ModelChecker(const StateSystem& system)
    : system(system) {}

bool ModelChecker::evaluateOnPath(
    const LTLFormula& formula,
    const std::vector<std::string>& path,
    std::size_t position
) const {
    if (position >= path.size()) {
        return false;
    }

    switch (formula.getType()) {
        case LTLType::Atomic:
            return system.hasLabel(path[position], formula.getName());

        case LTLType::Not:
            return !evaluateOnPath(formula.getLeft(), path, position);

        case LTLType::And:
            return evaluateOnPath(formula.getLeft(), path, position) &&
                   evaluateOnPath(formula.getRight(), path, position);

        case LTLType::Or:
            return evaluateOnPath(formula.getLeft(), path, position) ||
                   evaluateOnPath(formula.getRight(), path, position);

        case LTLType::Implies:
            return !evaluateOnPath(formula.getLeft(), path, position) ||
                    evaluateOnPath(formula.getRight(), path, position);

        case LTLType::Next:
            if (position + 1 >= path.size()) {
                return false;
            }
            return evaluateOnPath(formula.getLeft(), path, position + 1);

        case LTLType::Eventually:
            for (std::size_t i = position; i < path.size(); ++i) {
                if (evaluateOnPath(formula.getLeft(), path, i)) {
                    return true;
                }
            }
            return false;

        case LTLType::Globally:
            for (std::size_t i = position; i < path.size(); ++i) {
                if (!evaluateOnPath(formula.getLeft(), path, i)) {
                    return false;
                }
            }
            return true;

        case LTLType::Until:
            for (std::size_t i = position; i < path.size(); ++i) {
                if (evaluateOnPath(formula.getRight(), path, i)) {
                    for (std::size_t j = position; j < i; ++j) {
                        if (!evaluateOnPath(formula.getLeft(), path, j)) {
                            return false;
                        }
                 }
            return true;
            }
         }
    return false;
            
    }

    throw std::runtime_error("Unknown LTL formula type");
}

bool ModelChecker::findViolatingPath(
    const LTLFormula& formula,
    const std::string& startState,
    std::vector<std::string>& counterexample,
    std::size_t maxDepth
) const {
    if (!system.hasState(startState)) {
        throw std::runtime_error("Start state not found: " + startState);
    }

    std::vector<std::string> currentPath;
    counterexample.clear();

    return dfsFindViolation(
        formula,
        startState,
        currentPath,
        counterexample,
        maxDepth
    );
}

bool ModelChecker::dfsFindViolation(
    const LTLFormula& formula,
    const std::string& currentState,
    std::vector<std::string>& currentPath,
    std::vector<std::string>& counterexample,
    std::size_t maxDepth
) const {
    currentPath.push_back(currentState);

    if (currentPath.size() >= maxDepth) {
        bool satisfied = evaluateOnPath(formula, currentPath, 0);

        if (!satisfied) {
            counterexample = currentPath;
            currentPath.pop_back();
            return true;
        }

        currentPath.pop_back();
        return false;
    }

    const auto& successors = system.getSuccessors(currentState);

    if (successors.empty()) {
        bool satisfied = evaluateOnPath(formula, currentPath, 0);

        if (!satisfied) {
            counterexample = currentPath;
            currentPath.pop_back();
            return true;
        }

        currentPath.pop_back();
        return false;
    }

    for (const auto& successor : successors) {
        if (dfsFindViolation(formula, successor, currentPath, counterexample, maxDepth)) {
            currentPath.pop_back();
            return true;
        }
    }

    currentPath.pop_back();
    return false;
}