# Mini LTL Model Checker

A lightweight Linear Temporal Logic (LTL) Model Checker implemented in C++.

This project was developed as a learning and research-oriented implementation of fundamental concepts in Formal Verification, Model Checking, Temporal Logic, and State-Space Exploration.

## Features

* Finite-State Transition Systems
* LTL Formula Representation
* LTL Formula Parsing
* State-Space Exploration
* Counterexample Generation
* Bounded Verification
* Unit Tests

### Supported Operators

| Operator | Meaning     |
| -------- | ----------- |
| !        | Negation    |
| &&       | Conjunction |
| ||       | Disjunction |
| ->       | Implication |
| X        | Next        |
| F        | Eventually  |
| G        | Globally    |
| U        | Until       |

---

## Example Property

```text
G(request -> F grant)
```

Meaning:

Whenever a request occurs, a grant must eventually occur in the future.

---

## Example Input

```text
states:
s0
s1
s2

transitions:
s0 s1
s1 s2
s2 s2

labels:
s1 request

property:
G(request -> F grant)

start:
s0
```

---

## Example Output

```text
Checking property: G(request -> F grant)

Result: VIOLATED

Counterexample:
s0 -> s1 -> s2 -> s2 -> s2 -> s2 -> s2 -> s2
```

---

## Architecture

```text
Input File
    ↓
SystemParser
    ↓
StateSystem
    ↓
LTLParser
    ↓
LTLFormula Tree
    ↓
ModelChecker
    ↓
Counterexample Generation
```

---

## Running

Compile:

```bash
cl /EHsc /std:c++17 /I include src\main.cpp src\StateSystem.cpp src\LTLFormula.cpp src\LTLParser.cpp src\ModelChecker.cpp src\SystemParser.cpp /Fe:mini_ltl_checker.exe
```

Run:

```bash
mini_ltl_checker.exe
```

---

## Tests

Compile:

```bash
cl /EHsc /std:c++17 /I include tests\basic_tests.cpp src\StateSystem.cpp src\LTLFormula.cpp src\ModelChecker.cpp /Fe:mini_ltl_tests.exe
```

Run:

```bash
mini_ltl_tests.exe
```

---

## Future Work

* Full LTL support
* Büchi Automata
* Unbounded Model Checking
* SCC-based cycle detection
* SAT/SMT integration
* CTL support
* Graphical visualization
