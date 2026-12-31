#include "shopping_lists_load.h"

void shopping_lists_load_release(ShoppingListsLoad *this) {
  if (!this) {
    return;
  }
  memset(this, 0, sizeof(ShoppingListsLoad));
}

void shopping_lists_load_move(ShoppingListsLoad *dest, ShoppingListsLoad *src) {
  ASSERT(src && dest && src != dest);
  shopping_lists_load_release(dest);
  memcpy(dest, src, sizeof(ShoppingListsLoad));
  memset(src, 0, sizeof(ShoppingListsLoad));
}
