#pragma once

#include "Expression.h"
#include "Statement.h"

struct ReturnStatement : Statement {
    std::unique_ptr<Expression> argument;

    ReturnStatement() : Statement(NodeType::ReturnStatement) {}
};
