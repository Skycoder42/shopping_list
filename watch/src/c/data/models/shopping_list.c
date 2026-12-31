#include "shopping_list.h"

void shopping_list_free(ShoppingList *this) {
  if (!this) {
    return;
  }
  free((char *)(uintptr_t)this->name);
}

VEC_DEFINE(ShoppingList, shopping_list_vector, shopping_list_free)
