#pragma once

#include "NodeType.h"

#include <string>
#include <vector>
#include <memory>

struct ASTNode {
    NodeType type;

    size_t start = 0;
    size_t end = 0;

    std::vector<std::unique_ptr<ASTNode>> children;

    virtual ~ASTNode() = default;

    explicit ASTNode(NodeType const type) : type(type) {}
};