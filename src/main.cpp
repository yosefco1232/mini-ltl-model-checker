#include "SystemParser.hpp"
#include "LTLParser.hpp"
#include "ModelChecker.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <exception>

void printPath(const std::vector<std::string>& path) {
    for (std::size_t i = 0; i < path.size(); ++i) {
        std::cout << path[i];

        if (i + 1 < path.size()) {
            std::cout << " -> ";
        }
    }

    std::cout << "\n";
}

int main() {
    try {
        SystemParser systemParser;

        SystemSpecification spec =
            systemParser.parseFile("examples/request_grant_fail.txt");

        LTLParser ltlParser(spec.property);
        LTLFormula property = ltlParser.parse();

        ModelChecker checker(spec.system);

        std::vector<std::string> counterexample;

        bool violated = checker.findViolatingPath(
            property,
            spec.startState,
            counterexample,
            8
        );

        std::cout << "Checking property: " << spec.property << "\n";
        std::cout << "Start state: " << spec.startState << "\n\n";

        if (violated) {
            std::cout << "Result: VIOLATED\n";
            std::cout << "Counterexample:\n";
            printPath(counterexample);
        } else {
            std::cout << "Result: SATISFIED up to bounded depth\n";
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}