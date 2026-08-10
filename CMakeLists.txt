cmake_minimum_required(VERSION 3.20)
project(MiniExchange VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MINI_EXCHANGE_BUILD_TESTS "Build unit tests" ON)
option(MINI_EXCHANGE_BUILD_BENCHMARKS "Build coarse benchmarks" ON)

add_library(exchange
    src/core/exchange.cpp
    src/orderbook/order_book.cpp
    src/matching/matching_engine.cpp
    src/gateway/gateway.cpp
    src/analytics/statistics.cpp)
target_include_directories(exchange PUBLIC include)
if(MSVC)
  target_compile_options(exchange PRIVATE /W4 /permissive-)
else()
  target_compile_options(exchange PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(mini_exchange src/main.cpp)
target_link_libraries(mini_exchange PRIVATE exchange)
add_executable(exchange_server apps/exchange_server.cpp)
target_link_libraries(exchange_server PRIVATE exchange)
add_executable(trading_client apps/trading_client.cpp)
target_link_libraries(trading_client PRIVATE exchange)
add_executable(load_generator tools/load_generator.cpp)
target_link_libraries(load_generator PRIVATE exchange)

if(MINI_EXCHANGE_BUILD_BENCHMARKS)
  add_executable(orderbook_benchmark benchmarks/benchmark_order_book.cpp)
  target_link_libraries(orderbook_benchmark PRIVATE exchange)
endif()

if(MINI_EXCHANGE_BUILD_TESTS)
  enable_testing()
  foreach(test_name IN ITEMS order order_book matching_engine)
    add_executable(test_${test_name} tests/test_${test_name}.cpp)
    target_link_libraries(test_${test_name} PRIVATE exchange)
    add_test(NAME ${test_name} COMMAND test_${test_name})
  endforeach()
endif()

