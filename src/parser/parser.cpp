#include "parser.h"

#include <stdexcept>

Token& Parser::current() {
    return tokens[pos];
}

Token Parser::peek(int step) {
    if (pos + step >= tokens.size()) {
        return {.type = TokenType::EndOfFile};
    }
    return tokens[pos + step];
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
        program->children.push_back(std::move(parseStatementListItem()));
    }
    return std::unique_ptr<Program>(program);
}
