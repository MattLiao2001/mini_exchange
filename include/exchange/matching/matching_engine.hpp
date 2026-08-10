#pragma once
#include "exchange/core/trade.hpp"
#include "exchange/orderbook/order_book.hpp"
#include <vector>

namespace exchange {
class MatchingEngine {
 public:
  std::vector<Trade> process(Order incoming, OrderBook& book);
 private:
  TradeId next_trade_id_{1};
};
}  // namespace exchange

