#pragma once

#include "StatementListItem.h"

struct Statement : StatementListItem {
    explicit Statement(NodeType const type) : StatementListItem(type) {}
};
