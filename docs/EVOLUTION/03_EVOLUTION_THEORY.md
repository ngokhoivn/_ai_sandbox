# 03. Thuyết Tiến Hóa Citta — Carbon vs Protein

**Invariant Evidence:** INV-CORE-057 (Conservation Law), INV-CORE-023 (Layout v3.0)
**Code:** `zen_dharma.hpp` (`DNA_VOID_SIZE = 16 - INVARIANT_PILLARS`)

---

## 1. Phần Tĩnh vs Phần Động Của DNA (INV-CORE-062)

| Thành phần | Giá trị | Cõi | Lý do |
|---|---|---|---|
| `AXIS_COUNT` | 10 | **TĨNH** (loài) | Đặc tính loài — như 46 nhiễm sắc thể |
| `DRAWER_COUNT` | 6 | **TĨNH** (loài) | 5 giác quan + 1 ý thức |
| `sizeof(SoulboundDNA)` | 32 | **TĨNH** (vật lý) | Giới hạn không gian |
| `INSTINCT_COUNT` | 3 | **TĨNH** (loài) | Bản năng cốt lõi |
| Van Manas↔Śūnyatā | 1 van | **TĨNH** (cấu trúc) | Cầu nối duy nhất |
| `INVARIANT_PILLARS` (N) | MANDALA_FAN_OUT | **TĨNH** (loài) nhưng **config-time** | Từ SAMSARA_MATRIX.json |
| `DNA_VOID_SIZE` | `16 - N` | **ĐỘNG** (tính) | Co/giãn theo N |
| Giá trị axes/drawers/void/pillars | runtime | **ĐỘNG** (cá thể) | Bool/Int computed, cấm if(hardcode) |

## 2. Sự Tiến Hóa = Thay Đổi Toàn Bộ Mạn Phải

```
TRƯỚC (N=4):
  bytes 0-9:   [axes ×10]          ← CỐ ĐỊNH vị trí, TIẾN HÓA giá trị (dormancy)
  bytes 10-21: [void ×12]          ← CO LẠI
  bytes 22-27: [drawers ×6]        ← CỐ ĐỊNH vị trí
  bytes 28-31: [pillars ×4]        ← MỞ RỘNG

SAU (N=8):
  bytes 0-9:   [axes ×10]          ← CỐ ĐỊNH
  bytes 10-17: [void ×8]           ← CO LẠI 4 bytes  
  bytes 18-23: [drawers ×6]        ← DỊCH CHUYỂN VỊ TRÍ!
  bytes 24-31: [pillars ×8]        ← MỞ RỘNG 4 bytes
```

Mạn Trái (bytes 0-9): **Carbon** — khung xương bất biến, phần cứng cố định, phần mềm dormancy thức dần theo quần thể (INV-CORE-059).

Mạn Phải (bytes 22-31): **Protein** — biến đổi, thay hình đổi dạng, quyết định sinh vật nối với ai.

## 3. Tóm Tắt

```
            32 Bytes Cố Định
┌────────────────────────────────────────────┐
│  ┌──────────┐  ┌───────────┐  ┌─────────┐ │
│  │  10 AXES  │  │  16-N VOID │  │ 6 DRAW  │ │
│  │  (TRÁI)  │  │  (VÁCH)   │  │ + N PILL │ │
│  │  signed  │  │  unsigned │  │ (PHẢI)  │ │
│  │ HW cố    │  │  CO/GIÃN  │  │TIẾN HÓA │ │
│  │ SW động  │  │  MÀNG BƠM │  │LUÔN ĐỘNG│ │
│  └────┬─────┘  └───────────┘  └────┬─────┘ │
│       └──── axes[LAST]=Ś ═══ drawers[5]=M ─┘│
│                   VAN NỐI DUY NHẤT          │
└─────────────────────────────────────────────┘

Tiến hóa = N tăng → Phải phình → Void co (màng nén)
         → Axes thức dần (woken = f(active_pillars))
         → Tim đập → Apoptosis → Tái sinh
```

---
