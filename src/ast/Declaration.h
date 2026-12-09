#pragma once

#include "StatementListItem.h"

struct Declaration: StatementListItem {
    explicit Declaration(NodeType const type) : StatementListItem(type) {}
};
