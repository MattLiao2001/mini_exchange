# 四人團隊介面

## Developer A — Order Book
負責 Order、PriceLevel、OrderBook、Cancel／Modify 與簿的資料結構。先由 `order_book.hpp` 的公開查詢與取消語意開始，不應自行產生 Trade。

## Developer B — Matching Engine
負責 MatchingEngine、限價單、市場單、部分成交、價格時間優先與 Trade 生成。輸入是完整 `Order` 及目標 `OrderBook`，輸出是 `std::vector<Trade>`；成交價永遠採靜止單價格。

## Developer C — Gateway / Networking
負責 TradingGateway、MessageParser、TCP server/client、Session 與協定。預計協定如 `NEW|AAPL|BUY|LIMIT|15000|100`、`CANCEL|AAPL|123`、`BOOK|AAPL`。只把驗證後的 `NewOrderRequest` 交給 Exchange，不直接存取簿內部。

## Developer D — Testing / Benchmark / Analytics
負責測試、benchmark、load generator、效能指標、CSV／log 輸出及未來視覺化。Analytics 應消費提交／取消／成交事件，而不影響撮合結果。

## 共同契約

- `core/types.hpp` 的整數型別及 enum 是跨模組語言，變更需團隊共同確認。
- Exchange 是 Gateway 的唯一寫入入口；MatchingEngine 是 OrderBook 內部撮合狀態的唯一協調者。
- 新功能先以測試描述行為；公開 header 保持小且不洩漏 TCP 或分析實作。
- 每個分支提交前均執行 CMake build 與 CTest，避免阻塞其他工作流。
