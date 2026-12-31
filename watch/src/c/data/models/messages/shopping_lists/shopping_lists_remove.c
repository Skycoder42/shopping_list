#include "shopping_lists_remove.h"

void shopping_lists_remove_release(ShoppingListsRemove *this) {
  if (!this) {
    return;
  }
  memset(this, 0, sizeof(ShoppingListsRemove));
}

void shopping_lists_remove_move(ShoppingListsRemove *dest,
                                ShoppingListsRemove *src) {
  ASSERT(src && dest && src != dest);
  shopping_lists_remove_release(dest);
  memcpy(dest, src, sizeof(ShoppingListsRemove));
  memset(src, 0, sizeof(ShoppingListsRemove));
}
