#include "ui/list_overview/list_overview.h"
#include "util/check.h"
#include <util/base.h>

int main(void) {
  app_touch_navigation_enable(true);

  AUTO_VAR(ListOverview) overview = list_overview_create();
  window_stack_push(list_overview_get_window(overview), true);

  app_event_loop();

  return 0;
}
