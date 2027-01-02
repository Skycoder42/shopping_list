#include <util/base.h>

#include "data/services/sync_service.h"

#include "ui/list_overview/list_overview.h"

int main(void) {
  app_touch_navigation_enable(true);
  sync_service_init();

  if (!list_overview_create(true)) {
    return 1;
  }

  app_event_loop();

  sync_service_deinit();

  return 0;
}
