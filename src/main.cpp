#include "exchange/core/exchange.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
void printPrice(exchange::Price price) { std::cout << price / 100 << '.' << std::setw(2) << std::setfill('0') << price % 100 << std::setfill(' '); }
void printBook(const exchange::OrderBook* book) {
  if (!book) { std::cout << "BOOK NOT FOUND\n"; return; }
  std::cout << "ASK\n";
  for (const auto& level : book->asks()) { printPrice(level.price); std::cout << " x " << level.quantity << '\n'; }
  std::cout << "---\nBID\n";
  for (const auto& level : book->bids()) { printPrice(level.price); std::cout << " x " << level.quantity << '\n'; }
}
}

int main() {
  exchange::Exchange market;
  std::cout << "Mini Exchange（輸入 HELP 查看指令）\n";
  for (std::string line; std::cout << "> " && std::getline(std::cin, line);) {
    std::istringstream input(line); std::string command; input >> command;
    if (command == "QUIT") break;
    if (command == "HELP") { std::cout << "BUY/SELL SYMBOL QTY PRICE | BOOK SYMBOL | CANCEL SYMBOL ID | QUIT\n"; continue; }
    if (command == "BOOK") { std::string symbol; input >> symbol; printBook(market.findBook(symbol)); continue; }
    if (command == "CANCEL") { std::string symbol; exchange::OrderId id; input >> symbol >> id; std::cout << (market.cancelOrder(symbol, id) ? "ORDER CANCELLED\n" : "ORDER NOT FOUND\n"); continue; }
    if (command == "BUY" || command == "SELL") {
      std::string symbol; exchange::Quantity quantity; exchange::Price price;
      if (!(input >> symbol >> quantity >> price)) { std::cout << "INVALID COMMAND\n"; continue; }
      try {
        auto result = market.submitOrder({symbol, command == "BUY" ? exchange::Side::Buy : exchange::Side::Sell, exchange::OrderType::Limit, price, quantity});
        std::cout << "ORDER ACCEPTED id=" << result.order_id << '\n';
        for (const auto& trade : result.trades) { std::cout << "TRADE id=" << trade.id << " symbol=" << trade.symbol << " price="; printPrice(trade.price); std::cout << " qty=" << trade.quantity << '\n'; }
      } catch (const std::exception& error) { std::cout << "ORDER REJECTED: " << error.what() << '\n'; }
      continue;
    }
    if (!command.empty()) std::cout << "UNKNOWN COMMAND\n";
  }
}
