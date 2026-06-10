#include "LTLFormula.hpp"

#include <stdexcept>

LTLFormula::LTLFormula(LTLType type, std::string name)
    : type(type), name(std::move(name)) {}

LTLFormula LTLFormula::atomic(const std::string& name) {
    return LTLFormula(LTLType::Atomic, name);
}

LTLFormula LTLFormula::Not(const LTLFormula& child) {
    LTLFormula formula(LTLType::Not);
    formula.left = std::make_shared<LTLFormula>(child);
    return formula;
}

LTLFormula LTLFormula::And(const LTLFormula& left, const LTLFormula& right) {
    LTLFormula formula(LTLType::And);
    formula.left = std::make_shared<LTLFormula>(left);
    formula.right = std::make_shared<LTLFormula>(right);
    return formula;
}

LTLFormula LTLFormula::Or(const LTLFormula& left, const LTLFormula& right) {
    LTLFormula formula(LTLType::Or);
    formula.left = std::make_shared<LTLFormula>(left);
    formula.right = std::make_shared<LTLFormula>(right);
    return formula;
}

LTLFormula LTLFormula::Implies(const LTLFormula& left, const LTLFormula& right) {
    LTLFormula formula(LTLType::Implies);
    formula.left = std::make_shared<LTLFormula>(left);
    formula.right = std::make_shared<LTLFormula>(right);
    return formula;
}

LTLFormula LTLFormula::Next(const LTLFormula& child) {
    LTLFormula formula(LTLType::Next);
    formula.left = std::make_shared<LTLFormula>(child);
    return formula;
}

LTLFormula LTLFormula::Eventually(const LTLFormula& child) {
    LTLFormula formula(LTLType::Eventually);
    formula.left = std::make_shared<LTLFormula>(child);
    return formula;
}

LTLFormula LTLFormula::Globally(const LTLFormula& child) {
    LTLFormula formula(LTLType::Globally);
    formula.left = std::make_shared<LTLFormula>(child);
    return formula;
}
LTLFormula LTLFormula::Until(const LTLFormula& left, const LTLFormula& right) {
    LTLFormula formula(LTLType::Until);
    formula.left = std::make_shared<LTLFormula>(left);
    formula.right = std::make_shared<LTLFormula>(right);
    return formula;
}

LTLType LTLFormula::getType() const {
    return type;
}

const std::string& LTLFormula::getName() const {
    return name;
}

const LTLFormula& LTLFormula::getLeft() const {
    if (!left) {
        throw std::runtime_error("Formula has no left child");
    }
    return *left;
}

const LTLFormula& LTLFormula::getRight() const {
    if (!right) {
        throw std::runtime_error("Formula has no right child");
    }
    return *right;
}