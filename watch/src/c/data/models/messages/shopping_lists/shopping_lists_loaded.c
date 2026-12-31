#include "shopping_lists_loaded.h"

void shopping_lists_loaded_free(ShoppingListsLoaded *this) {
  if (!this) {
    return;
  }
  free((char *)(uintptr_t)this->error);
}
