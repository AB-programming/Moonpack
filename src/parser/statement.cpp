#include "parser.h"

#include <functional>
#include <unordered_map>
#include <variant>
#include <stdexcept>

std::unique_ptr<BlockStatement> Parser::parseBlockStatement() {
    consume(TokenType::LeftBrace);

    auto *block = new BlockStatement();

    while (current().type != TokenType::EndOfFile &&
           current().type != TokenType::RightBrace) {
        block->addStatement(parseStatementListItem());
    }

    return std::unique_ptr<BlockStatement>(block);
}

std::unique_ptr<IfStatement> Parser::parseIfStatement() {
    consume(TokenType::Keyword);
    consume(TokenType::LeftParen);
    auto ifStmt = new IfStatement();
    // TODO condition
    ifStmt->condition = std::move(parseExpression());
    consume(TokenType::RightParen);
    return std::unique_ptr<IfStatement>(ifStmt);
}

std::unique_ptr<ExpressionStatement> Parser::parseExpressionStatement() {
    // TODO
}

std::unique_ptr<Statement> Parser::parseStatement() {
    using Node = std::variant<std::unique_ptr<IfStatement>>;
    static const std::unordered_map<std::string, std::function<Node()> > handler = {
            {"if", [this] { return parseIfStatement(); }}
    };

    if (current().type == TokenType::LeftBrace) {
        return parseBlockStatement();
    }
    if (current().type == TokenType::Keyword) {
        if (const auto it = handler.find(current().value); it != handler.end()) {
            Node n = it->second();
            return std::visit([](auto &&ptr) -> std::unique_ptr<Statement> {
                using T = std::decay_t<decltype(ptr)>;
                return std::forward<decltype(ptr)>(ptr);
            }, std::move(n));
        }
        throw std::runtime_error("Unexpected token: " + current().value);
    }
    // TODO
}