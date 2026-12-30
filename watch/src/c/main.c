#include "ui/list_overview/list_overview.h"
#include <util/base.h>

int main(void) {
  app_touch_navigation_enable(true);

  if (!list_overview_create(true)) {
    return 1;
  }

  app_event_loop();

  return 0;
}
