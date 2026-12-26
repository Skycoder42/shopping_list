#include "p_window.hpp"

PWindow::PWindow() : window(window_create()) {
  window_set_user_data(window, this);
  window_set_window_handlers(window,
                             WindowHandlers{
                                 .load = dispatch<&PWindow::onLoad>,
                                 .appear = dispatch<&PWindow::onAppear>,
                                 .disappear = dispatch<&PWindow::onDisappear>,
                                 .unload = dispatch<&PWindow::unloadAndDelete>,
                             });
}

PWindow::~PWindow() {
  window_destroy(window);
}

Window *PWindow::getWindow() const {
  return window;
}

void PWindow::dismiss(bool animated) {
  window_stack_remove(window, animated);
}

Layer *PWindow::getRootLayer() const {
  return window_get_root_layer(window);
}

void PWindow::setBackgroundColor(GColor color) {
  window_set_background_color(window, color);
}

void PWindow::onLoad() {}

void PWindow::onUnload() {}

void PWindow::onAppear() {}

void PWindow::onDisappear() {}

void PWindow::push() {
  window_stack_push(window, true);
}

void PWindow::unloadAndDelete() {
  onUnload();
  delete this;
}

template <void (PWindow::*Method)()> void PWindow::dispatch(Window *window) {
  auto *self = static_cast<PWindow *>(window_get_user_data(window));
  (self->*Method)();
}
