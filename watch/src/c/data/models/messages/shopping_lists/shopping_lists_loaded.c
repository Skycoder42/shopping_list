#include "shopping_lists_loaded.h"

void shopping_lists_loaded_release(ShoppingListsLoaded *this) {
  if (!this) {
    return;
  }
  free((char *)(uintptr_t)this->error);
  *this = (ShoppingListsLoaded){0};
}

void shopping_lists_loaded_move(ShoppingListsLoaded *dest,
                                ShoppingListsLoaded *src) {
  ASSERT(src && dest && src != dest);
  shopping_lists_loaded_release(dest);
  *dest = *src;
  *src = (ShoppingListsLoaded){0};
}

DictionaryResult
shopping_lists_loaded_serialize(DictionaryIterator *dict,
                                const ShoppingListsLoaded *this) {
  ASSERT(dict && this);
  DictionaryResult result = DICT_OK;
  result = dict_write_bool(dict, MESSAGE_KEY_hasError, this->hasError);
  if (result != DICT_OK) {
    return result;
  }

  result = dict_write_cstring(dict, MESSAGE_KEY_error, this->error);
  if (result != DICT_OK) {
    return result;
  }

  return DICT_OK;
}
