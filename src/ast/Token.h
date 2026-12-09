#pragma once

#include "TokenType.h"

#include <string>

struct Token {
    TokenType type;
    std::string value;

    size_t start;
    size_t end;
};
