#include "p_bitmap_layer.hpp"

PBitmapLayer::PBitmapLayer(GRect frame) : layer(bitmap_layer_create(frame)) {}

PBitmapLayer::~PBitmapLayer() {
  bitmap_layer_destroy(layer);
}

Layer *PBitmapLayer::getLayer() const {
  return bitmap_layer_get_layer(layer);
}

void PBitmapLayer::setBitmap(std::shared_ptr<PBitmap> bitmap) {
  this->bitmap = bitmap;
  bitmap_layer_set_bitmap(layer, bitmap->getBitmap());
}

void PBitmapLayer::setAlignment(GAlign alignment) {
  bitmap_layer_set_alignment(layer, alignment);
}

void PBitmapLayer::setBackgroundColor(GColor color) {
  bitmap_layer_set_background_color(layer, color);
}

void PBitmapLayer::setCompositingMode(GCompOp mode) {
  bitmap_layer_set_compositing_mode(layer, mode);
}
