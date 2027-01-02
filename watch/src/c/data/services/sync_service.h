#pragma once

#include <util/base.h>

#include "../models/messages/shopping_lists/shopping_lists_add.h"
#include "../models/messages/shopping_lists/shopping_lists_load.h"
#include "../models/messages/shopping_lists/shopping_lists_loaded.h"
#include "../models/messages/shopping_lists/shopping_lists_remove.h"
#include "../models/messages/shopping_lists/shopping_lists_update.h"

AppMessageResult sync_service_init(void);
void sync_service_deinit(void);

typedef struct {
  void (*on_add)(const ShoppingListsAdd *message);
  void (*on_update)(const ShoppingListsUpdate *message);
  void (*on_remove)(const ShoppingListsRemove *message);
  void (*on_loaded)(const ShoppingListsLoaded *message);
} SyncServiceShoppingListsCallbacks;

AppMessageResult
sync_service_shopping_lists_load(const ShoppingListsLoad *message);
bool sync_service_shopping_lists_register_callbacks(
    void *context, SyncServiceShoppingListsCallbacks callbacks);
