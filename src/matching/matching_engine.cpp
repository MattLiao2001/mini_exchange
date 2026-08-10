#include "exchange/matching/matching_engine.hpp"
#include <algorithm>

namespace exchange {
std::vector<Trade> MatchingEngine::process(Order incoming, OrderBook& book) {
  std::vector<Trade> trades;
  auto execute = [&](Order& resting, Price resting_price) {
    const Quantity quantity = std::min(incoming.remaining_quantity, resting.remaining_quantity);
    incoming.remaining_quantity -= quantity;
    resting.remaining_quantity -= quantity;
    incoming.status = incoming.remaining_quantity ? OrderStatus::PartiallyFilled : OrderStatus::Filled;
    resting.status = resting.remaining_quantity ? OrderStatus::PartiallyFilled : OrderStatus::Filled;
    trades.push_back({next_trade_id_++, book.symbol(),
      incoming.side == Side::Buy ? incoming.id : resting.id,
      incoming.side == Side::Sell ? incoming.id : resting.id,
      resting_price, quantity, incoming.timestamp});
  };

  if (incoming.side == Side::Buy) {
    while (incoming.remaining_quantity && !book.asks_.empty()) {
      auto level_it = book.asks_.begin();
      if (incoming.type == OrderType::Limit && incoming.price < level_it->first) break;
      auto& level = level_it->second;
      auto& resting = level.front();
      const auto resting_id = resting.id;
      execute(resting, level_it->first);
      if (resting.remaining_quantity == 0) { level.popFront(); book.order_index_.erase(resting_id); }
      if (level.empty()) book.asks_.erase(level_it);
    }
  } else {
    while (incoming.remaining_quantity && !book.bids_.empty()) {
      auto level_it = book.bids_.begin();
      if (incoming.type == OrderType::Limit && incoming.price > level_it->first) break;
      auto& level = level_it->second;
      auto& resting = level.front();
      const auto resting_id = resting.id;
      execute(resting, level_it->first);
      if (resting.remaining_quantity == 0) { level.popFront(); book.order_index_.erase(resting_id); }
      if (level.empty()) book.bids_.erase(level_it);
    }
  }
  if (incoming.remaining_quantity && incoming.type == OrderType::Limit) book.addOrder(std::move(incoming));
  return trades;
}
}  // namespace exchange

