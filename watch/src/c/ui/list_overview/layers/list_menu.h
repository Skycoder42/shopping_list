#pragma once

#include "util/base.h"

#include "data/models/shopping_list.h"

typedef struct ListMenu ListMenu;

void list_menu_destroy(ListMenu *layer);

ListMenu *list_menu_create(Window *window, GRect frame,
                           ShoppingListVector *lists)
    SDK_OWNED_BY(list_menu_destroy);

DEFINE_AUTO_DESTROY(ListMenu, list_menu_destroy)

Layer *list_menu_get_layer(ListMenu *layer);
