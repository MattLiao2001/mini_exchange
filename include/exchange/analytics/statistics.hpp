#pragma once
#include "exchange/core/types.hpp"

namespace exchange::analytics {
struct Statistics {
  std::uint64_t submitted_orders{};
  std::uint64_t cancelled_orders{};
  std::uint64_t trades{};
  Quantity traded_volume{};
};
}  // namespace exchange::analytics
