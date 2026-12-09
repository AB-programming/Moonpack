#pragma once

#include "Declaration.h"

struct VariableDeclaration : Declaration {
    std::string name;
    VariableDeclaration() : Declaration(NodeType::VariableDeclaration) {}
};
