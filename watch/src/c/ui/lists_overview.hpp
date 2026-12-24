#pragma once

#include <string>
#include <vector>

#include "c/ui/core/p_window.hpp"

struct ShoppingList {
  std::string name;
};

class ListsOverview : public PWindow {
public:
  ListsOverview();

protected:
  void on_load() override;
  void on_unload() override;

  void on_appear() override;

private:
  std::vector<ShoppingList> _shopping_lists;
};
