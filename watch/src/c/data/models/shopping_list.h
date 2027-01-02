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

DictionaryResult shopping_list_serialize(DictionaryIterator *dict,
                                         const ShoppingList *this);

DictionaryResult shopping_list_deserialize(DictionaryIterator *dict,
                                           ShoppingList *this);

DEFINE_AUTO_RELEASE(ShoppingList, shopping_list_release)

VEC_DECLARE(ShoppingList, shopping_list_vector)
