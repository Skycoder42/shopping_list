#pragma once

#include "../wrapper/sdk.hpp"

#include "p_layer.hpp"
#include "p_window.hpp"

class PMenuLayer : public PLayerOf<MenuLayer, menu_layer_destroy> {
protected:
  explicit PMenuLayer(PWindow &window, GRect frame)
      : PMenuLayer(window, menu_layer_create(frame)) {}
  virtual ~PMenuLayer();

  void setNormalColors(GColor background, GColor foreground) {
    menu_layer_set_normal_colors(layer, background, foreground);
  }

  void setHighlightColors(GColor background, GColor foreground) {
    menu_layer_set_highlight_colors(layer, background, foreground);
  }

  void reloadData() {
    menu_layer_reload_data(layer);
  }

  virtual int16_t getHeaderHeight(uint16_t sectionIndex);
  virtual void drawHeader(GContext *ctx, const Layer *cellLayer,
                          uint16_t sectionIndex);

  virtual uint16_t getNumRows(uint16_t sectionIndex);
  virtual void drawRow(GContext *ctx, const Layer *cellLayer,
                       MenuIndex *cellIndex);
  virtual void selectClick(MenuIndex *cellIndex);

private:
  PWindow &window;

  explicit PMenuLayer(PWindow &window, MenuLayer *layer);

  template <auto Method> struct Dispatch;
};
