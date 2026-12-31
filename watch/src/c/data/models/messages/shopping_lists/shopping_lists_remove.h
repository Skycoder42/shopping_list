#pragma once

#include "util/base.h" // IWYU pragma: keep

typedef struct {
  Uuid id;
} ShoppingListsRemove;

void shopping_lists_remove_free(ShoppingListsRemove *this);
