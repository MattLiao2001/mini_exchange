# 系統架構

```text
Trading Client
      |
      v
Trading Gateway
      |
      v
   Exchange
      |
      v
Matching Engine
      |
      v
  Order Book
      |
      v
 Trade Events
      |
      v
  Analytics
```

交易客戶端產生指令；第三週才會加入的 Gateway 負責 TCP 連線、Session 與文字協定，不應包含撮合規則。`Exchange` 分配 ID 並把每個商品送到獨立 `OrderBook`。`MatchingEngine` 是單執行緒的規則執行者，依最佳價格與 FIFO 順序產生 `Trade`。Analytics 日後只消費事件，不改動委託簿。

買方價位以降冪 `std::map` 排列，所以開頭是最高買價；賣方以升冪排列，所以開頭是最低賣價。每個 `PriceLevel` 使用 `std::list`：相較 `deque` 有較多配置成本，但 iterator 穩定，日後可讓取消索引直接指到節點。MVP 為保持易懂仍使用線性掃描取消，同時以 `unordered_map` 先定位方向與價位。

所有價格都是整數 tick，避免浮點誤差。核心不依賴網路或 UI，因此能獨立測試，也能讓團隊平行開發。

