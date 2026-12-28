#pragma once

#include "../wrapper/sdk.hpp"
#include "p_layer.hpp"

class PStatusBarLayer final
    : public PLayerOf<StatusBarLayer, status_bar_layer_destroy> {
public:
  explicit PStatusBarLayer() : PStatusBarLayer(status_bar_layer_create()) {}

  GColor getBackgroundColor() const {
    return status_bar_layer_get_background_color(layer);
  }

  GColor getForegroundColor() const {
    return status_bar_layer_get_foreground_color(layer);
  }

  void setColors(GColor backgroundColor, GColor foregroundColor) {
    status_bar_layer_set_colors(layer, backgroundColor, foregroundColor);
  }

  void setSeparatorMode(StatusBarLayerSeparatorMode mode) {
    status_bar_layer_set_separator_mode(layer, mode);
  }

private:
  explicit PStatusBarLayer(StatusBarLayer *layer);
};
