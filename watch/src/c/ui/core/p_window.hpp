#pragma once

#include <utility>

#include "../../sdk/pebble.hpp"

class PWindow {
public:
  PWindow(const PWindow &) = delete;
  PWindow &operator=(const PWindow &) = delete;

  template <typename T, typename... Args> static T &show(Args &&...args) {
    T *window = new T(std::forward<Args>(args)...);
    static_cast<PWindow *>(window)->_push();
    return *window;
  }

  // Closes the window, which also deletes this object.
  void dismiss(bool animated = true);

protected:
  PWindow();
  virtual ~PWindow();

  void set_background_color(GColor color);

  virtual void on_load() {}
  virtual void on_unload() {}

  virtual void on_appear() {}
  virtual void on_disappear() {}

private:
  Window *_window;

  void _push();
  void _unload_and_delete();

  template <void (PWindow::*Method)()> static void _dispatch(Window *window);
};
