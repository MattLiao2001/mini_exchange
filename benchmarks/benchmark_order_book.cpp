#include "exchange/core/exchange.hpp"
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
int main(int argc, char** argv) {
  const std::uint64_t count = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 100000;
  exchange::Exchange market;
  const auto start = std::chrono::steady_clock::now();
  for (std::uint64_t i = 0; i < count; ++i)
    market.submitOrder({"BENCH", i % 2 ? exchange::Side::Buy : exchange::Side::Sell,
                        exchange::OrderType::Limit, i % 2 ? 10000 : 10001, 10});
  const auto elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
  std::cout << "Coarse wall-clock benchmark (not production-grade latency data)\nOrders: " << count
            << "\nElapsed: " << std::fixed << std::setprecision(6) << elapsed
            << " sec\nThroughput: " << static_cast<std::uint64_t>(count / elapsed) << " orders/sec\n";
}
