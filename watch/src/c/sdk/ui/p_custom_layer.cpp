#include "p_custom_layer.hpp"

PCustomLayer::PCustomLayer(GRect frame)
    : layer(layer_create_with_data(frame, sizeof(PCustomLayer *))) {
  auto layer = getLayer();
  getThis(layer) = this;
  layer_set_update_proc(layer, dispatchDraw);
}

PCustomLayer::~PCustomLayer() {
  layer_destroy(getLayer());
}

Layer *PCustomLayer::getLayer() const {
  return layer;
}

PCustomLayer *&PCustomLayer::getThis(Layer *layer) {
  return *static_cast<PCustomLayer **>(layer_get_data(layer));
}

void PCustomLayer::dispatchDraw(Layer *layer, GContext *ctx) {
  getThis(layer)->draw(ctx);
}
