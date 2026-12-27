#pragma once

#include "../wrapper/sdk.hpp"
#include "ui/p_layer.hpp"

class PCustomLayer : public PLayerOf<Layer, layer_destroy> {
protected:
  explicit PCustomLayer(const GRect &frame)
      : PCustomLayer(layer_create_with_data(frame, sizeof(PCustomLayer *))) {}

  void markDirty() {
    layer_mark_dirty(getLayer());
  }

  virtual void draw(GContext *ctx) = 0;

private:
  explicit PCustomLayer(Layer *layer);

  static PCustomLayer *&getThis(Layer *layer);
  static void dispatchDraw(Layer *layer, GContext *ctx);
};
