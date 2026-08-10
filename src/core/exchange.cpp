#include "exchange/core/exchange.hpp"
#include <stdexcept>

namespace exchange {
SubmissionResult Exchange::submitOrder(NewOrderRequest request) {
  if (request.symbol.empty() || request.quantity == 0 || (request.type == OrderType::Limit && request.price <= 0))
    throw std::invalid_argument("invalid order request");
  const auto id = next_order_id_++;
  auto [it, inserted] = books_.try_emplace(request.symbol, nullptr);
  if (inserted) it->second = std::make_unique<OrderBook>(request.symbol);
  Order order{id, std::move(request.symbol), request.side, request.type, request.price,
              request.quantity, request.quantity, next_timestamp_++, OrderStatus::New};
  return {id, engine_.process(std::move(order), *it->second)};
}
bool Exchange::cancelOrder(const Symbol& symbol, OrderId id) {
  const auto it = books_.find(symbol);
  return it != books_.end() && it->second->cancelOrder(id);
}
const OrderBook* Exchange::findBook(const Symbol& symbol) const {
  const auto it = books_.find(symbol);
  return it == books_.end() ? nullptr : it->second.get();
}
}  // namespace exchange

