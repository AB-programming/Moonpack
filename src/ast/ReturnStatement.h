#pragma once

#include "Statement.h"

struct ReturnStatement : Statement {
    ReturnStatement() : Statement(NodeType::ReturnStatement) {}
};
