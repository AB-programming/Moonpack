#pragma once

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

    // Literal
    StringLiteral,
    NumberLiteral,

    BinaryExpression,
    AssignmentExpression,

    Unknown
};