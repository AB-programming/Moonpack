#pragma once

#include "Statement.h"
#include "Expression.h"

struct ExpressionStatement : Statement {
    std::unique_ptr<Expression> expression;

    ExpressionStatement() : Statement(NodeType::ExpressionStatement) {}
};
