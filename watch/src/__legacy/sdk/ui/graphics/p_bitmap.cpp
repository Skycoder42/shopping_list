
#include "p_bitmap.hpp"
#include <memory>

PBitmap::PBitmap(GBitmap *bitmap) : bitmap(bitmap) {}

PBitmap::~PBitmap() {
  gbitmap_destroy(bitmap);
}

std::unique_ptr<PBitmap> PBitmap::createWithResource(uint32_t resourceId) {
  auto bitmap = gbitmap_create_with_resource(resourceId);
  if (bitmap == nullptr) {
    return nullptr;
  }

  return std::unique_ptr<PBitmap>(new PBitmap(bitmap));
}

GBitmap *PBitmap::getBitmap() const {
  return bitmap;
}
