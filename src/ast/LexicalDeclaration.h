#pragma once

#include "Declaration.h"

struct LexicalDeclaration : Declaration {
    std::string name;
    LexicalDeclaration() : Declaration(NodeType::LexicalDeclaration) {}
};
