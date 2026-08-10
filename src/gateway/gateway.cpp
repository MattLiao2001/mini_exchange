#include "exchange/gateway/gateway.hpp"

namespace exchange::gateway {
std::optional<std::string> MessageParser::parse(std::string_view message) const {
  if (message.starts_with("NEW|") || message.starts_with("CANCEL|") || message.starts_with("BOOK|"))
    return std::string{message};
  return std::nullopt;
}
void TradingGateway::start() { running_ = true; } // TCP transport is planned for Week 3.
}  // namespace exchange::gateway

