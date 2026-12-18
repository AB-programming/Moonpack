#include "parser.h"

#include <stdexcept>
#include <unordered_map>
#include <optional>

namespace {
    struct BindingPower {
        int priority;
        int combWay; // 1 - Left Combination, 2 - Right Combination
    };

    const std::unordered_map<std::string, BindingPower> infixBindingPowers = {
            {"=", {1, 2}},
            {"===", {3, 1}},
            {"==", {3, 1}},
            {">", {5, 1}},
            {"<", {5, 1}},
            {">=", {5, 1}},
            {"<=", {5, 1}},
            {"+", {7, 1}},
            {"-", {7, 1}},
            {"*", {9, 1}},
            {"/", {9, 1}}
    };

    std::optional<BindingPower> infixBindingPower(const Token& token) {
        if (token.type != TokenType::Operator) return std::nullopt;
        auto it = infixBindingPowers.find(token.value);
        if (it == infixBindingPowers.end()) return std::nullopt;
        return it->second;
    }
}

std::unique_ptr<Expression> Parser::parseNud() {
    Token token = current();

    switch (token.type) {
        case TokenType::Number:
            advance();
            return std::make_unique<NumberLiteral>(token.value);
        case TokenType::String:
            advance();
            return std::make_unique<StringLiteral>(token.value);
        case TokenType::Identifier:
            advance();
            return std::make_unique<Identifier>(token.value);
        default:
            throw std::runtime_error("Unexpected token: " + token.value);
    }
}

std::unique_ptr<Expression> Parser::parseExpression(int minBp) {
    auto left = parseNud();

    while (current().type == TokenType::LeftParen) {
        left = parseCallExpression(std::move(left));
    }

    while (true) {
        Token op = current();
        auto bp = infixBindingPower(op);
        if (!bp || bp->priority <= minBp) break;

        advance();

        auto right = parseExpression(bp->combWay == 1 ? bp->priority +1 : bp->priority);
        auto expression = std::make_unique<BinaryExpression>();
        expression->left = std::move(left);
        expression->op = op.value;
        expression->right = std::move(right);
        left = std::move(expression);
    }

    return left;
}

std::unique_ptr<CallExpression> Parser::parseCallExpression(std::unique_ptr<Expression> callee) {
    auto call = std::make_unique<CallExpression>();
    call->callee = std::move(callee);
    consume(TokenType::LeftParen);
    while (current().type != TokenType::RightParen) {
        call->arguments.push_back(parseExpression());
        if (current().type == TokenType::Comma) {
            consume(TokenType::Comma);
        } else {
            break;
        }
    }
    consume(TokenType::RightParen);
    return call;
}