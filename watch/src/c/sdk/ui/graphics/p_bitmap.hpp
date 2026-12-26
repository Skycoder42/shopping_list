#pragma once

#include "../../wrapper/sdk.hpp"
#include <memory>

class PBitmap {
public:
  static std::shared_ptr<PBitmap> createWithResource(uint32_t resourceId);

  ~PBitmap();

  PBitmap(const PBitmap &) = delete;
  PBitmap &operator=(const PBitmap &) = delete;

  GBitmap *getBitmap() const;

private:
  GBitmap *bitmap;

  PBitmap(GBitmap *bitmap);
};
