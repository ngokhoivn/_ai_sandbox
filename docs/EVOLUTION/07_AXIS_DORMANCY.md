# 07. Luật Ẩn — Axis Dormancy v2

> ⚠️ **CẬP NHẬT 27/04/2026:** Chương này đã được thay thế hoàn toàn bởi **Elastic Dormancy (v3)** tại [23_ELASTIC_DORMANCY.md]. Các mốc tĩnh (DORMANT_SLOT_*) và lệnh `if(gate_awake)` đã bị gỡ bỏ, thay bằng hàm chia tỉ lệ động `tick_generic()`.

**Invariant Evidence:** INV-CORE-059 (Dormancy v2), INV-CORE-062 (Bool/Int Gate)
**Code:** `karma_sankhara.hpp` `tension_tick()`, `zen_dharma.hpp` `INSTINCT_COUNT`

---

## Nguyên Lý: Axis = 0 = Luật Ngủ

Khi `SoulboundDNA{}` (zero-init):
- Tất cả `AXIS_COUNT` axes = 0 → **`AXIS_COUNT` luật ngủ**
- Giá trị 0 trên trục (-127..+127) = luật **không kéo về bên nào** = ẩn
- Phần cứng (`AXIS_COUNT` bytes) luôn ở đó. Phần mềm (giá trị) = dormant

## Ba Tầng

| Tầng | Trục | Luật | Thức khi |
|---|---|---|---|
| **BẢN NĂNG** | axes[0], [8], [9] | Sinh Tồn, Hít Thở, Van Tim | LUÔN THỨC |
| **BẢO VỆ** | axes[4], [3], [7] | Gate, Isolation, Loop | Quần thể bắt đầu |
| **TRIẾT LÝ** | axes[1], [2], [5], [6] | Determinism, Explicit, Gravity, Mapping | Quần thể lớn |

## Công Thức v3 — Tỉ lệ thuận Elastic (INV-CORE-059)

```cpp
// zen_dharma.hpp
inline constexpr int INSTINCT_COUNT = 3;

// karma_sankhara.hpp — tension_tick()
constexpr int dormant_count = AXIS_COUNT - INSTINCT_COUNT;
const int woken = active_pillars * dormant_count / INVARIANT_PILLARS;  // O(1) proportional

// Không còn if-chain. Quét generic qua danh sách thức:
const int total_awake = INSTINCT_COUNT + woken;
for (int i = 0; i < total_awake; ++i) {
    tick_generic_axis(i, ...); // Trục nào thức mới được tick
}
```

## Tự Scale

| Thay đổi | Công thức tự điều chỉnh |
|---|---|
| `AXIS_COUNT` 10 → 7 | `dormant_count` tự nội suy, tỉ lệ `woken` tự co lại |
| `INVARIANT_PILLARS` 4 → 6 | `woken` = pillars × dormant_count / 6, tự cân bằng |
| Van `axes[AXIS_COUNT-1]` | Luôn ở cuối → luôn nối → luôn thuộc INSTINCT_COUNT |

## Vòng Đời

```
SƠ SINH (0 con, zero-init):
  [±1][0][0]...[±1][±1]   3 trục THỨC (Bản Năng), phần còn lại ngủ

CÓ CON (woken tăng dần theo tỉ lệ):
  [±30][±5][0][0]...[±15]  Trục thức dần từ trái sang phải.

GIÁC NGỘ (đạt INVARIANT_PILLARS, max woken):
  [±80][±20][±15]...[±50]  Tất cả AXIS_COUNT trục đều thức.
```

---
