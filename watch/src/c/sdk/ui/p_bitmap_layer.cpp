#include "p_bitmap_layer.hpp"

PBitmapLayer::PBitmapLayer(BitmapLayer *layer)
    : PLayerOf(layer, bitmap_layer_get_layer(layer)) {}

void PBitmapLayer::setBitmap(std::unique_ptr<PBitmap> bitmap) {
  bitmap_layer_set_bitmap(layer, bitmap ? bitmap->getBitmap() : nullptr);
  this->bitmap = std::move(bitmap);
}
