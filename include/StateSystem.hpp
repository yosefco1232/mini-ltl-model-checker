#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

class StateSystem {
public:
    void addState(const std::string& stateName);
    void addLabel(const std::string& stateName, const std::string& label);
    void addTransition(const std::string& from, const std::string& to);
    bool hasState(const std::string& stateName) const;
    bool hasLabel(const std::string& stateName, const std::string& label) const;

    const std::vector<std::string>& getSuccessors(const std::string& stateName) const;
    const std::unordered_set<std::string>& getLabels(const std::string& stateName) const;

    std::vector<std::string> getStates() const;

private:
    std::unordered_map<std::string, std::vector<std::string>> transitions;
    std::unordered_map<std::string, std::unordered_set<std::string>> labels;
};