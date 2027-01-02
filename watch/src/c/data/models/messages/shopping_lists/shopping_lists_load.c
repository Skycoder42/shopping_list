#include "shopping_lists_load.h"

void shopping_lists_load_release(ShoppingListsLoad *this) {
  if (!this) {
    return;
  }
  *this = (ShoppingListsLoad){0};
}

void shopping_lists_load_move(ShoppingListsLoad *dest, ShoppingListsLoad *src) {
  ASSERT(src && dest && src != dest);
  shopping_lists_load_release(dest);
  *dest = *src;
  *src = (ShoppingListsLoad){0};
}

DictionaryResult shopping_lists_load_serialize(DictionaryIterator *dict,
                                               const ShoppingListsLoad *this) {
  ASSERT(dict && this);
  DictionaryResult result = DICT_OK;
  result = dict_write_bool(dict, MESSAGE_KEY_reload, this->reload);
  if (result != DICT_OK) {
    return result;
  }

  return DICT_OK;
}
