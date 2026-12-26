#include <pebble.hpp>

#include "ui/lists_overview.hpp"

int main() {
  app_touch_navigation_enable(true);
  PWindow::show<ListsOverview>();
  app_event_loop();
}
