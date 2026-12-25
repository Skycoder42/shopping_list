#include "p_layer.hpp"

PLayer::PLayer(GRect frame)
    : layer(layer_create_with_data(frame, sizeof(PLayer *))) {
  getThis(layer) = this;
  layer_set_update_proc(layer, dispatchDraw);
}

PLayer::~PLayer() {
  layer_destroy(layer);
}

Layer *PLayer::getLayer() const {
  return layer;
}

GRect PLayer::getBounds() const {
  return layer_get_bounds(layer);
}

void PLayer::setHidden(bool hidden) {
  layer_set_hidden(layer, hidden);
}

void PLayer::markDirty() {
  layer_mark_dirty(layer);
}

PLayer *&PLayer::getThis(Layer *layer) {
  return *static_cast<PLayer **>(layer_get_data(layer));
}

void PLayer::dispatchDraw(Layer *layer, GContext *ctx) {
  getThis(layer)->draw(ctx);
}
