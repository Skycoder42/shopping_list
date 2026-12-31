#include "shopping_lists_loaded.h"

void shopping_lists_loaded_release(ShoppingListsLoaded *this) {
  if (!this) {
    return;
  }
  free((char *)(uintptr_t)this->error);
  memset(this, 0, sizeof(ShoppingListsLoaded));
}

void shopping_lists_loaded_move(ShoppingListsLoaded *dest,
                                ShoppingListsLoaded *src) {
  ASSERT(src && dest && src != dest);
  shopping_lists_loaded_release(dest);
  memcpy(dest, src, sizeof(ShoppingListsLoaded));
  memset(src, 0, sizeof(ShoppingListsLoaded));
}
