#pragma once

#include "util/base.h" // IWYU pragma: keep
#include "util/vec.h"

typedef struct {
  Uuid id;
  const char *name;
  uint16_t numItems;
} ShoppingList;

void shopping_list_free(ShoppingList *this);

VEC_DECLARE(ShoppingList, shopping_list_vector)
