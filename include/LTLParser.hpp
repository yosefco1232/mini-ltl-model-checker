#pragma once

#include "LTLFormula.hpp"

#include <string>
#include <vector>

class LTLParser {
public:
    explicit LTLParser(const std::string& input);

    LTLFormula parse();
   
private:
    std::vector<std::string> tokens;
    std::size_t current = 0;

    void tokenize(const std::string& input);

    LTLFormula parseImplication();
    LTLFormula parseOr();
    LTLFormula parseAnd();
    LTLFormula parseUntil();
    LTLFormula parseUnary();
    LTLFormula parsePrimary();

    bool match(const std::string& token);
    bool check(const std::string& token) const;
    std::string advance();
    bool isAtEnd() const;
};