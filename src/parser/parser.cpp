#include "parser.h"

#include <algorithm>
#include <functional>
#include <stdexcept>
#include <iostream>
#include <unordered_map>
#include <variant>

Token &Parser::current() {
    return tokens[pos];
}

Token Parser::advance() {
    return tokens[pos++];
}

bool Parser::match(TokenType type) {
    if (current().type == type) {
        advance();
        return true;
    }
    return false;
}

Token Parser::consume(TokenType type) {
    if (current().type != type) {
        throw std::runtime_error("Unexpected token: " + current().value);
    }

    return advance();
}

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
    return std::unique_ptr<IfStatement>(ifStmt);
}

std::unique_ptr<ExpressionStatement> Parser::parseExpressionStatement() {
    // TODO
}

std::unique_ptr<FunctionDeclaration> Parser::parseFunctionDeclaration() {
    consume(TokenType::Keyword);
    auto *func = new FunctionDeclaration();
    func->name = consume(TokenType::Identifier).value;
    consume(TokenType::LeftParen);

    if (current().type != TokenType::RightParen) {
        do {
            func->params.push_back(
                consume(TokenType::Identifier).value
            );
        } while (match(TokenType::Comma));
    }

    consume(TokenType::RightParen);

    func->setBody(parseBlockStatement());

    return std::unique_ptr<FunctionDeclaration>(func);
}

bool Parser::isDeclaration() {
    if (current().type == TokenType::Keyword && current().value == "function") {
        return true;
    }
    return false;
}

std::unique_ptr<Declaration> Parser::parseDeclaration() {
    if (current().type == TokenType::Keyword && current().value == "function") {
        return parseFunctionDeclaration();
    }
    return nullptr;
}

std::unique_ptr<Statement> Parser::parseStatement() {
    using Node = std::variant<
        std::unique_ptr<IfStatement>
    >;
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

std::unique_ptr<StatementListItem> Parser::parseStatementListItem() {
    if (isDeclaration()) {
        return parseDeclaration();
    }
    return parseStatement();
}

std::unique_ptr<Program> Parser::parseProgram() {
    auto *program = new Program();
    while (current().type != TokenType::EndOfFile) {
        auto item = parseStatementListItem();
        program->children.push_back(std::move(item));
        advance();
    }
    return std::unique_ptr<Program>(program);
}
