#include "StateSystem.hpp"
#include "LTLFormula.hpp"
#include "ModelChecker.hpp"

#include <iostream>
#include <vector>
#include <string>

bool testEventually() {
    StateSystem system;

    system.addState("s0");
    system.addState("s1");

    system.addLabel("s1", "grant");

    std::vector<std::string> path = {
        "s0",
        "s1"
    };

    ModelChecker checker(system);

    LTLFormula property =
        LTLFormula::Eventually(
            LTLFormula::atomic("grant")
        );

    return checker.evaluateOnPath(
        property,
        path,
        0
    );
}

bool testGlobally() {
    StateSystem system;

    system.addState("s0");
    system.addState("s1");

    system.addLabel("s0", "safe");
    system.addLabel("s1", "safe");

    std::vector<std::string> path = {
        "s0",
        "s1"
    };

    ModelChecker checker(system);

    LTLFormula property =
        LTLFormula::Globally(
            LTLFormula::atomic("safe")
        );

    return checker.evaluateOnPath(
        property,
        path,
        0
    );
}

bool testNext() {
    StateSystem system;

    system.addState("s0");
    system.addState("s1");

    system.addLabel("s1", "request");

    std::vector<std::string> path = {
        "s0",
        "s1"
    };

    ModelChecker checker(system);

    LTLFormula property =
        LTLFormula::Next(
            LTLFormula::atomic("request")
        );

    return checker.evaluateOnPath(
        property,
        path,
        0
    );
}

bool testUntil() {
    StateSystem system;

    system.addState("s0");
    system.addState("s1");
    system.addState("s2");

    system.addLabel("s0", "request");
    system.addLabel("s1", "request");
    system.addLabel("s2", "grant");

    std::vector<std::string> path = {
        "s0",
        "s1",
        "s2"
    };

    ModelChecker checker(system);

    LTLFormula property =
        LTLFormula::Until(
            LTLFormula::atomic("request"),
            LTLFormula::atomic("grant")
        );

    return checker.evaluateOnPath(
        property,
        path,
        0
    );
}

bool testRequestGrantProperty() {
    StateSystem system;

    system.addState("s0");
    system.addState("s1");
    system.addState("s2");

    system.addLabel("s1", "request");
    system.addLabel("s2", "grant");

    std::vector<std::string> path = {
        "s0",
        "s1",
        "s2"
    };

    ModelChecker checker(system);

    LTLFormula property =
        LTLFormula::Globally(
            LTLFormula::Implies(
                LTLFormula::atomic("request"),
                LTLFormula::Eventually(
                    LTLFormula::atomic("grant")
                )
            )
        );

    return checker.evaluateOnPath(
        property,
        path,
        0
    );
}

int main() {
    int passed = 0;
    int total = 5;

    if (testEventually()) {
        ++passed;
        std::cout << "[PASS] Eventually\n";
    }
    else {
        std::cout << "[FAIL] Eventually\n";
    }

    if (testGlobally()) {
        ++passed;
        std::cout << "[PASS] Globally\n";
    }
    else {
        std::cout << "[FAIL] Globally\n";
    }

    if (testNext()) {
        ++passed;
        std::cout << "[PASS] Next\n";
    }
    else {
        std::cout << "[FAIL] Next\n";
    }

    if (testUntil()) {
        ++passed;
        std::cout << "[PASS] Until\n";
    }
    else {
        std::cout << "[FAIL] Until\n";
    }

    if (testRequestGrantProperty()) {
        ++passed;
        std::cout << "[PASS] Request -> Eventually Grant\n";
    }
    else {
        std::cout << "[FAIL] Request -> Eventually Grant\n";
    }

    std::cout << "\n";
    std::cout << "Passed "
              << passed
              << " / "
              << total
              << " tests.\n";

    return passed == total ? 0 : 1;
}