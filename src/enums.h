#pragma once

#include <string>
#include <vector>
#include <memory>

enum class TokenType {
    Identifier,
    Keyword,
    Number,
    String,

    Operator,

    LeftParen,
    RightParen,
    LeftBrace,
    RightBrace,
    LeftBracket,
    RightBracket,

    Semicolon,
    Comma,
    Dot,

    EndOfFile,
    Unknown
};

enum class NodeType {
    Program,

    VariableDeclaration,
    LexicalDeclaration,
    VariableDeclarator,

    FunctionDeclaration,
    FunctionExpression,
    ArrowFunctionExpression,

    BlockStatement,
    ReturnStatement,
    ExpressionStatement,

    IfStatement,

    CallExpression,
    Identifier,
    Literal,

    BinaryExpression,
    AssignmentExpression,

    Unknown
};

struct Token {
    TokenType type;
    std::string value;

    size_t start;
    size_t end;
};

struct ASTNode {
    NodeType type;

    size_t start = 0;
    size_t end = 0;

    std::vector<std::unique_ptr<ASTNode>> children;

    virtual ~ASTNode() = default;

    explicit ASTNode(NodeType t) : type(t) {}
};

struct Program : ASTNode {
    Program() : ASTNode(NodeType::Program) {}
};

struct StatementListItem : ASTNode {
    explicit StatementListItem(const NodeType type) : ASTNode(type) {}
};

struct Statement : StatementListItem {
    explicit Statement(NodeType const type) : StatementListItem(type) {}
};

struct Declaration: StatementListItem {
    explicit Declaration(NodeType const type) : StatementListItem(type) {}
};

struct BlockStatement : Statement {
    BlockStatement() : Statement(NodeType::BlockStatement) {}
    void addStatement(std::unique_ptr<StatementListItem> item) {
        children.push_back(std::move(item));
    }
};

struct ReturnStatement : Statement {
    ReturnStatement() : Statement(NodeType::ReturnStatement) {}
};

struct VariableDeclaration : Declaration {
    std::string name;
    VariableDeclaration() : Declaration(NodeType::VariableDeclaration) {}
};

struct LexicalDeclaration : Declaration {
    std::string name;
    LexicalDeclaration() : Declaration(NodeType::LexicalDeclaration) {}
};

struct IfStatement : Statement {
    std::unique_ptr<StatementListItem> condition;

    IfStatement() : Statement(NodeType::IfStatement) {}
};

struct ExpressionStatement : Statement {
    ExpressionStatement() : Statement(NodeType::ExpressionStatement) {}
};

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