#pragma once

#include "../wrapper/sdk.hpp"

class PStatusBarLayer final {
public:
  explicit PStatusBarLayer();
  ~PStatusBarLayer();

  PStatusBarLayer(const PStatusBarLayer &) = delete;
  PStatusBarLayer &operator=(const PStatusBarLayer &) = delete;

  Layer *getLayer() const;

  GColor getBackgroundColor() const;
  GColor getForegroundColor() const;
  void setColors(GColor backgroundColor, GColor foregroundColor);

  void setSeparatorMode(StatusBarLayerSeparatorMode mode);

private:
  StatusBarLayer *layer;
};
