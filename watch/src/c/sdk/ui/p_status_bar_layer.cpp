#include "p_status_bar_layer.hpp"

PStatusBarLayer::PStatusBarLayer() : layer(status_bar_layer_create()) {}

PStatusBarLayer::~PStatusBarLayer() {
  status_bar_layer_destroy(layer);
}

Layer *PStatusBarLayer::getLayer() const {
  return status_bar_layer_get_layer(layer);
}

GColor PStatusBarLayer::getBackgroundColor() const {
  return status_bar_layer_get_background_color(layer);
}

GColor PStatusBarLayer::getForegroundColor() const {
  return status_bar_layer_get_foreground_color(layer);
}

void PStatusBarLayer::setColors(GColor backgroundColor,
                                GColor foregroundColor) {
  status_bar_layer_set_colors(layer, backgroundColor, foregroundColor);
}

void PStatusBarLayer::setSeparatorMode(StatusBarLayerSeparatorMode mode) {
  status_bar_layer_set_separator_mode(layer, mode);
}
