#include "shopping_list.h"

void shopping_list_release(ShoppingList *this) {
  if (!this) {
    return;
  }
  free((char *)(uintptr_t)this->name);
  *this = (ShoppingList){0};
}

void shopping_list_move(ShoppingList *dest, ShoppingList *src) {
  ASSERT(src && dest && src != dest);
  shopping_list_release(dest);
  *dest = *src;
  *src = (ShoppingList){0};
}

DictionaryResult shopping_list_serialize(DictionaryIterator *dict,
                                         const ShoppingList *this) {
  ASSERT(dict && this);
  DictionaryResult result = DICT_OK;
  result = dict_write_data(dict, MESSAGE_KEY_id, (const uint8_t *)&(this->id),
                           sizeof(Uuid));
  if (result != DICT_OK) {
    return result;
  }

  result = dict_write_cstring(dict, MESSAGE_KEY_name, this->name);
  if (result != DICT_OK) {
    return result;
  }

  result = dict_write_uint16(dict, MESSAGE_KEY_numItems, this->numItems);
  if (result != DICT_OK) {
    return result;
  }

  return DICT_OK;
}

VEC_DEFINE(ShoppingList, shopping_list_vector, shopping_list_release)
