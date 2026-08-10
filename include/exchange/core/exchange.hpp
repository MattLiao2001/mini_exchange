#pragma once
#include "exchange/core/order.hpp"
#include "exchange/matching/matching_engine.hpp"
#include <memory>
#include <unordered_map>

namespace exchange {
struct SubmissionResult { OrderId order_id; std::vector<Trade> trades; };
class Exchange {
 public:
  SubmissionResult submitOrder(NewOrderRequest request);
  bool cancelOrder(const Symbol& symbol, OrderId id);
  const OrderBook* findBook(const Symbol& symbol) const;
 private:
  std::unordered_map<Symbol, std::unique_ptr<OrderBook>> books_;
  MatchingEngine engine_;
  OrderId next_order_id_{1};
  Timestamp next_timestamp_{1};
};
}  // namespace exchange

