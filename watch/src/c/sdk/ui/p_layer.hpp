#pragma once

#include "../wrapper/sdk.hpp"

class PLayer {
public:
  PLayer(const PLayer &) = delete;
  PLayer &operator=(const PLayer &) = delete;
  virtual ~PLayer() = default;

  GRect getFrame() const {
    return layer_get_frame(this->getLayer());
  }

  void setFrame(const GRect &frame) {
    layer_set_frame(this->getLayer(), frame);
  }

  GRect getBounds() const {
    return layer_get_bounds(this->getLayer());
  }

  void setBounds(const GRect &bounds) {
    layer_set_bounds(this->getLayer(), bounds);
  }

  GRect getUnobstructedBounds() const {
    return layer_get_unobstructed_bounds(this->getLayer());
  }

  GPoint convertPointToScreen(const GPoint &point) const {
    return layer_convert_point_to_screen(this->getLayer(), point);
  }

  GRect convertRectToScreen(const GRect &rect) const {
    return layer_convert_rect_to_screen(this->getLayer(), rect);
  }

  bool getHidden() const {
    return layer_get_hidden(this->getLayer());
  }

  void setHidden(bool hidden) {
    layer_set_hidden(this->getLayer(), hidden);
  }

  bool getClips() const {
    return layer_get_clips(this->getLayer());
  }

  void setClips(bool clips) {
    layer_set_clips(this->getLayer(), clips);
  }

protected:
  PLayer() = default;

  virtual Layer *getLayer() const = 0;
};
