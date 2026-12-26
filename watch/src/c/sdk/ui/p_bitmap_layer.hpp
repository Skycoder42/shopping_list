#pragma once

#include <memory>

#include "../wrapper/sdk.hpp"
#include "graphics/p_bitmap.hpp"
#include "p_layer.hpp"

class PBitmapLayer final : public PLayer {
public:
  explicit PBitmapLayer(GRect frame);
  ~PBitmapLayer();

  void setBitmap(std::shared_ptr<PBitmap> bitmap);

  void setAlignment(GAlign alignment);
  void setBackgroundColor(GColor color);
  void setCompositingMode(GCompOp mode);

protected:
  Layer *getLayer() const;

private:
  BitmapLayer *layer;
  std::shared_ptr<PBitmap> bitmap;
};
