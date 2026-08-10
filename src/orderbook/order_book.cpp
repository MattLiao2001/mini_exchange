#include "exchange/orderbook/order_book.hpp"

namespace exchange {
OrderBook::OrderBook(Symbol symbol) : symbol_(std::move(symbol)) {}

void OrderBook::addOrder(Order order) {
  const auto location = Location{order.side, order.price};
  if (order.side == Side::Buy) {
    auto [it, inserted] = bids_.try_emplace(order.price, order.price);
    (void)inserted;
    it->second.add(std::move(order));
  } else {
    auto [it, inserted] = asks_.try_emplace(order.price, order.price);
    (void)inserted;
    it->second.add(std::move(order));
  }
  order_index_[order.id] = location;
}

bool OrderBook::cancelOrder(OrderId id) {
  const auto found = order_index_.find(id);
  if (found == order_index_.end()) return false;
  const auto [side, price] = found->second;
  bool removed = false;
  if (side == Side::Buy) {
    auto level = bids_.find(price);
    removed = level != bids_.end() && level->second.remove(id);
    if (level != bids_.end() && level->second.empty()) bids_.erase(level);
  } else {
    auto level = asks_.find(price);
    removed = level != asks_.end() && level->second.remove(id);
    if (level != asks_.end() && level->second.empty()) asks_.erase(level);
  }
  order_index_.erase(found);
  return removed;
}

std::optional<Price> OrderBook::bestBid() const { return bids_.empty() ? std::nullopt : std::optional{bids_.begin()->first}; }
std::optional<Price> OrderBook::bestAsk() const { return asks_.empty() ? std::nullopt : std::optional{asks_.begin()->first}; }

std::vector<BookLevel> OrderBook::bids() const {
  std::vector<BookLevel> result;
  for (const auto& [price, level] : bids_) result.push_back({price, level.totalQuantity()});
  return result;
}
std::vector<BookLevel> OrderBook::asks() const {
  std::vector<BookLevel> result;
  for (const auto& [price, level] : asks_) result.push_back({price, level.totalQuantity()});
  return result;
}
std::optional<Quantity> OrderBook::remainingQuantity(OrderId id) const {
  const auto found = order_index_.find(id);
  if (found == order_index_.end()) return std::nullopt;
  const auto& location = found->second;
  if (location.side == Side::Buy) {
    const auto level = bids_.find(location.price);
    if (level != bids_.end()) if (const auto* order = level->second.find(id)) return order->remaining_quantity;
  } else {
    const auto level = asks_.find(location.price);
    if (level != asks_.end()) if (const auto* order = level->second.find(id)) return order->remaining_quantity;
  }
  return std::nullopt;
}
}  // namespace exchange
