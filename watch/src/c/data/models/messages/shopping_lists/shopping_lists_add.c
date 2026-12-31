#include "shopping_lists_add.h"

void shopping_lists_add_release(ShoppingListsAdd *this) {
  if (!this) {
    return;
  }
  shopping_list_release(&(this->data));
  memset(this, 0, sizeof(ShoppingListsAdd));
}

void shopping_lists_add_move(ShoppingListsAdd *dest, ShoppingListsAdd *src) {
  ASSERT(src && dest && src != dest);
  shopping_lists_add_release(dest);
  memcpy(dest, src, sizeof(ShoppingListsAdd));
  memset(src, 0, sizeof(ShoppingListsAdd));
}
