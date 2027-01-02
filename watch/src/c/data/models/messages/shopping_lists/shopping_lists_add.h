#pragma once

#include "util/base.h" // IWYU pragma: keep

#include "data/models/shopping_list.h"

typedef struct {
  ShoppingList data;
  uint16_t total;
} ShoppingListsAdd;

void shopping_lists_add_release(ShoppingListsAdd *this);

void shopping_lists_add_move(ShoppingListsAdd *dest, ShoppingListsAdd *src);

DictionaryResult shopping_lists_add_serialize(DictionaryIterator *dict,
                                              const ShoppingListsAdd *this);

DictionaryResult shopping_lists_add_deserialize(DictionaryIterator *dict,
                                                ShoppingListsAdd *this);

DEFINE_AUTO_RELEASE(ShoppingListsAdd, shopping_lists_add_release)
