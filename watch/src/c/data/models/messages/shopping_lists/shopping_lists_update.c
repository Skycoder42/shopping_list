#include "shopping_lists_update.h"

void shopping_lists_update_release(ShoppingListsUpdate *this) {
  if (!this) {
    return;
  }
  shopping_list_release(&(this->data));
  *this = (ShoppingListsUpdate){0};
}

void shopping_lists_update_move(ShoppingListsUpdate *dest,
                                ShoppingListsUpdate *src) {
  ASSERT(src && dest && src != dest);
  shopping_lists_update_release(dest);
  *dest = *src;
  *src = (ShoppingListsUpdate){0};
}

DictionaryResult
shopping_lists_update_serialize(DictionaryIterator *dict,
                                const ShoppingListsUpdate *this) {
  ASSERT(dict && this);
  DictionaryResult result = DICT_OK;
  result = shopping_list_serialize(dict, &(this->data));
  if (result != DICT_OK) {
    return result;
  }

  result = dict_write_uint16(dict, MESSAGE_KEY_total, this->total);
  if (result != DICT_OK) {
    return result;
  }

  return DICT_OK;
}
