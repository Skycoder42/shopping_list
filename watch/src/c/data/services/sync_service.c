#include "sync_service.h"

#include "../models/constants.h"

typedef struct {
  void *shoppingListsContext;
  SyncServiceShoppingListsCallbacks shoppingListsCallbacks;
} SyncServiceContext;

static AppMessageResult _map_dict_result(DictionaryResult result);
static void _on_received(DictionaryIterator *iterator, void *context);
static void _on_dropped(AppMessageResult reason, void *context);
static void _on_sent(DictionaryIterator *iterator, void *context);
static void _on_failed(DictionaryIterator *iterator, AppMessageResult reason,
                       void *context);

AppMessageResult sync_service_init(void) {
  if (appMessageMaxInboxSize > APP_MESSAGE_INBOX_SIZE_MINIMUM &&
      appMessageMaxInboxSize > app_message_inbox_size_maximum()) {
    return APP_MSG_OUT_OF_MEMORY;
  }

  if (appMessageMaxOutboxSize > APP_MESSAGE_OUTBOX_SIZE_MINIMUM &&
      appMessageMaxOutboxSize > app_message_outbox_size_maximum()) {
    return APP_MSG_OUT_OF_MEMORY;
  }

  AUTO_FREE SyncServiceContext *context = calloc(1, sizeof(SyncServiceContext));
  if (!context) {
    return APP_MSG_OUT_OF_MEMORY;
  }

  AppMessageResult result =
      app_message_open(appMessageMaxInboxSize, appMessageMaxOutboxSize);
  if (result != APP_MSG_OK) {
    return result;
  }

  app_message_set_context(TAKE(context));
  app_message_register_inbox_received(_on_received);
  app_message_register_inbox_dropped(_on_dropped);
  app_message_register_outbox_sent(_on_sent);
  app_message_register_outbox_failed(_on_failed);

  return APP_MSG_OK;
}

void sync_service_deinit(void) {
  app_message_deregister_callbacks();
  free(app_message_set_context(NULL));
}

AppMessageResult
sync_service_shopping_lists_load(const ShoppingListsLoad *message) {
  DictionaryIterator *dict = NULL;
  AppMessageResult result = app_message_outbox_begin(&dict);
  if (result != APP_MSG_OK || !dict) {
    return result == APP_MSG_OK ? APP_MSG_OUT_OF_MEMORY : result;
  }

  DictionaryResult serializeResult =
      shopping_lists_load_serialize(dict, message);
  if (serializeResult != DICT_OK) {
    return _map_dict_result(serializeResult);
  }

  return app_message_outbox_send();
}

bool sync_service_shopping_lists_register_callbacks(
    void *context, SyncServiceShoppingListsCallbacks callbacks) {
  SyncServiceContext *serviceContext = app_message_get_context();
  if (!serviceContext) {
    return false;
  }

  serviceContext->shoppingListsContext = context;
  serviceContext->shoppingListsCallbacks = callbacks;
  return true;
}

static AppMessageResult _map_dict_result(DictionaryResult result) {
  switch (result) {
  case DICT_OK:
    return APP_MSG_OK;
  case DICT_NOT_ENOUGH_STORAGE:
    return APP_MSG_OUT_OF_MEMORY;
  case DICT_INVALID_ARGS:
    return APP_MSG_INVALID_ARGS;
  case DICT_INTERNAL_INCONSISTENCY:
    return APP_MSG_INTERNAL_ERROR;
  default:
    return APP_MSG_INTERNAL_ERROR;
  }
}
