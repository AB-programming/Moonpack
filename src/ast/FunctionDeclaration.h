#pragma once

#include "BlockStatement.h"
#include "Declaration.h"

struct FunctionDeclaration : Declaration {
    std::string name;
    std::vector<std::string> params;

    [[nodiscard]] BlockStatement* body() const {
        if (children.empty()) {
            return nullptr;
        }

        return dynamic_cast<BlockStatement *>(children[0].get());
    }

    void setBody(std::unique_ptr<BlockStatement> body) {
        children.push_back(std::move(body));
    }

    FunctionDeclaration() : Declaration(NodeType::FunctionDeclaration) {}
};
