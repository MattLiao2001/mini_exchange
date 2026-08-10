#pragma once
#include "exchange/core/order.hpp"
#include <list>

namespace exchange {
class PriceLevel {
 public:
  explicit PriceLevel(Price price) : price_(price) {}
  void add(Order order) { orders_.push_back(std::move(order)); }
  bool remove(OrderId id) {
    for (auto it = orders_.begin(); it != orders_.end(); ++it) {
      if (it->id == id) { orders_.erase(it); return true; }
    }
    return false;
  }
  Order& front() { return orders_.front(); }
  const Order& front() const { return orders_.front(); }
  void popFront() { orders_.pop_front(); }
  bool empty() const { return orders_.empty(); }
  Price price() const { return price_; }
  Quantity totalQuantity() const {
    Quantity total = 0;
    for (const auto& order : orders_) total += order.remaining_quantity;
    return total;
  }
  std::size_t orderCount() const { return orders_.size(); }
  const Order* find(OrderId id) const {
    for (const auto& order : orders_) if (order.id == id) return &order;
    return nullptr;
  }

 private:
  // std::list preserves FIFO order and enables stable iterators for a future O(1)
  // cancellation index; the MVP cancellation implementation deliberately scans.
  Price price_;
  std::list<Order> orders_;
};
}  // namespace exchange
