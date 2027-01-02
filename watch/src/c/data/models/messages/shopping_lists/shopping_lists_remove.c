#include "shopping_lists_remove.h"

void shopping_lists_remove_release(ShoppingListsRemove *this) {
  if (!this) {
    return;
  }
  *this = (ShoppingListsRemove){0};
}

void shopping_lists_remove_move(ShoppingListsRemove *dest,
                                ShoppingListsRemove *src) {
  ASSERT(src && dest && src != dest);
  shopping_lists_remove_release(dest);
  *dest = *src;
  *src = (ShoppingListsRemove){0};
}

DictionaryResult
shopping_lists_remove_serialize(DictionaryIterator *dict,
                                const ShoppingListsRemove *this) {
  ASSERT(dict && this);
  DictionaryResult result = DICT_OK;
  result = dict_write_data(dict, MESSAGE_KEY_id, (const uint8_t *)&(this->id),
                           sizeof(Uuid));
  if (result != DICT_OK) {
    return result;
  }

  return DICT_OK;
}
