#pragma once

#include "Statement.h"

struct ExpressionStatement : Statement {
    std::unique_ptr<Expression> expression;

    ExpressionStatement() : Statement(NodeType::ExpressionStatement) {}
};
