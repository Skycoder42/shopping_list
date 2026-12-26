#pragma once

#include "../wrapper/sdk.hpp"
#include "ui/p_layer.hpp"

class PCustomLayer : public PLayer {
protected:
  explicit PCustomLayer(GRect frame);
  virtual ~PCustomLayer();

  Layer *getLayer() const;

  void markDirty() {
    layer_mark_dirty(getLayer());
  }

  virtual void draw(GContext *ctx) = 0;

private:
  Layer *layer;

  static PCustomLayer *&getThis(Layer *layer);
  static void dispatchDraw(Layer *layer, GContext *ctx);
};
