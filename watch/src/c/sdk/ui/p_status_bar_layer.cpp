#include "p_status_bar_layer.hpp"

PStatusBarLayer::PStatusBarLayer(StatusBarLayer *layer)
    : PLayerOf(layer, status_bar_layer_get_layer(layer)) {}
