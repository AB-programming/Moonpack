#include "parser.h"

#include <functional>
#include <unordered_map>
#include <variant>
#include <stdexcept>

std::unique_ptr<BlockStatement> Parser::parseBlockStatement() {
    consume(TokenType::LeftBrace);

    auto block = std::make_unique<BlockStatement>();

    while (current().type != TokenType::RightBrace) {
        if (current().type == TokenType::EndOfFile) {
            throw std::runtime_error("Unterminated block: expected '}'");
        }
        block->addStatement(parseStatementListItem());
    }

    consume(TokenType::RightBrace);
    return block;
}

std::unique_ptr<IfStatement> Parser::parseIfStatement() {
    consume(TokenType::Keyword);
    consume(TokenType::LeftParen);
    auto ifStmt = std::make_unique<IfStatement>();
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

        auto condition = parseExpression();
        consume(TokenType::RightParen);
        auto block = parseBlockStatement();

        ifStmt->branches.emplace_back(std::move(condition), std::move(block));
    }

    if (current().type == TokenType::Keyword && current().value == "else") {
        consume(TokenType::Keyword);
        ifStmt->elseBlock = std::move(parseBlockStatement());
    }

    return ifStmt;
}

std::unique_ptr<ExpressionStatement> Parser::parseExpressionStatement() {
    auto statement = std::make_unique<ExpressionStatement>();
    statement->expression = std::move(parseExpression());
    match(TokenType::Semicolon);
    return statement;
}

std::unique_ptr<ReturnStatement> Parser::parseReturnStatement() {
    consume(TokenType::Keyword);
    auto ret = std::make_unique<ReturnStatement>();
    if (current().type != TokenType::Semicolon
        && current().type != TokenType::RightBrace
        && current().type != TokenType::EndOfFile) {
        ret->argument = parseExpression();
        match(TokenType::Semicolon);
    } else if (current().type == TokenType::Semicolon) {
        consume(TokenType::Semicolon);
    }
    return ret;
}

std::unique_ptr<Statement> Parser::parseStatement() {
    using Handler = std::unique_ptr<Statement> (*)(Parser &);
    static const std::unordered_map<std::string, Handler> handlers = {
        {"if", [](Parser& parser) -> std::unique_ptr<Statement> { return parser.parseIfStatement(); }},
        {"return", [](Parser& parser) -> std::unique_ptr<Statement> { return parser.parseReturnStatement(); }}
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