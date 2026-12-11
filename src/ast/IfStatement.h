#pragma once

#include "Statement.h"
#include "Expression.h"

struct IfStatement : Statement {
    std::unique_ptr<Expression> condition;

    IfStatement() : Statement(NodeType::IfStatement) {}
};
