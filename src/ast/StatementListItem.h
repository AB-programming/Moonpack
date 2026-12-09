#pragma once

#include "ASTNode.h"

struct StatementListItem : ASTNode {
    explicit StatementListItem(const NodeType type) : ASTNode(type) {}
};