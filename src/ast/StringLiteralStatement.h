#pragma once
#include "LiteralStatement.h"

struct StringLiteralStatement : LiteralStatement {
    StringLiteralStatement() : LiteralStatement(NodeType::StringLiteral) {}
};
