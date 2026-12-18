#pragma once

#include "Statement.h"
#include "Expression.h"
#include "BlockStatement.h"

struct IfStatement : Statement {
    struct Branch {
        std::unique_ptr<Expression> condition;
        std::unique_ptr<BlockStatement> block;

        Branch(std::unique_ptr<Expression> condition, std::unique_ptr<BlockStatement> block)
            : condition(std::move(condition)), block(std::move(block)) {
        }
    };

    std::unique_ptr<Expression> condition;
    std::unique_ptr<BlockStatement> block;
    std::vector<Branch> branches;
    std::unique_ptr<BlockStatement> elseBlock;

    IfStatement() : Statement(NodeType::IfStatement) {}
};
