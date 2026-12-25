#include "c/ui/core/p_window.hpp"
#include "sdk/pebble.hpp"
#include "ui/lists_overview.hpp"

int main() {
  app_touch_navigation_enable(true);
  PWindow::show<ListsOverview>();
  app_event_loop();
}
