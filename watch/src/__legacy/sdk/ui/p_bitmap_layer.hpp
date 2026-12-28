#pragma once

#include <memory>

#include "../wrapper/sdk.hpp"
#include "graphics/p_bitmap.hpp"
#include "p_layer.hpp"

class PBitmapLayer final : public PLayerOf<BitmapLayer, bitmap_layer_destroy> {
public:
  explicit PBitmapLayer(const GRect &frame)
      : PBitmapLayer(bitmap_layer_create(frame)) {}

  void setBitmap(std::unique_ptr<PBitmap> bitmap);

  void setAlignment(GAlign alignment) {
    bitmap_layer_set_alignment(layer, alignment);
  }

  void setBackgroundColor(GColor color) {
    bitmap_layer_set_background_color(layer, color);
  }

  void setCompositingMode(GCompOp mode) {
    bitmap_layer_set_compositing_mode(layer, mode);
  }

private:
  explicit PBitmapLayer(BitmapLayer *layer);

  std::unique_ptr<PBitmap> bitmap;
};
