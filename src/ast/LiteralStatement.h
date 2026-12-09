#pragma once

#include "ExpressionStatement.h"

struct LiteralStatement : ExpressionStatement {
    std::string value;

    LiteralStatement() : ExpressionStatement(NodeType::StringLiteral) {}
};
