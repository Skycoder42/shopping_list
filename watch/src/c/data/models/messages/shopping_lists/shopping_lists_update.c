#include "shopping_lists_update.h"

void shopping_lists_update_release(ShoppingListsUpdate *this) {
  if (!this) {
    return;
  }
  shopping_list_release(&(this->data));
  memset(this, 0, sizeof(ShoppingListsUpdate));
}

void shopping_lists_update_move(ShoppingListsUpdate *dest,
                                ShoppingListsUpdate *src) {
  ASSERT(src && dest && src != dest);
  shopping_lists_update_release(dest);
  memcpy(dest, src, sizeof(ShoppingListsUpdate));
  memset(src, 0, sizeof(ShoppingListsUpdate));
}
