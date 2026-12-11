#pragma once

#include <utility>

#include "ASTNode.h"

struct Expression : ASTNode {
    explicit Expression(NodeType const type) : ASTNode(type) {}
};

struct Identifier : Expression {
    std::string name;
    explicit Identifier(std::string name) : Expression(NodeType::Identifier), name(std::move(name)) {}
};

struct StringLiteral : Expression {
    std::string value;
    explicit StringLiteral(std::string value) : Expression(NodeType::StringLiteral), value(std::move(value)) {}
};

struct NumberLiteral : Expression {
    std::string raw;
    explicit NumberLiteral(std::string raw) : Expression(NodeType::NumberLiteral), raw(std::move(raw)) {}
};

struct BinaryExpression : Expression {
    std::unique_ptr<Expression> left, right;
    std::string op;
    explicit BinaryExpression() : Expression(NodeType::BinaryExpression) {}
};