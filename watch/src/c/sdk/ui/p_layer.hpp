#pragma once

#include "../wrapper/sdk.hpp"
#include <memory>
#include <utility>
#include <vector>

class PLayer {
public:
  PLayer(const PLayer &) = delete;
  PLayer &operator=(const PLayer &) = delete;
  virtual ~PLayer() = default;

  GRect getFrame() const {
    return layer_get_frame(this->layer);
  }

  void setFrame(const GRect &frame) {
    layer_set_frame(this->layer, frame);
  }

  GRect getBounds() const {
    return layer_get_bounds(this->layer);
  }

  void setBounds(const GRect &bounds) {
    layer_set_bounds(this->layer, bounds);
  }

  GRect getUnobstructedBounds() const {
    return layer_get_unobstructed_bounds(this->layer);
  }

  GPoint convertPointToScreen(const GPoint &point) const {
    return layer_convert_point_to_screen(this->layer, point);
  }

  GRect convertRectToScreen(const GRect &rect) const {
    return layer_convert_rect_to_screen(this->layer, rect);
  }

  bool getHidden() const {
    return layer_get_hidden(this->layer);
  }

  void setHidden(bool hidden) {
    layer_set_hidden(this->layer, hidden);
  }

  bool getClips() const {
    return layer_get_clips(this->layer);
  }

  void setClips(bool clips) {
    layer_set_clips(this->layer, clips);
  }

  template <typename T> T &addChild(std::unique_ptr<T> child) {
    T &ref = *child;
    adoptChild(std::move(child));
    return ref;
  }

  template <typename T, typename... Args> T &createChild(Args &&...args) {
    return addChild(std::make_unique<T>(std::forward<Args>(args)...));
  }

  void removeChildLayers() {
    children.clear();
  }

protected:
  using DestroyFn = void (*)(void *);

  PLayer(void *handle, Layer *layer, DestroyFn destroy)
      : handle(handle, destroy), layer(layer) {}

  PLayer(Layer *layer) : handle(nullptr, nullptr), layer(layer) {}

  Layer *getLayer() const {
    return this->layer;
  }

private:
  std::unique_ptr<void, DestroyFn> handle;
  Layer *layer;
  // children must be after handle so they are destroyed first
  std::vector<std::unique_ptr<PLayer>> children;

  void adoptChild(std::unique_ptr<PLayer> child);
};

template <typename T, void (*Destroy)(T *)> class PLayerOf : public PLayer {
protected:
  PLayerOf(T *sdk, Layer *layer)
      : PLayer(sdk, layer, [](void *p) { Destroy(static_cast<T *>(p)); }),
        layer(sdk) {}

  T *const layer;
};
