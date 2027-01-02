#include "shopping_lists_add.h"

void shopping_lists_add_release(ShoppingListsAdd *this) {
  if (!this) {
    return;
  }
  shopping_list_release(&(this->data));
  *this = (ShoppingListsAdd){0};
}

void shopping_lists_add_move(ShoppingListsAdd *dest, ShoppingListsAdd *src) {
  ASSERT(src && dest && src != dest);
  shopping_lists_add_release(dest);
  *dest = *src;
  *src = (ShoppingListsAdd){0};
}

DictionaryResult shopping_lists_add_serialize(DictionaryIterator *dict,
                                              const ShoppingListsAdd *this) {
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
