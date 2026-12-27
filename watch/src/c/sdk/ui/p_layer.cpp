
#include "p_layer.hpp"
#include <memory>

void PLayer::adoptChild(std::unique_ptr<PLayer> child) {
  layer_add_child(this->getLayer(), child->getLayer());
  this->children.push_back(std::move(child));
}
