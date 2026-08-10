#pragma once
#include "exchange/core/types.hpp"

namespace exchange {
struct Order {
  OrderId id{};
  Symbol symbol;
  Side side{Side::Buy};
  OrderType type{OrderType::Limit};
  Price price{};
  Quantity quantity{};
  Quantity remaining_quantity{};
  Timestamp timestamp{};
  OrderStatus status{OrderStatus::New};
};

struct NewOrderRequest {
  Symbol symbol;
  Side side{Side::Buy};
  OrderType type{OrderType::Limit};
  Price price{};
  Quantity quantity{};
};
}  // namespace exchange

