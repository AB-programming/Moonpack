#pragma once

#include "Expression.h"

struct CallExpression : Expression {
    std::unique_ptr<Expression> callee;
    std::vector<std::unique_ptr<Expression>> arguments;

    explicit CallExpression() : Expression(NodeType::CallExpression) {}
};