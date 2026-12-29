#include "progress_layer.h"
#include "util/sdk_attrs.h"

DECLARE_INITIALIZERS(ProgressLayer, progress_layer, GRect frame)

struct ProgressLayer {
  BitmapLayer *layer;
  GBitmap *icon;
};

static inline ProgressLayerInit *_progress_layer_alloc(GRect frame) {
  AUTO_FREE ProgressLayer *layer = calloc(1, sizeof(ProgressLayer));
  AUTO_VAR(BitmapLayer) bitmapLayer = bitmap_layer_create(frame);
  AUTO_VAR(GBitmap) progressIcon =
      gbitmap_create_with_resource(RESOURCE_ID_ICON_LOADING);
  if (!progressIcon || !bitmapLayer || !layer) {
    return NULL;
  }
  layer->layer = TAKE(bitmapLayer);
  layer->icon = TAKE(progressIcon);
  return TAKE(layer);
}

ProgressLayer *progress_layer_create(GRect frame) {
  AUTO_VAR(ProgressLayerInit) this = _progress_layer_alloc(frame);
  if (!this) {
    return NULL;
  }

  bitmap_layer_set_alignment(this->layer, GAlignCenter);
  bitmap_layer_set_compositing_mode(this->layer, GCompOpSet);
  bitmap_layer_set_bitmap(this->layer, this->icon);

  return TAKE(this);
};

void progress_layer_destroy(ProgressLayer *layer) {
  if (!layer) {
    return;
  }

  _progress_layer_free(layer);
}

static inline void _progress_layer_free(ProgressLayer *layer) {
  DESTROY(bitmap_layer_destroy, layer->layer);
  DESTROY(gbitmap_destroy, layer->icon);
  DESTROY(free, layer);
}

Layer *progress_layer_get_layer(ProgressLayer *layer) {
  ASSERT(layer);
  ASSERT(layer->layer);
  return bitmap_layer_get_layer(layer->layer);
}
