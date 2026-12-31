#include "shopping_list.h"

void shopping_list_release(ShoppingList *this) {
  if (!this) {
    return;
  }
  free((char *)(uintptr_t)this->name);
  memset(this, 0, sizeof(ShoppingList));
}

void shopping_list_move(ShoppingList *dest, ShoppingList *src) {
  ASSERT(src && dest && src != dest);
  shopping_list_release(dest);
  memcpy(dest, src, sizeof(ShoppingList));
  memset(src, 0, sizeof(ShoppingList));
}

VEC_DEFINE(ShoppingList, shopping_list_vector, shopping_list_release)
