#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace exchange::gateway {
struct Session { std::uint64_t id{}; };
class MessageParser {
 public: std::optional<std::string> parse(std::string_view message) const;
};
class TradingGateway {
 public: void start(); bool running() const { return running_; }
 private: bool running_{false};
};
}  // namespace exchange::gateway
