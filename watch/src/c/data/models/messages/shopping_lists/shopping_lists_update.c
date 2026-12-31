#include "shopping_lists_update.h"

void shopping_lists_update_free(ShoppingListsUpdate *this) {
  if (!this) {
    return;
  }
  shopping_list_free(&(this->data));
}
