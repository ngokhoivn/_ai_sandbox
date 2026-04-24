# 07. Luật Ẩn — Axis Dormancy v2

**Invariant Evidence:** INV-CORE-059 (Dormancy v2), INV-CORE-062 (Bool/Int Gate)
**Code:** `zen_pratitya_karma.hpp` `tension_tick()`, `zen_dharma.hpp` `INSTINCT_COUNT`, `DORMANT_SLOT_*`

---

## Nguyên Lý: Axis = 0 = Luật Ngủ

Khi `SoulboundDNA{}` (zero-init):
- Tất cả 10 axes = 0 → **10 luật ngủ**
- Giá trị 0 trên trục (-127..+127) = luật **không kéo về bên nào** = ẩn
- Phần cứng (10 bytes) luôn ở đó. Phần mềm (giá trị) = dormant

## Ba Tầng

| Tầng | Trục | Luật | Thức khi |
|---|---|---|---|
| **BẢN NĂNG** | axes[0], [8], [9] | Sinh Tồn, Hít Thở, Van Tim | LUÔN THỨC |
| **BẢO VỆ** | axes[4], [3], [7] | Gate, Isolation, Loop | Quần thể bắt đầu |
| **TRIẾT LÝ** | axes[1], [2], [5], [6] | Determinism, Explicit, Gravity, Mapping | Quần thể lớn |

## Công Thức v2 — Không Hardcode (INV-CORE-059)

```cpp
// zen_dharma.hpp
inline constexpr int INSTINCT_COUNT = 3;

// zen_pratitya_karma.hpp — tension_tick()
constexpr int dormant_count = AXIS_COUNT - INSTINCT_COUNT;        // 7
const int woken = active_pillars * dormant_count / INVARIANT_PILLARS;  // tỷ lệ

// INV-CORE-062: Tính bool một lần, dùng trực tiếp
const bool gate_awake     = (woken >= DORMANT_SLOT_GATE);     // 1
const bool isolate_awake  = (woken >= DORMANT_SLOT_ISOLATE);  // 2
const bool loop_awake     = (woken >= DORMANT_SLOT_LOOP);     // 3
const bool determ_awake   = (woken >= DORMANT_SLOT_DETERM);   // 4
const bool explicit_awake = (woken >= DORMANT_SLOT_EXPLICIT); // 5
const bool gravity_awake  = (woken >= DORMANT_SLOT_GRAVITY);  // 6
const bool mapping_awake  = (woken >= DORMANT_SLOT_MAPPING);  // 7

// Bool-gated, không if-chain
if (gate_awake)     tick_axis_4(...);
if (isolate_awake)  tick_axis_3(...);
// ...
```

## Tự Scale

| Thay đổi | Công thức tự điều chỉnh |
|---|---|
| `AXIS_COUNT` 10 → 16 | `dormant_count` = 13, woken tự chia đều |
| `INVARIANT_PILLARS` 4 → 6 | woken = pillars × 7/6, tự cân |
| Van `axes[AXIS_COUNT-1]` | Luôn ở cuối → luôn nối → luôn thức |

## Vòng Đời

```
SƠ SINH (0 con, zero-init):
  [±1][0][0][0][0][0][0][0][±1][±1]   3 trục THỨC, 7 ngủ

CÓ CON (2 pillars active, woken=3):
  [±30][0][0][±5][±8][0][0][±3][±15][±10]   6 thức, 4 ngủ

GIÁC NGỘ (4 pillars, woken=7):
  [±80][±20][±15][±40][±60][±30][±25][±45][±70][±50]   10/10 thức
```

---
