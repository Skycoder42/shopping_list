#pragma once

#include "util/base.h" // IWYU pragma: keep
#include "util/vec.h"

typedef struct {
  Uuid id;
  const char *name;
  uint16_t numItems;
} ShoppingList;

void shopping_list_release(ShoppingList *this);

void shopping_list_move(ShoppingList *dest, ShoppingList *src);

DEFINE_AUTO_RELEASE(ShoppingList, shopping_list_release)

VEC_DECLARE(ShoppingList, shopping_list_vector)
