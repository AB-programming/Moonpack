#pragma once

#include "Statement.h"

struct IfStatement : Statement {
    std::unique_ptr<StatementListItem> condition;

    IfStatement() : Statement(NodeType::IfStatement) {}
};
