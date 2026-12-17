#pragma once
#include "Declaration.h"

struct ExportDeclaration : Declaration {
    explicit ExportDeclaration() : Declaration(NodeType::ExportDeclaration) {}

    void setDeclaration(std::unique_ptr<Declaration> declaration) {
        children.push_back(std::move(declaration));
    }

    [[nodiscard]] Declaration* declaration() const {
        return children.empty() ? nullptr : dynamic_cast<Declaration*>(children[0].get());
    }
};