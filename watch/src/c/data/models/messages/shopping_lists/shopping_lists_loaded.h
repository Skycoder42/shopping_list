#pragma once

#include "util/base.h" // IWYU pragma: keep

typedef struct {
  bool hasError;
  const char *error;
} ShoppingListsLoaded;

void shopping_lists_loaded_free(ShoppingListsLoaded *this);
