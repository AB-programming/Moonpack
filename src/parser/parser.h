#pragma once

#include "../ast/Token.h"
#include "../ast/Statement.h"
#include "../ast/BlockStatement.h"
#include "../ast/IfStatement.h"
#include "../ast/ExpressionStatement.h"
#include "../ast/CallExpression.h"
#include "../ast/ReturnStatement.h"
#include "../ast/FunctionDeclaration.h"
#include "../ast/ImportDeclaration.h"
#include "../ast/ExportDeclaration.h"
#include "../ast/Program.h"

#include <vector>
#include <memory>


class Parser {
private:
    std::vector<Token> tokens;
    size_t pos = 0;

    Token& current();

    Token peek(int step = 0);

    Token advance();

    bool match(TokenType type);

    Token consume(TokenType type);
public:
    explicit Parser(std::vector<Token> t) : tokens(std::move(t)) {}

    bool isDeclaration();

    std::unique_ptr<Expression> parseNud();

    std::unique_ptr<Expression> parseExpression(int minBp = 0);

    std::unique_ptr<CallExpression> parseCallExpression(std::unique_ptr<Expression> callee);

    std::unique_ptr<Statement> parseStatement();

    std::unique_ptr<BlockStatement> parseBlockStatement();

    std::unique_ptr<IfStatement> parseIfStatement();

    std::unique_ptr<ExpressionStatement> parseExpressionStatement();

    std::unique_ptr<ReturnStatement> parseReturnStatement();

    std::unique_ptr<ImportDeclaration> parseImportDeclaration();

    std::unique_ptr<ExportDeclaration> parseExportDeclaration();

    std::unique_ptr<FunctionDeclaration> parseFunctionDeclaration();

    std::unique_ptr<Declaration> parseDeclaration();

    std::unique_ptr<StatementListItem> parseStatementListItem();

    std::unique_ptr<Program> parseProgram();
};