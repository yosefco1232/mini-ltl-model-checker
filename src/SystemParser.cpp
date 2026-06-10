#include "SystemParser.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

SystemSpecification SystemParser::parseFile(
    const std::string& filename
) const
{
    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error(
            "Unable to open file: " + filename
        );
    }

    SystemSpecification spec;

    enum class Section {
        None,
        States,
        Transitions,
        Labels,
        Property,
        Start
    };

    Section section = Section::None;

    std::string line;

    while (std::getline(file, line)) {

        if (line.empty()) {
            continue;
        }

        if (line == "states:") {
            section = Section::States;
            continue;
        }

        if (line == "transitions:") {
            section = Section::Transitions;
            continue;
        }

        if (line == "labels:") {
            section = Section::Labels;
            continue;
        }

        if (line == "property:") {
            section = Section::Property;
            continue;
        }

        if (line == "start:") {
            section = Section::Start;
            continue;
        }

        switch (section) {

        case Section::States:
            spec.system.addState(line);
            break;

        case Section::Transitions:
        {
            std::stringstream ss(line);

            std::string from;
            std::string to;

            ss >> from >> to;

            spec.system.addTransition(from, to);
            break;
        }

        case Section::Labels:
        {
            std::stringstream ss(line);

            std::string state;
            std::string label;

            ss >> state >> label;

            spec.system.addLabel(state, label);
            break;
        }

        case Section::Property:
            spec.property = line;
            break;

        case Section::Start:
            spec.startState = line;
            break;

        default:
            break;
        }
    }

    return spec;
}