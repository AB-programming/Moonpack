#pragma once
#include "Declaration.h"

struct ImportDeclaration : Declaration {
    std::string defaultModule;
    std::vector<std::string> modules;
    std::string source;

    explicit ImportDeclaration() : Declaration(NodeType::ImportDeclaration) {}
};