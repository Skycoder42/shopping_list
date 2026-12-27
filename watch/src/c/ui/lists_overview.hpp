#pragma once

#include <pebble.hpp>

class ListsOverview : public PWindow {
public:
  explicit ListsOverview();

protected:
  void onLoad() override;
  void onUnload() override;
};
