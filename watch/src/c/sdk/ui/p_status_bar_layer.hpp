#pragma once

#include "../wrapper/sdk.hpp"
#include "p_layer.hpp"

class PStatusBarLayer final : PLayer {
public:
  explicit PStatusBarLayer();
  ~PStatusBarLayer();

  GColor getBackgroundColor() const;
  GColor getForegroundColor() const;
  void setColors(GColor backgroundColor, GColor foregroundColor);

  void setSeparatorMode(StatusBarLayerSeparatorMode mode);

protected:
  Layer *getLayer() const;

private:
  StatusBarLayer *layer;
};
