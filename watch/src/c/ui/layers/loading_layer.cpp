#include "loading_layer.hpp"

LoadingLayer::LoadingLayer(GRect frame) : PLayer(frame) {
  setHidden(true);
}

void LoadingLayer::start() {
  if (timer) {
    return;
  }
  setHidden(false);
  timer.reset(app_timer_register(INTERVAL_MS, tick, this));
}

void LoadingLayer::stop() {
  timer.reset();
  setHidden(true);
}

void LoadingLayer::draw(GContext *ctx) {
  graphics_context_set_stroke_color(ctx, GColorWhite);
  graphics_context_set_stroke_width(ctx, 2);
  graphics_draw_arc(ctx, grect_inset(getBounds(), GEdgeInsets(1)),
                    GOvalScaleModeFitCircle, DEG_TO_TRIGANGLE(angle),
                    DEG_TO_TRIGANGLE(angle + 270));
}

void LoadingLayer::tick(void *context) {
  auto *self = static_cast<LoadingLayer *>(context);
  // This timer has just fired, so it must not be cancelled anymore
  static_cast<void>(self->timer.release());

  self->angle = (self->angle + 30) % 360;
  self->markDirty();
  self->timer.reset(app_timer_register(INTERVAL_MS, tick, self));
}
