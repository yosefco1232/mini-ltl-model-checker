#pragma once

#include <memory>
#include <string>

enum class LTLType {
    Atomic,
    Not,
    And,
    Or,
    Implies,
    Next,
    Eventually,
    Globally,
    Until
};

class LTLFormula {
public:
static LTLFormula Until(const LTLFormula& left, const LTLFormula& right);
    static LTLFormula atomic(const std::string& name);
    static LTLFormula Not(const LTLFormula& child);
    static LTLFormula And(const LTLFormula& left, const LTLFormula& right);
    static LTLFormula Or(const LTLFormula& left, const LTLFormula& right);
    static LTLFormula Implies(const LTLFormula& left, const LTLFormula& right);
    static LTLFormula Next(const LTLFormula& child);
    static LTLFormula Eventually(const LTLFormula& child);
    static LTLFormula Globally(const LTLFormula& child);

    LTLType getType() const;
    const std::string& getName() const;
    const LTLFormula& getLeft() const;
    const LTLFormula& getRight() const;

private:
    LTLFormula(LTLType type, std::string name = "");

    LTLType type;
    std::string name;

    std::shared_ptr<LTLFormula> left;
    std::shared_ptr<LTLFormula> right;
};