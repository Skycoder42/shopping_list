#pragma once

#include "../../sdk/pebble.hpp"
#include "../../sdk/pebble_ptr.hpp"
#include "../core/p_layer.hpp"

class LoadingLayer : public PLayer {
public:
  explicit LoadingLayer(GRect frame);

  void start();
  void stop();

protected:
  void draw(GContext *ctx) override;

private:
  static constexpr uint32_t INTERVAL_MS = 100;

  AppTimerPtr timer;
  int angle = 0;

  static void tick(void *context);
};
