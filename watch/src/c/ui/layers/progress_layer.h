#pragma once

#include "util/base.h"

typedef struct ProgressLayer ProgressLayer;

void progress_layer_destroy(ProgressLayer *layer);

ProgressLayer *progress_layer_create(GRect frame)
    SDK_OWNED_BY(progress_layer_destroy);

DEFINE_AUTO_DESTROY(ProgressLayer, progress_layer_destroy)

Layer *progress_layer_get_layer(ProgressLayer *layer);
