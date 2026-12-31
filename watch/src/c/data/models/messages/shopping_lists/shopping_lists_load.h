#pragma once

#include "util/base.h" // IWYU pragma: keep

typedef struct {
  bool reload;
} ShoppingListsLoad;

void shopping_lists_load_release(ShoppingListsLoad *this);

void shopping_lists_load_move(ShoppingListsLoad *dest, ShoppingListsLoad *src);

DEFINE_AUTO_RELEASE(ShoppingListsLoad, shopping_lists_load_release)
