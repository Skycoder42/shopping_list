#pragma once

#include "../../sdk/pebble.hpp"

#include "p_window.hpp"

class PMenuLayer {
public:
  PMenuLayer(const PMenuLayer &) = delete;
  PMenuLayer &operator=(const PMenuLayer &) = delete;

  Layer *getLayer() const;

protected:
  explicit PMenuLayer(PWindow &window, GRect bounds);
  virtual ~PMenuLayer();

  void setNormalColors(GColor background, GColor foreground);
  void setHighlightColors(GColor background, GColor foreground);

  void reloadData();

  virtual int16_t getHeaderHeight(uint16_t sectionIndex);
  virtual void drawHeader(GContext *ctx, const Layer *cellLayer,
                          uint16_t sectionIndex);

  virtual uint16_t getNumRows(uint16_t sectionIndex);
  virtual void drawRow(GContext *ctx, const Layer *cellLayer,
                       MenuIndex *cellIndex);
  virtual void selectClick(MenuIndex *cellIndex);

private:
  MenuLayer *layer;

  template <auto Method> struct Dispatch;
};
