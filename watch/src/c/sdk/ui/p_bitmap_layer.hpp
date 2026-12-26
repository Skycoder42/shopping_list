#pragma once

#include "../wrapper/sdk.hpp"
#include "graphics/p_bitmap.hpp"
#include <memory>

class PBitmapLayer final {
public:
  explicit PBitmapLayer(GRect frame);
  ~PBitmapLayer();

  PBitmapLayer(const PBitmapLayer &) = delete;
  PBitmapLayer &operator=(const PBitmapLayer &) = delete;

  Layer *getLayer() const;

  void setBitmap(std::shared_ptr<PBitmap> bitmap);

  void setAlignment(GAlign alignment);
  void setBackgroundColor(GColor color);
  void setCompositingMode(GCompOp mode);

private:
  BitmapLayer *layer;
  std::shared_ptr<PBitmap> bitmap;
};
