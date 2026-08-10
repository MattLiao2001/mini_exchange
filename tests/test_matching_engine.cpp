#include "exchange/matching/matching_engine.hpp"
#include <cassert>

exchange::Order order(exchange::OrderId id, exchange::Side side, exchange::Price price,
                      exchange::Quantity qty, exchange::Timestamp time) {
  return {id, "TEST", side, exchange::OrderType::Limit, price, qty, qty, time, exchange::OrderStatus::New};
}
int main() {
  exchange::MatchingEngine engine;
  {
    exchange::OrderBook book{"TEST"};
    assert(engine.process(order(1, exchange::Side::Buy, 100, 100, 1), book).empty());
    assert(engine.process(order(2, exchange::Side::Sell, 101, 100, 2), book).empty());
  }
  {
    exchange::OrderBook book{"TEST"};
    engine.process(order(3, exchange::Side::Sell, 100, 100, 1), book);
    const auto trades = engine.process(order(4, exchange::Side::Buy, 101, 40, 2), book);
    assert(trades.size() == 1 && trades[0].quantity == 40 && trades[0].price == 100);
    assert(book.remainingQuantity(3) == 60);
  }
  {
    exchange::OrderBook book{"TEST"};
    engine.process(order(5, exchange::Side::Sell, 100, 10, 1), book);
    engine.process(order(6, exchange::Side::Sell, 100, 20, 2), book);
    const auto trades = engine.process(order(7, exchange::Side::Buy, 100, 15, 3), book);
    assert(trades.size() == 2);
    assert(trades[0].sell_order_id == 5 && trades[0].quantity == 10);
    assert(trades[1].sell_order_id == 6 && trades[1].quantity == 5);
    assert(book.remainingQuantity(6) == 15);
  }
}
