#include "p_menu_layer.hpp"

template <typename R, typename... Args, R (PMenuLayer::*Method)(Args...)>
struct PMenuLayer::Dispatch<Method> {
  static R call(Args... args, void *context) {
    auto *self = static_cast<PMenuLayer *>(context);
    return (self->*Method)(args...);
  }

  static R call(MenuLayer *, Args... args, void *context) {
    return call(args..., context);
  }
};

PMenuLayer::PMenuLayer(PWindow &window, MenuLayer *layer)
    : PLayerOf(layer, menu_layer_get_layer(layer)), window(window) {
  menu_layer_set_click_config_onto_window(layer, window.getWindow());
  menu_layer_set_callbacks(
      layer, this,
      MenuLayerCallbacks{
          .get_num_rows = Dispatch<&PMenuLayer::getNumRows>::call,
          .get_header_height = Dispatch<&PMenuLayer::getHeaderHeight>::call,
          .draw_row = Dispatch<&PMenuLayer::drawRow>::call,
          .draw_header = Dispatch<&PMenuLayer::drawHeader>::call,
          .select_click = Dispatch<&PMenuLayer::selectClick>::call,
      });
}

PMenuLayer::~PMenuLayer() {
  window_set_click_config_provider(window.getWindow(), nullptr);
}

int16_t PMenuLayer::getHeaderHeight(uint16_t sectionIndex) {
  return 0;
}

void PMenuLayer::drawHeader(GContext *ctx, const Layer *cellLayer,
                            uint16_t sectionIndex) {}

uint16_t PMenuLayer::getNumRows(uint16_t sectionIndex) {
  return 0;
}

void PMenuLayer::drawRow(GContext *ctx, const Layer *cellLayer,
                         MenuIndex *cellIndex) {}

void PMenuLayer::selectClick(MenuIndex *cellIndex) {}
