#include "p_custom_layer.hpp"

PCustomLayer::PCustomLayer(Layer *layer) : PLayerOf(layer, layer) {
  getThis(layer) = this;
  layer_set_update_proc(layer, dispatchDraw);
}

PCustomLayer *&PCustomLayer::getThis(Layer *layer) {
  return *static_cast<PCustomLayer **>(layer_get_data(layer));
}

void PCustomLayer::dispatchDraw(Layer *layer, GContext *ctx) {
  getThis(layer)->draw(ctx);
}
