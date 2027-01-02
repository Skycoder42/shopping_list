#pragma once

#include "util/base.h" // IWYU pragma: keep

#include "data/models/shopping_list.h"

typedef struct {
  ShoppingList data;
  uint16_t total;
} ShoppingListsUpdate;

void shopping_lists_update_release(ShoppingListsUpdate *this);

void shopping_lists_update_move(ShoppingListsUpdate *dest,
                                ShoppingListsUpdate *src);

DictionaryResult
shopping_lists_update_serialize(DictionaryIterator *dict,
                                const ShoppingListsUpdate *this);

DictionaryResult shopping_lists_update_deserialize(DictionaryIterator *dict,
                                                   ShoppingListsUpdate *this);

DEFINE_AUTO_RELEASE(ShoppingListsUpdate, shopping_lists_update_release)
