#include "parser.h"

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