# Mini Exchange — C++ 限價委託簿與撮合引擎

Mini Exchange 是以 C++20 製作的教學型電子交易所。專案讓四人團隊能在一個月內分工理解委託、價格時間優先、部分成交與多商品路由，同時保留清楚、容易在面試中解說的程式結構。

> **重要聲明：本專案是簡化的教育用途電子交易所，不適用於真實交易或任何真實資金決策。**

## 架構

```text
交易客戶端 → 交易閘道（預留）→ Exchange → MatchingEngine → OrderBook → Trade → Analytics
```

- `Exchange` 分配委託編號並依商品代號路由。
- 單執行緒 `MatchingEngine` 以委託簿上的價格成交。
- `OrderBook` 使用排序 `std::map` 管理買賣價位；`PriceLevel` 以 FIFO `std::list` 保存委託。
- Gateway、Session 與 Analytics 已建立可編譯的模組邊界，供後續擴充。

詳見[架構說明](docs/architecture.md)及[撮合規則](docs/matching_rules.md)。

## 目前 MVP 功能

- 整數價格 tick（價格比例為 100）、限價單、買賣方向與狀態等領域型別
- 多商品委託簿、最佳買價／賣價、取消委託與價位彙總
- 限價單價格時間優先、部分成交、靜止單價格及成交事件
- 可互動 CLI、單元測試、合成負載工具與粗略 wall-clock benchmark

尚未完成：修改單、完整市場單介面、網路傳輸、非同步 Session、日誌、延遲分位數及正式效能量測。TCP Gateway 預計第三週實作。

## 建置

需求：CMake 3.20 以上及支援 C++20 的編譯器。

```bash
cmake -S . -B build
cmake --build build
```

Windows 多組態產生器可加上 `--config Release`。若不需測試或 benchmark，可分別設定 `-DMINI_EXCHANGE_BUILD_TESTS=OFF`、`-DMINI_EXCHANGE_BUILD_BENCHMARKS=OFF`。

## 執行 CLI

數量在價格之前，價格直接輸入整數 tick；例如 `15000` 顯示為 `150.00`。

```bash
./build/mini_exchange
```

範例：

```text
> BUY AAPL 100 15000
ORDER ACCEPTED id=1
> SELL AAPL 40 14900
ORDER ACCEPTED id=2
TRADE id=1 symbol=AAPL price=150.00 qty=40
> BOOK AAPL
ASK
---
BID
150.00 x 60
> CANCEL AAPL 1
ORDER CANCELLED
> QUIT
```

## 測試與工具

```bash
ctest --test-dir build --output-on-failure
./build/orderbook_benchmark 100000
./build/load_generator 1000
```

Benchmark 只提供粗略吞吐量觀察，不代表正式、可重現的低延遲數據，本文件不預設任何效能結果。

## 四人分工

| 負責人 | 起點 | 主要責任 |
|---|---|---|
| Developer A | `include/exchange/orderbook` | Order、PriceLevel、OrderBook、取消／修改及資料結構 |
| Developer B | `include/exchange/matching` | 限價／市場單、部分成交、優先順序與 Trade |
| Developer C | `include/exchange/gateway` | 協定解析、TCP server/client、Session |
| Developer D | `tests`、`benchmarks`、analytics | 測試、負載、指標、CSV／日誌 |

詳細協作契約見[團隊介面](docs/team_interfaces.md)。

## 一個月路線圖

1. **第 1 週：**核心型別、委託簿、限價撮合與測試。
2. **第 2 週：**取消、修改、市場單、邊界案例與多商品強化。
3. **第 3 週：**TCP server/client、文字協定、Session 與日誌。
4. **第 4 週：**負載、效能統計、文件、展示與修錯。

必要 MVP 不包含無鎖佇列、物件池、風控、行情發布或 GUI；完整範圍見[開發計畫](docs/development_plan.md)。
