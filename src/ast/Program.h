#pragma once

#include "ASTNode.h"

struct Program : ASTNode {
    Program() : ASTNode(NodeType::Program) {}
};