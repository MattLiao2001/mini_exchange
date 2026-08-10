#include "exchange/core/order.hpp"
#include <cassert>
int main() {
  exchange::Order order{7, "AAPL", exchange::Side::Buy, exchange::OrderType::Limit,
                        15000, 100, 100, 42, exchange::OrderStatus::New};
  assert(order.id == 7 && order.symbol == "AAPL" && order.remaining_quantity == order.quantity);
}
