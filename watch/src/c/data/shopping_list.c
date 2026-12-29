#include "shopping_list.h"

void shopping_list_free(ShoppingList *shoppingList) {
  if (!shoppingList) {
    return;
  }
  free(shoppingList->name);
}

VEC_DEFINE(ShoppingList, shopping_list_vector, shopping_list_free)
