#include "linked_list.h"

#include <pebble.h>

void _assert_not_null(struct LinkedListNode *ptr, const char *ptr_name) {
  if (ptr == NULL) {
    APP_LOG(APP_LOG_LEVEL_ERROR, "%s must not be NULL", ptr_name);
    __builtin_trap();
  }
}

struct LinkedListNode *_linked_list_next(struct LinkedListNode *item,
                                         const char *item_name) {
  _assert_not_null(item, item_name);
  return item->next;
}

struct LinkedListNode *_linked_list_prev(struct LinkedListNode *item,
                                         const char *item_name) {
  _assert_not_null(item, item_name);
  return item->prev;
}

void _linked_list_append(struct LinkedListNode *head, const char *head_name,
                         struct LinkedListNode *item, const char *item_name) {
  _assert_not_null(head, head_name);
  _assert_not_null(item, item_name);
  struct LinkedListNode *tail = head;
  while (tail->next != NULL) {
    tail = tail->next;
  }
  tail->next = item;
  item->prev = tail;
}

void _linked_list_free(struct LinkedListNode *head, const char *head_name) {
  struct LinkedListNode *current = head;
  while (current != NULL) {
    struct LinkedListNode *next = current->next;
    free(current);
    current = next;
  }
}
