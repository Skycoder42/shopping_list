#pragma once

#include <string>

#include <pebble.hpp>

struct ShoppingList {
  Uuid id;
  std::string name;
  uint16_t numItems;
};
