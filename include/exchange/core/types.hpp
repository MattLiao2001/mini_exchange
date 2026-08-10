#pragma once

#include <cstdint>
#include <string>

namespace exchange {
using Price = std::int64_t;
using Quantity = std::uint64_t;
using OrderId = std::uint64_t;
using TradeId = std::uint64_t;
using Symbol = std::string;
using Timestamp = std::uint64_t;

enum class Side { Buy, Sell };
enum class OrderType { Limit, Market };
enum class OrderStatus { New, PartiallyFilled, Filled, Cancelled, Rejected };
}  // namespace exchange

