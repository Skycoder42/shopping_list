#include "lists_overview.hpp"

ListsOverview::ListsOverview() : _window(window_create()) {
  window_set_user_data(_window, this);
  window_set_background_color(_window, GColorBlack);
  window_set_window_handlers(
      _window, WindowHandlers{
                   .load = _dispatch<&ListsOverview::_on_load>,
                   .appear = _dispatch<&ListsOverview::_on_appear>,
                   .unload = _dispatch<&ListsOverview::_on_unload>,
               });
}

ListsOverview::~ListsOverview() {
  window_destroy(_window);
}

void ListsOverview::push(bool animated) {
  window_stack_push(_window, animated);
}

template <void (ListsOverview::*Method)()>
void ListsOverview::_dispatch(Window *window) {
  auto *self = static_cast<ListsOverview *>(window_get_user_data(window));
  (self->*Method)();
}

void ListsOverview::_on_load() {
  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window created");
}

void ListsOverview::_on_unload() {
  _shopping_lists.clear();
  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window destroyed");
}

void ListsOverview::_on_appear() {
  // Sample data. Replaces the old content, as this runs on every appearance.
  _shopping_lists.assign(1, ShoppingList{});
}
