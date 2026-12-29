#pragma once

#include "util/base.h"

typedef struct ListOverview ListOverview;

void list_overview_destroy(ListOverview *window);

ListOverview *list_overview_create(void) SDK_OWNED_BY(list_overview_destroy);

DEFINE_AUTO_DESTROY(ListOverview, list_overview_destroy)

Window *list_overview_get_window(ListOverview *overview);
