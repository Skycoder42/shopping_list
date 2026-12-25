#pragma once

#include "../../sdk/pebble.hpp"

class PLayer {
public:
  PLayer(const PLayer &) = delete;
  PLayer &operator=(const PLayer &) = delete;

  Layer *getLayer() const;

protected:
  explicit PLayer(GRect frame);
  virtual ~PLayer();

  GRect getBounds() const;

  void setHidden(bool hidden);
  void markDirty();

  virtual void draw(GContext *ctx) = 0;

private:
  Layer *layer;

  static PLayer *&getThis(Layer *layer);

  static void dispatchDraw(Layer *layer, GContext *ctx);
};
