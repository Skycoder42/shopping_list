#pragma once

#include <string>
#include <vector>

#include "../sdk/pebble.hpp"

struct ShoppingList {
  std::string name;
};

class ListsOverview {
public:
  ListsOverview();
  ~ListsOverview();

  // The window keeps a pointer to this object, so it must not be moved.
  ListsOverview(const ListsOverview &) = delete;
  ListsOverview &operator=(const ListsOverview &) = delete;

  void push(bool animated = true);

private:
  // Adapts a member function to the plain C callbacks of the Pebble SDK.
  template <void (ListsOverview::*Method)()>
  static void _dispatch(Window *window);

  void _on_load();
  void _on_unload();
  void _on_appear();

  Window *_window;
  std::vector<ShoppingList> _shopping_lists;
};
