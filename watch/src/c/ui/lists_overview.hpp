#pragma once

#include <optional>

#include <pebble.hpp>

#include "c/ui/lists_menu.hpp"
#include "ui/p_bitmap_layer.hpp"
#include "ui/p_status_bar_layer.hpp"

class ListsOverview : public PWindow {
public:
  explicit ListsOverview();

protected:
  void onLoad() override;
  void onUnload() override;

private:
  std::optional<PStatusBarLayer> statusBar;
  std::optional<PBitmapLayer> loadingIcon;

  std::optional<ListsMenu> menu;
};
