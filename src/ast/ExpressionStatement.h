#pragma once

#include "Statement.h"

struct ExpressionStatement : Statement {
    ExpressionStatement(NodeType const type) : Statement(type) {}
};
