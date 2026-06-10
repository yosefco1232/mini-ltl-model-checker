
#include "StateSystem.hpp"

#include <stdexcept>

void StateSystem::addState(const std::string& stateName) {
    if (transitions.find(stateName) == transitions.end()) {
        transitions[stateName] = {};
    }

    if (labels.find(stateName) == labels.end()) {
        labels[stateName] = {};
    }
}
bool StateSystem::hasState(const std::string& stateName) const {
    return transitions.find(stateName) != transitions.end();
}
void StateSystem::addLabel(const std::string& stateName, const std::string& label) {
    addState(stateName);
    labels[stateName].insert(label);
}

void StateSystem::addTransition(const std::string& from, const std::string& to) {
    addState(from);
    addState(to);
    transitions[from].push_back(to);
}

bool StateSystem::hasLabel(const std::string& stateName, const std::string& label) const {
    auto it = labels.find(stateName);

    if (it == labels.end()) {
        return false;
    }

    return it->second.find(label) != it->second.end();
}

const std::vector<std::string>& StateSystem::getSuccessors(const std::string& stateName) const {
    auto it = transitions.find(stateName);

    if (it == transitions.end()) {
        throw std::runtime_error("State not found: " + stateName);
    }

    return it->second;
}

const std::unordered_set<std::string>& StateSystem::getLabels(const std::string& stateName) const {
    auto it = labels.find(stateName);

    if (it == labels.end()) {
        throw std::runtime_error("State not found: " + stateName);
    }

    return it->second;
}

std::vector<std::string> StateSystem::getStates() const {
    std::vector<std::string> result;

    for (const auto& pair : transitions) {
        result.push_back(pair.first);
    }

    return result;
}