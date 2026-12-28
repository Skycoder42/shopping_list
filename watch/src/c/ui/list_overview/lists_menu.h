#pragma once

#include "util/base.h"
#include "util/check.h"

typedef struct ListsMenu ListsMenu;

void lists_menu_destroy(ListsMenu *layer);

ListsMenu *lists_menu_create(Window *window, GRect frame)
    SDK_OWNED_BY(lists_menu_destroy);

DEFINE_AUTO_DESTROY(ListsMenu, lists_menu_destroy)
