#pragma once

#include "util/base.h" // IWYU pragma: keep

typedef struct {
  bool hasError;
  const char *error;
} ShoppingListsLoaded;

void shopping_lists_loaded_release(ShoppingListsLoaded *this);

void shopping_lists_loaded_move(ShoppingListsLoaded *dest,
                                ShoppingListsLoaded *src);

DEFINE_AUTO_RELEASE(ShoppingListsLoaded, shopping_lists_loaded_release)
