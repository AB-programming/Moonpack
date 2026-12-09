#pragma once

#include "Statement.h"

struct BlockStatement : Statement {
    BlockStatement() : Statement(NodeType::BlockStatement) {}
    void addStatement(std::unique_ptr<StatementListItem> item) {
        children.push_back(std::move(item));
    }
};
