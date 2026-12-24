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

PMenuLayer::PMenuLayer(GRect bounds) : layer(menu_layer_create(bounds)) {
  menu_layer_set_callbacks(
      layer, this,
      MenuLayerCallbacks{
          .get_num_rows = Dispatch<&PMenuLayer::getNumRows>::call,
          .draw_row = Dispatch<&PMenuLayer::drawRow>::call,
      });
}

PMenuLayer::~PMenuLayer() {
  menu_layer_destroy(layer);
}
