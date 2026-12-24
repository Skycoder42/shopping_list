#pragma once

#include <pebble.h>

struct LinkedListNode {
  struct LinkedListNode *prev;
  struct LinkedListNode *next;
};

struct LinkedListNode *_linked_list_next(struct LinkedListNode *item,
                                         const char *item_name);

struct LinkedListNode *_linked_list_prev(struct LinkedListNode *item,
                                         const char *item_name);

void _linked_list_append(struct LinkedListNode *head, const char *head_name,
                         struct LinkedListNode *item, const char *item_name);

void _linked_list_free(struct LinkedListNode *head, const char *head_name);

#define _IS_LINKED_LIST_NODE(item)                                             \
  _Static_assert(offsetof(__typeof__(*(item)), node) == 0 &&                   \
                     __builtin_types_compatible_p(__typeof__((item)->node),    \
                                                  struct LinkedListNode),      \
                 "first field must be `struct LinkedListNode node`")

#define _SAFE_CALL1(item, func, args...)                                       \
  ({                                                                           \
    _IS_LINKED_LIST_NODE(item);                                                \
    func((struct LinkedListNode *)item, #item, ##args);                        \
  })

#define _SAFE_CALL2(item1, item2, func, args...)                               \
  ({                                                                           \
    _IS_LINKED_LIST_NODE(item1);                                               \
    _IS_LINKED_LIST_NODE(item2);                                               \
    _Static_assert(__builtin_types_compatible_p(__typeof__(*(item1)),          \
                                                __typeof__(*(item2))),         \
                   "items must have the same type");                           \
    func((struct LinkedListNode *)item1, #item1,                               \
         (struct LinkedListNode *)item2, #item2, ##args);                      \
  })

#define LINKED_LIST_NEXT(item)                                                 \
  (__typeof__(item))_SAFE_CALL1(item, _linked_list_next)

#define LINKED_LIST_PREV(item)                                                 \
  (__typeof__(item))_SAFE_CALL1(item, _linked_list_prev)

#define LINKED_LIST_APPEND(head, item)                                         \
  _SAFE_CALL2(head, item, _linked_list_append)

#define LINKED_LIST_FREE(head) _SAFE_CALL1(head, _linked_list_free)
