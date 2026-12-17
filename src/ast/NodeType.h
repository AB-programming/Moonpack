#pragma once

enum class NodeType {
    Program,

    VariableDeclaration,
    LexicalDeclaration,
    VariableDeclarator,

    // Delcaration
    FunctionDeclaration,
    ImportDeclaration,
    ExportDeclaration,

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