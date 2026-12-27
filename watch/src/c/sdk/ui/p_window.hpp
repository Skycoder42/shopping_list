#pragma once

#include <utility>

#include "../wrapper/sdk.hpp"
#include "p_layer.hpp"

class PWindow {
public:
  PWindow(const PWindow &) = delete;
  PWindow &operator=(const PWindow &) = delete;

  template <typename T, typename... Args> static T &show(Args &&...args);

  Window *getWindow() {
    return window;
  }

  // Closes the window, which also deletes this object.
  void dismiss(bool animated = true) {
    window_stack_remove(window, animated);
  }

protected:
  explicit PWindow() : PWindow(window_create()) {}
  virtual ~PWindow();

  const PLayer &getRootLayer() const {
    return rootLayer;
  }

  PLayer &getRootLayer() {
    return rootLayer;
  }

  GRect getRootLayerBounds() const;

  void setBackgroundColor(GColor color) {
    window_set_background_color(window, color);
  }

  virtual void onLoad();
  virtual void onUnload();

  virtual void onAppear();
  virtual void onDisappear();

private:
  class PWindowRootLayer final : public PLayer {
  public:
    PWindowRootLayer(Layer *layer) : PLayer(layer) {}
  };

  Window *window;
  PWindowRootLayer rootLayer;

  explicit PWindow(Window *window);

  void push() {
    window_stack_push(window, true);
  }
  void unloadAndDelete();

  template <void (PWindow::*Method)()> static void dispatch(Window *window);
};

template <typename T, typename... Args>
inline T &PWindow::show(Args &&...args) {
  T *window = new T(std::forward<Args>(args)...);
  static_cast<PWindow *>(window)->push();
  return *window;
}
