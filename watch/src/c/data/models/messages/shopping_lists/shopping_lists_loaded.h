#pragma once

#include "util/base.h" // IWYU pragma: keep

typedef struct {
  bool hasError;
  const char *error;
} ShoppingListsLoaded;

void shopping_lists_loaded_release(ShoppingListsLoaded *this);

void shopping_lists_loaded_move(ShoppingListsLoaded *dest,
                                ShoppingListsLoaded *src);

DictionaryResult
shopping_lists_loaded_serialize(DictionaryIterator *dict,
                                const ShoppingListsLoaded *this);

DictionaryResult shopping_lists_loaded_deserialize(DictionaryIterator *dict,
                                                   ShoppingListsLoaded *this);

DEFINE_AUTO_RELEASE(ShoppingListsLoaded, shopping_lists_loaded_release)
