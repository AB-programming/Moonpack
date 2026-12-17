#include "parser.h"

#include <stdexcept>

std::unique_ptr<ImportDeclaration> Parser::parseImportDeclaration() {
    consume(TokenType::Keyword);
    auto *import = new ImportDeclaration();
    if (current().type != TokenType::LeftBrace && current().type == TokenType::Identifier) {
        import->defaultModule = consume(TokenType::Identifier).value;
    }
    if (current().type == TokenType::LeftBrace) {
        consume(TokenType::LeftBrace);
        while (current().type != TokenType::RightBrace) {
            if (current().type == TokenType::Comma) {
                consume(TokenType::Comma);
                continue;
            }
            import->modules.push_back(consume(TokenType::Identifier).value);
        }
        consume(TokenType::RightBrace);
    }
    consume(TokenType::Keyword);
    import->source = consume(TokenType::String).value;
    match(TokenType::Semicolon);
    return std::unique_ptr<ImportDeclaration>(import);
}

std::unique_ptr<ExportDeclaration> Parser::parseExportDeclaration() {
    consume(TokenType::Keyword);
    auto *exp = new ExportDeclaration();
    if (current().type == TokenType::Keyword && current().value == "function") {
        exp->setDeclaration(parseFunctionDeclaration());
    }
    return std::unique_ptr<ExportDeclaration>(exp);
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