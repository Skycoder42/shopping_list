#pragma once

#include "util/base.h" // IWYU pragma: keep

#include "data/models/shopping_list.h"

typedef struct {
  ShoppingList data;
  uint16_t total;
} ShoppingListsAdd;

void shopping_lists_add_free(ShoppingListsAdd *this);
