#include "parser.h"

#include <stdexcept>

std::unique_ptr<ImportDeclaration> Parser::parseImportDeclaration() {
    consume(TokenType::Keyword);
    auto import = std::make_unique<ImportDeclaration>();
    if (current().type != TokenType::LeftBrace && current().type == TokenType::Identifier) {
        import->defaultModule = consume(TokenType::Identifier).value;
    }
    if (current().type == TokenType::LeftBrace) {
        consume(TokenType::LeftBrace);
        while (current().type != TokenType::RightBrace) {
            import->modules.push_back(consume(TokenType::Identifier).value);
            if (current().type == TokenType::Comma) {
                consume(TokenType::Comma);
            } else {
                break;
            }
        }
        consume(TokenType::RightBrace);
    }
    if (current().type == TokenType::Keyword && current().value == "from") {
        consume(TokenType::Keyword);
    } else {
        throw std::runtime_error("Unexpected token: " + current().value);
    }
    import->source = consume(TokenType::String).value;
    match(TokenType::Semicolon);
    return import;
}

std::unique_ptr<ExportDeclaration> Parser::parseExportDeclaration() {
    consume(TokenType::Keyword);
    auto exp = std::make_unique<ExportDeclaration>();
    if (current().type == TokenType::Keyword && current().value == "function") {
        exp->setDeclaration(parseFunctionDeclaration());
    }
    // TODO export other, throw error handle
    return exp;
}

std::unique_ptr<FunctionDeclaration> Parser::parseFunctionDeclaration() {
    consume(TokenType::Keyword);
    auto func = std::make_unique<FunctionDeclaration>();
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

    return func;
}

bool Parser::isDeclaration() {
    if (current().type == TokenType::Keyword && current().value == "function") {
        return true;
    }
    if (current().type == TokenType::Keyword
        && (current().value == "import" || current().value == "export")) {
        return true;
    }
    return false;
}

std::unique_ptr<Declaration> Parser::parseDeclaration() {
    if (current().type == TokenType::Keyword && current().value == "function") {
        return parseFunctionDeclaration();
    }
    if (current().type == TokenType::Keyword && current().value == "import") {
        return parseImportDeclaration();
    }
    if (current().type == TokenType::Keyword && current().value == "export") {
        return parseExportDeclaration();
    }
    throw std::runtime_error("Unexpected token: " + current().value);
}