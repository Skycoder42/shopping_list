#pragma once

#include "util/base.h" // IWYU pragma: keep

typedef struct {
  bool reload;
} ShoppingListsLoad;

void shopping_lists_load_free(ShoppingListsLoad *this);
