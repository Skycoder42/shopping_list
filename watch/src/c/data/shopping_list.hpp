#pragma once

#include <string>

#include "../sdk/pebble.hpp"

struct ShoppingList {
  Uuid id;
  std::string name;
  uint16_t numItems;
};
