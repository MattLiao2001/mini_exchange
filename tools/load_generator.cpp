#include "exchange/core/exchange.hpp"
#include <cstdlib>
#include <iostream>
int main(int argc, char** argv) {
  const std::uint64_t count = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 1000;
  exchange::Exchange market;
  for (std::uint64_t i = 0; i < count; ++i)
    market.submitOrder({"LOAD", i % 2 ? exchange::Side::Buy : exchange::Side::Sell,
                        exchange::OrderType::Limit, static_cast<exchange::Price>(10000 + i % 10), 1});
  std::cout << "Generated " << count << " synthetic orders.\n";
}
