#include "p_window.hpp"

PWindow::PWindow() : _window(window_create()) {
  window_set_user_data(_window, this);
  window_set_window_handlers(
      _window, WindowHandlers{
                   .load = _dispatch<&PWindow::on_load>,
                   .appear = _dispatch<&PWindow::on_appear>,
                   .disappear = _dispatch<&PWindow::on_disappear>,
                   .unload = _dispatch<&PWindow::_unload_and_delete>,
               });
}

PWindow::~PWindow() {
  window_destroy(_window);
}

void PWindow::dismiss(bool animated) {
  window_stack_remove(_window, animated);
}

void PWindow::_push() {
  window_stack_push(_window, true);
}

void PWindow::_unload_and_delete() {
  on_unload();
  delete this;
}

void PWindow::set_background_color(GColor color) {
  window_set_background_color(_window, color);
}

template <void (PWindow::*Method)()> void PWindow::_dispatch(Window *window) {
  auto *self = static_cast<PWindow *>(window_get_user_data(window));
  (self->*Method)();
}
