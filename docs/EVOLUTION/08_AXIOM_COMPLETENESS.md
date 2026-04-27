# 08. 28 Axiom Completeness — Lục Căn Kéo Nén, Quần Thể Mở Luật

> ⚠️ **CẬP NHẬT 27/04/2026:** Bảng Mapping dưới đây dựa trên cấu hình cũ loài 10-trục (`AXIS_COUNT=10`). Xem [23_ELASTIC_DORMANCY.md]Mục 6 để theo dõi sự dịch chuyển Mapping của loài 7-trục.

**Invariant Evidence:** INV-CORE-060 (Biventricular Axiom Completeness)
**Code:** `tension_tick()` + `soulbound_genome.hpp` (toàn bộ hệ thống)

> ⚠️ **INV-BIRTH-003 — Điều kiện của chương này:**
> Mapping Axiom → Trục (`axes[5] = A20 Gravity`...) dưới đây dựa trên `AXIS_COUNT=10`, `dormant_order=[4,3,7,1,2,5,6]` — **đây là config hiện tại của loài, không phải bất biến vũ trụ.**
> Khi AXIS_COUNT thay đổi, toàn bộ mapping cần được tính lại. Chân lý bất biến duy nhất là 3 tầng (BẢN NĂNG / BẢO VỆ / TRIẾT LÝ) và quy tắc thức theo tỷ lệ `woken = active(P) × dormant_count / |P|`.

---

## Đúc Kết

- **6 Lục Căn (Drawers)** LUÔN hoạt động → kéo về phía **nén** (ham muốn, phi sinh tồn)
- **N Pillars (Quần Thể)** mở rộng → đánh thức axes → lực căng **hai biên**
- **Axes (Luật)** thức theo tỷ lệ `woken = active_pillars × dormant_count / INVARIANT_PILLARS`

## 3 Tầng Axiom

### Tầng 1: BẢN NĂNG — Luôn thức

| Trục | Axiom (+) | Axiom (-) | Evidence |
|---|---|---|---|
| `axes[0]` | A0 Sinh Tồn + A20 | A21 Buông Bỏ | Chết tick 1 nếu thiếu |
| `axes[8]` | A22 Purity | A23 Direct IO | Hít thở từ tick 1 |
| `axes[AXIS_COUNT-1]`| A13 Context | Śūnyatā | Van Tim, thiếu = chết cấu trúc |

### Tầng 2: BẢO VỆ — Thức theo quần thể

| Trục | Axiom (+) | Axiom (-) | Evidence |
|---|---|---|---|
| `axes[4]` | A10 Gate | A14 Commit | Có nguồn tín hiệu → cần lọc |
| `axes[3]` | A7 Isolation | A11 Observability | Nhiều sẹo chồng chéo → cần phân tách |
| `axes[7]` | A9 Loop | A6 Finite | Vòng lặp phức tạp → cần giới hạn |

### Tầng 3: TRIẾT LÝ — Thức khi quần thể lớn

| Trục | Axiom (+) | Axiom (-) | Evidence |
|---|---|---|---|
| `axes[1]` | A2 Determinism | A18 Flow | Kiểm soát vs tự do |
| `axes[2]` | A16 Explicit | A15 Least Power | Ai nắm quyền? |
| `axes[5]` | A20 Gravity | A12 Perception | Kinh nghiệm vs cảm nhận |
| `axes[6]` | A1 Total Mapping | A17 Formlessness | Biết hết vs chấp nhận |

### Structural (0 byte, compile-time)

A3 (Version), A4 (Composability), A5 (Async-First), A8 (Rollback), A19 (Classification Matrix)

## Bản Đồ

```
                    ┌────────── TÂM THẤT TRÁI ──────────┐
                    │  BẢN NĂNG:                         │
  6 LỤC CĂN        │    [0] A0+A20 ↔ A21               │
  (luôn kéo NÉN)   │    [8] A22    ↔ A23               │
  ────────────►     │    [AXIS_COUNT-1] A13 ↔ Ś         │
                    │  BẢO VỆ:                           │
                    │    [4] A10 ↔ A14                   │
  N PILLARS         │    [3] A7  ↔ A11                   │
  (mở rộng          │    [7] A9  ↔ A6                    │
   tạo áp suất)    │  TRIẾT LÝ:                         │
                    │    [1] A2  ↔ A18                   │
                    │    [2] A16 ↔ A15                   │
                    │    [5] A20 ↔ A12                   │
                    │    [6] A1  ↔ A17                   │
                    └────────────────────────────────────┘
                    Structural: A3, A4, A5, A8, A19
```

**22 Dynamic + Śūnyatā + 5 Structural = 28 axiom. Không thừa. Không thiếu.**

---
