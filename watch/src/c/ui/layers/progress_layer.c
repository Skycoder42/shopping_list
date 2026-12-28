#include "progress_layer.h"

struct ProgressLayer {
  BitmapLayer *layer;
  GBitmap *icon;
};

ProgressLayer *progress_layer_create(GRect frame) {
  AUTO_VAR(GBitmap) progressIcon =
      gbitmap_create_with_resource(RESOURCE_ID_ICON_LOADING);
  AUTO_VAR(BitmapLayer) bitmapLayer = bitmap_layer_create(frame);
  AUTO_FREE ProgressLayer *layer = calloc(1, sizeof(ProgressLayer));
  if (!progressIcon || !bitmapLayer || !layer) {
    return NULL;
  }

  bitmap_layer_set_alignment(bitmapLayer, GAlignCenter);
  bitmap_layer_set_compositing_mode(bitmapLayer, GCompOpSet);
  bitmap_layer_set_bitmap(bitmapLayer, progressIcon);

  layer->layer = TAKE(bitmapLayer);
  layer->icon = TAKE(progressIcon);
  return TAKE(layer);
};

void progress_layer_destroy(ProgressLayer *layer) {
  if (!layer) {
    return;
  }

  DESTROY(bitmap_layer_destroy, layer->layer);
  DESTROY(gbitmap_destroy, layer->icon);
  DESTROY(free, layer);
}

Layer *progress_layer_get_layer(ProgressLayer *layer) {
  ASSERT(layer);
  ASSERT(layer->layer);
  return bitmap_layer_get_layer(layer->layer);
}
