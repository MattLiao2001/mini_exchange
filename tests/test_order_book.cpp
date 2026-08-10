#include "exchange/orderbook/order_book.hpp"
#include <cassert>
int main() {
  exchange::OrderBook book{"AAPL"};
  book.addOrder({1, "AAPL", exchange::Side::Buy, exchange::OrderType::Limit, 100, 10, 10, 1, exchange::OrderStatus::New});
  book.addOrder({2, "AAPL", exchange::Side::Sell, exchange::OrderType::Limit, 102, 20, 20, 2, exchange::OrderStatus::New});
  assert(book.bestBid() == 100 && book.bestAsk() == 102);
  assert(book.cancelOrder(1));
  assert(!book.bestBid() && !book.cancelOrder(999));
}
