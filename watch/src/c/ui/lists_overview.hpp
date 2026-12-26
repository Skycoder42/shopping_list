#pragma once

#include <optional>

#include <pebble.hpp>

#include "c/ui/lists_menu.hpp"

class ListsOverview : public PWindow {
public:
  explicit ListsOverview();

protected:
  void onLoad() override;
  void onUnload() override;

private:
  std::optional<ListsMenu> menuLayer;
};
