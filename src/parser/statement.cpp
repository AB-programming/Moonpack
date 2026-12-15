#include "parser.h"

#include <functional>
#include <unordered_map>
#include <variant>
#include <stdexcept>

std::unique_ptr<BlockStatement> Parser::parseBlockStatement() {
    consume(TokenType::LeftBrace);

    auto *block = new BlockStatement();

    while (current().type != TokenType::RightBrace) {
        if (current().type == TokenType::EndOfFile) {
            throw std::runtime_error("Unterminated block: expected '}'");
        }
        block->addStatement(parseStatementListItem());
    }

    consume(TokenType::RightBrace);
    return std::unique_ptr<BlockStatement>(block);
}

std::unique_ptr<IfStatement> Parser::parseIfStatement() {
    consume(TokenType::Keyword);
    consume(TokenType::LeftParen);
    const auto ifStmt = new IfStatement();
    ifStmt->condition = std::move(parseExpression());
    consume(TokenType::RightParen);
    ifStmt->block = std::move(parseBlockStatement());

    while (current().type == TokenType::Keyword
        && current().value == "else"
        && peek(1).type == TokenType::Keyword
        && peek(1).value == "if") {
        consume(TokenType::Keyword);
        consume(TokenType::Keyword);
        consume(TokenType::LeftParen);

        auto condition = std::move(parseExpression());
        consume(TokenType::RightParen);
        auto block = std::move(parseBlockStatement());

        ifStmt->branches.emplace_back(std::move(condition), std::move(block));
    }

    if (current().type == TokenType::Keyword && current().value == "else") {
        consume(TokenType::Keyword);
        ifStmt->elseBlock = std::move(parseBlockStatement());
    }

    return std::unique_ptr<IfStatement>(ifStmt);
}

std::unique_ptr<ExpressionStatement> Parser::parseExpressionStatement() {
    auto statement = std::make_unique<ExpressionStatement>();
    statement->expression = std::move(parseExpression());
    match(TokenType::Semicolon);
    return statement;
}

std::unique_ptr<Statement> Parser::parseStatement() {
    using Handler = std::unique_ptr<Statement> (*)(Parser &);
    static const std::unordered_map<std::string, Handler> handlers = {
        {"if", [](Parser& parser) -> std::unique_ptr<Statement> { return parser.parseIfStatement(); }}
    };

    if (current().type == TokenType::LeftBrace) {
        return parseBlockStatement();
    }
    if (current().type == TokenType::Keyword) {
        if (const auto it = handlers.find(current().value); it != handlers.end()) {
            return it->second(*this);
        }
        throw std::runtime_error("Unexpected token: " + current().value);
    }
    // TODO
    return parseExpressionStatement();
}