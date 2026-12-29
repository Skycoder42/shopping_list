#pragma once

#include "util/base.h"
#include "util/vec.h"

typedef struct {
  Uuid id;
  char *name;
  uint16_t numItems;
} ShoppingList;

void shopping_list_free(ShoppingList *shoppingList);

VEC_DECLARE(ShoppingList, shopping_list_vector)
