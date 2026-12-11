#include "parser.h"

#include <stdexcept>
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
