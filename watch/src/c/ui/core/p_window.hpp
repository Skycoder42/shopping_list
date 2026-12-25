#pragma once

#include <utility>

#include "../../sdk/pebble.hpp"

class PWindow {
public:
  PWindow(const PWindow &) = delete;
  PWindow &operator=(const PWindow &) = delete;

  template <typename T, typename... Args> static T &show(Args &&...args) {
    T *window = new T(std::forward<Args>(args)...);
    static_cast<PWindow *>(window)->push();
    return *window;
  }

  Window *getWindow() const;

  // Closes the window, which also deletes this object.
  void dismiss(bool animated = true);

protected:
  explicit PWindow(bool withStatusBar = true);
  virtual ~PWindow();

  Layer *getRootLayer() const;
  GRect getRootLayerBounds() const;

  void setBackgroundColor(GColor color);

  virtual void onLoad();
  virtual void onUnload();

  virtual void onAppear();
  virtual void onDisappear();

private:
  Window *window;

  void push();
  void unloadAndDelete();

  template <void (PWindow::*Method)()> static void dispatch(Window *window);
};
