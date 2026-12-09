#pragma once

#include "ASTNode.h"

struct Expression : ASTNode {
    explicit Expression(NodeType const type) : ASTNode(type) {}
};
