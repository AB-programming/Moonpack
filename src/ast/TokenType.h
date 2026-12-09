#pragma once

enum class TokenType {
    Identifier,
    Keyword,
    Number,
    String,

    Operator,

    LeftParen,
    RightParen,
    LeftBrace,
    RightBrace,
    LeftBracket,
    RightBracket,

    Semicolon,
    Comma,
    Dot,

    EndOfFile,
    Unknown
};