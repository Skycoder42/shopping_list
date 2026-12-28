#include "p_window.hpp"

PWindow::PWindow(Window *window)
    : window(window), rootLayer(window_get_root_layer(window)) {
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

template <void (PWindow::*Method)()> void PWindow::dispatch(Window *window) {
  auto *self = static_cast<PWindow *>(window_get_user_data(window));
  (self->*Method)();
}

void PWindow::onLoad() {}

void PWindow::onUnload() {}

void PWindow::onAppear() {}

void PWindow::onDisappear() {}

void PWindow::unloadAndDelete() {
  onUnload();
  getRootLayer().removeChildLayers();
  delete this;
}
