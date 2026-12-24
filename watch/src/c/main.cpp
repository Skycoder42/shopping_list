#include "sdk/pebble.hpp"
#include "ui/lists_overview.hpp"

int main() {
  ListsOverview lists_overview;
  lists_overview.push();
  app_event_loop();
}
