#include "shopping_lists_add.h"

void shopping_lists_add_free(ShoppingListsAdd *this) {
  if (!this) {
    return;
  }
  shopping_list_free(&(this->data));
}
