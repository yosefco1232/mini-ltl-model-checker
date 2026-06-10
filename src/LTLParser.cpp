#include "LTLParser.hpp"

#include <cctype>
#include <stdexcept>

LTLParser::LTLParser(const std::string& input) {
    tokenize(input);
}

LTLFormula LTLParser::parse() {
    LTLFormula formula = parseImplication();

    if (!isAtEnd()) {
        throw std::runtime_error("Unexpected token: " + tokens[current]);
    }

    return formula;
}

void LTLParser::tokenize(const std::string& input) {
    std::size_t i = 0;

    while (i < input.size()) {
        char c = input[i];

        if (std::isspace(static_cast<unsigned char>(c))) {
            ++i;
            continue;
        }

        if (std::isalpha(static_cast<unsigned char>(c))) {
            std::string word;

            while (i < input.size() &&
                   (std::isalnum(static_cast<unsigned char>(input[i])) || input[i] == '_')) {
                word += input[i];
                ++i;
            }

            tokens.push_back(word);
            continue;
        }

        if (c == '-' && i + 1 < input.size() && input[i + 1] == '>') {
            tokens.push_back("->");
            i += 2;
            continue;
        }

        if (c == '&' && i + 1 < input.size() && input[i + 1] == '&') {
            tokens.push_back("&&");
            i += 2;
            continue;
        }

        if (c == '|' && i + 1 < input.size() && input[i + 1] == '|') {
            tokens.push_back("||");
            i += 2;
            continue;
        }

        if (c == '!' || c == '(' || c == ')') {
            tokens.push_back(std::string(1, c));
            ++i;
            continue;
        }

        throw std::runtime_error("Invalid character in formula");
    }
}

LTLFormula LTLParser::parseImplication() {
    LTLFormula left = parseOr();

    if (match("->")) {
        LTLFormula right = parseImplication();
        return LTLFormula::Implies(left, right);
    }

    return left;
}

LTLFormula LTLParser::parseOr() {
    LTLFormula formula = parseAnd();

    while (match("||")) {
        LTLFormula right = parseAnd();
        formula = LTLFormula::Or(formula, right);
    }

    return formula;
}

LTLFormula LTLParser::parseAnd() {
    LTLFormula formula = parseUntil();

    while (match("&&")) {
        LTLFormula right = parseUntil();
        formula = LTLFormula::And(formula, right);
    }

    return formula;
}
LTLFormula LTLParser::parseUntil() {
    LTLFormula formula = parseUnary();

    while (match("U")) {
        LTLFormula right = parseUnary();
        formula = LTLFormula::Until(formula, right);
    }

    return formula;
}

LTLFormula LTLParser::parseUnary() {
    if (match("!")) {
        return LTLFormula::Not(parseUnary());
    }

    if (match("X")) {
        return LTLFormula::Next(parseUnary());
    }

    if (match("F")) {
        return LTLFormula::Eventually(parseUnary());
    }

    if (match("G")) {
        return LTLFormula::Globally(parseUnary());
    }

    return parsePrimary();
}

LTLFormula LTLParser::parsePrimary() {
    if (match("(")) {
        LTLFormula formula = parseImplication();

        if (!match(")")) {
            throw std::runtime_error("Expected closing parenthesis");
        }

        return formula;
    }

    if (isAtEnd()) {
        throw std::runtime_error("Unexpected end of formula");
    }

    std::string name = advance();

    if (name == ")" || name == "->" || name == "&&" || name == "||") {
        throw std::runtime_error("Expected atomic proposition");
    }

    return LTLFormula::atomic(name);
}

bool LTLParser::match(const std::string& token) {
    if (check(token)) {
        advance();
        return true;
    }

    return false;
}

bool LTLParser::check(const std::string& token) const {
    if (isAtEnd()) {
        return false;
    }

    return tokens[current] == token;
}

std::string LTLParser::advance() {
    if (!isAtEnd()) {
        return tokens[current++];
    }

    throw std::runtime_error("Unexpected end of input");
}

bool LTLParser::isAtEnd() const {
    return current >= tokens.size();
}