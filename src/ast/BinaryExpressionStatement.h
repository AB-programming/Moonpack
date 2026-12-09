#pragma once

#include "ExpressionStatement.h"

struct BinaryExpressionStatement : ExpressionStatement {
    std::string left;
    std::string right;
    std::string op;
    BinaryExpressionStatement() : ExpressionStatement(NodeType::BinaryExpression) {}
};
