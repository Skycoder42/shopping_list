#pragma once

#include "../../sdk/pebble.hpp"

class PMenuLayer {
public:
  PMenuLayer(const PMenuLayer &) = delete;
  PMenuLayer &operator=(const PMenuLayer &) = delete;

protected:
  PMenuLayer(GRect bounds);
  virtual ~PMenuLayer();

  virtual uint16_t getNumRows(uint16_t sectionIndex);
  virtual void drawRow(GContext *ctx, const Layer *cellLayer,
                       MenuIndex *cellIndex);

private:
  MenuLayer *layer;

  template <auto Method> struct Dispatch;
};
