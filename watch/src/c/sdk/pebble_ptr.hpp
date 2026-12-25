#pragma once

#include <memory>

#include "pebble.hpp"

template <auto Cleanup> struct PebbleDeleter {
  template <typename T> void operator()(T *ptr) const {
    Cleanup(ptr);
  }
};

template <typename T, auto Cleanup>
using PebblePtr = std::unique_ptr<T, PebbleDeleter<Cleanup>>;

using AppTimerPtr = PebblePtr<AppTimer, app_timer_cancel>;
