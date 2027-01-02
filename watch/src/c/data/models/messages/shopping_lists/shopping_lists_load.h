#pragma once

#include "util/base.h" // IWYU pragma: keep

typedef struct {
  bool reload;
} ShoppingListsLoad;

void shopping_lists_load_release(ShoppingListsLoad *this);

void shopping_lists_load_move(ShoppingListsLoad *dest, ShoppingListsLoad *src);

DictionaryResult shopping_lists_load_serialize(DictionaryIterator *dict,
                                               const ShoppingListsLoad *this);

DictionaryResult shopping_lists_load_deserialize(DictionaryIterator *dict,
                                                 ShoppingListsLoad *this);

DEFINE_AUTO_RELEASE(ShoppingListsLoad, shopping_lists_load_release)
