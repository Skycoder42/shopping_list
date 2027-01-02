#pragma once

#include "util/base.h" // IWYU pragma: keep

typedef struct {
  Uuid id;
} ShoppingListsRemove;

void shopping_lists_remove_release(ShoppingListsRemove *this);

void shopping_lists_remove_move(ShoppingListsRemove *dest,
                                ShoppingListsRemove *src);

DictionaryResult
shopping_lists_remove_serialize(DictionaryIterator *dict,
                                const ShoppingListsRemove *this);

DictionaryResult shopping_lists_remove_deserialize(DictionaryIterator *dict,
                                                   ShoppingListsRemove *this);

DEFINE_AUTO_RELEASE(ShoppingListsRemove, shopping_lists_remove_release)
