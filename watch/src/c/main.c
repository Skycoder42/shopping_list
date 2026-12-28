#include <util/base.h>

int main(void) {
  app_touch_navigation_enable(true);
  app_event_loop();
  return 0;
}
