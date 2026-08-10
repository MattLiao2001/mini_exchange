#pragma once
#include "exchange/orderbook/price_level.hpp"
#include <functional>
#include <map>
#include <optional>
#include <unordered_map>
#include <vector>

namespace exchange {
class MatchingEngine;
struct BookLevel { Price price; Quantity quantity; };

class OrderBook {
 public:
  explicit OrderBook(Symbol symbol);
  void addOrder(Order order);
  bool cancelOrder(OrderId id);
  std::optional<Price> bestBid() const;
  std::optional<Price> bestAsk() const;
  const Symbol& symbol() const { return symbol_; }
  std::vector<BookLevel> bids() const;
  std::vector<BookLevel> asks() const;
  std::optional<Quantity> remainingQuantity(OrderId id) const;

 private:
  friend class MatchingEngine;
  struct Location { Side side; Price price; };
  Symbol symbol_;
  std::map<Price, PriceLevel, std::greater<Price>> bids_;
  std::map<Price, PriceLevel> asks_;
  std::unordered_map<OrderId, Location> order_index_;
};
}  // namespace exchange

