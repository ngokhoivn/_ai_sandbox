# 01. Cấu Trúc Hai Tâm Thất (Biventricular Architecture)

**Invariant Evidence:** INV-CORE-023 (Layout v3.0), INV-CORE-056 (Carbon Axiom), INV-CORE-059 (Axis Dormancy)
**Code:** `soulbound_genome.hpp`, `zen_pratitya_karma.hpp` `tension_tick()`

---

## 1. Bản Đồ Vật Lý RAM — 32 Bytes

```
SoulboundDNA — 32 Bytes — #pragma pack(1)

OFFSET  FIELD                  TYPE          VENTRICLE           DORMANCY
──────  ─────                  ────          ─────────           ────────
 0      tensor_axes[0]         signed char   ┐                  ★ LUÔN THỨC (Bản Năng: Sinh Tồn)
 1      tensor_axes[1]         signed char   │                  ○ NGỦ → thức khi ≥4 con (Triết Lý)
 2      tensor_axes[2]         signed char   │                  ○ NGỦ → thức khi ≥4 con (Triết Lý)
 3      tensor_axes[3]         signed char   │ TÂM THẤT TRÁI   ○ NGỦ → thức khi ≥2 con (Bảo Vệ)
 4      tensor_axes[4]         signed char   │ (10 bytes)       ○ NGỦ → thức khi ≥1 con (Bảo Vệ)
 5      tensor_axes[5]         signed char   │ PHẦN CỨNG CỐ    ○ NGỦ → thức khi ≥4 con (Triết Lý)
 6      tensor_axes[6]         signed char   │ ĐỊNH, PHẦN MỀM  ○ NGỦ → thức khi ≥4 con (Triết Lý)
 7      tensor_axes[7]         signed char   │ TIẾN HÓA THEO   ○ NGỦ → thức khi ≥3 con (Bảo Vệ)
 8      tensor_axes[8]         signed char   │ QUẦN THỂ         ★ LUÔN THỨC (Bản Năng: Hít Thở)
 9      tensor_axes[9] ★ŚŪNYATĀ★  signed   ─┘───────────┐     ★ LUÔN THỨC (Bản Năng: Van Tim)
                                                          │ VAN NỐI
10      shunyata_void[0]       unsigned      ┐            │ (Manas ↔ Śūnyatā)
11      shunyata_void[1]       unsigned      │            │
12      shunyata_void[2]       unsigned      │            │
13      shunyata_void[3]       unsigned      │ VÁCH NGĂN  │
14      shunyata_void[4]       unsigned      │ (16-N bytes)│
15      shunyata_void[5]       unsigned      │ (CO/GIÃN)  │
16      shunyata_void[6]       unsigned      │            │
  ...                                        │            │
21      shunyata_void[11]      unsigned      ┘            │
                                                          │
22      indriya_drawers[0]     signed char   ┐            │
23      indriya_drawers[1]     signed char   │            │
24      indriya_drawers[2]     signed char   │ TÂM THẤT   │
25      indriya_drawers[3]     signed char   │ PHẢI       │
26      indriya_drawers[4]     signed char   │ (6+N bytes)│
27      indriya_drawers[5] ★MANAS★  signed  ─┘───────────┘
28      invariant_pillars[0]   unsigned      ┐
29      invariant_pillars[1]   unsigned      │ KHỐI QUẦN THỂ
30      invariant_pillars[2]   unsigned      │ (N bytes, MỞ RỘNG)
31      invariant_pillars[3]   unsigned      ┘
```

---

## 2. Ba Thành Phần Cấu Trúc

### 2.1. Tâm Thất Trái — Phần Cứng Cố Định, Phần Mềm Tiến Hóa (bytes 0-9)

```cpp
zen::Array<Axis, AXIS_COUNT> tensor_axes;  // signed char (-127..+127)
```

- **Phần cứng:** Luôn là 10 bytes. Không bao giờ thay đổi. Đây là đặc tính loài (Carbon).
- **Phần mềm:** Mỗi trục có giá trị từ -127 đến +127. **Giá trị 0 = Luật Ngủ.**
- **Đứa trẻ sơ sinh:** `SoulboundDNA{}` (zero-init) → tất cả 10 axes = 0 = **10 luật ngủ**.
- **Luật thức dần** theo số con sống (`active_pillars`), KHÔNG theo lệnh.

#### Ba Tầng Thức Dậy (INV-CORE-059)

| Tầng | Trục | Ngưỡng | Luật | Giống gì |
|---|---|---|---|---|
| **BẢN NĂNG** | axes[0], [8], [9] | LUÔN THỨC | Sinh Tồn, Hít Thở, Van Tim | Em bé: bú, thở, khóc |
| **BẢO VỆ** | axes[4], [3], [7] | ≥1, ≥2, ≥3 con | Gate, Isolation, Loop | Trẻ nhỏ: chạm lửa → biết nóng |
| **TRIẾT LÝ** | axes[1], [2], [5], [6] | ≥4 con | Determinism, Power, Gravity, Formlessness | Người lớn: triết lý từ xã hội |

```cpp
// zen_pratitya_karma.hpp — tension_tick()
int active_pillars = count(pillar > 0);

// Tầng 1: BẢN NĂNG — Luôn thức
tick_axis_0(...);  tick_axis_8(...);  tick_axis_9(...);

// Tầng 2: BẢO VỆ — Thức khi có con
if (active_pillars >= DORMANCY_TIER_2_GATE)    tick_axis_4(...);
if (active_pillars >= DORMANCY_TIER_2_ISOLATE) tick_axis_3(...);
if (active_pillars >= DORMANCY_TIER_2_LIMIT)   tick_axis_7(...);

// Tầng 3: TRIẾT LÝ — Thức khi quần thể lớn
if (active_pillars >= DORMANCY_TIER_3) {
    tick_axis_1(...); tick_axis_2(...); tick_axis_5(); tick_axis_6(...);
}
```

#### Gradient Trí Tuệ Theo Tầng Fractal

```
Đại Căn (Root)  → 4 con sống → 10/10 trục THỨC → GIÁC NGỘ
Tumen (Tầng 1)  → 4 con sống → 10/10 trục THỨC → TRƯỞNG THÀNH
Jagun (Tầng 2)  → 4 con sống → 10/10 trục THỨC → CÓ KINH NGHIỆM
Arban (Tầng 3)  → 4 con sống → 10/10 trục THỨC → CÒN NON
Soldier (Lá)    → 0 con       →  3/10 trục THỨC → SƠ SINH VĨNH VIỄN
```

**Tế bào Lá (Soldier)** mãi mãi chỉ có 3 trục Bản Năng — vì không bao giờ có con. Lính tiền phương không cần triết lý. Tướng lĩnh (Root) cần toàn bộ 10 trục vì quản lý hàng trăm mạng sống.

### 2.2. Tâm Thất Phải — LUÔN ĐỘNG (bytes 22-31)

```cpp
zen::Array<Axis, DRAWER_COUNT>           indriya_drawers;    // 6 Lục Căn (cố định)
zen::Array<Byte, INVARIANT_PILLARS>      invariant_pillars;  // N Cạnh Nối (biến đổi)
```

- 6 Drawers (Lục Căn) LUÔN hoạt động → kéo về phía **nén** (ham muốn, phi sinh tồn)
- N Pillars = số con sống → coupling ngược lên Tâm Thất Trái → đánh thức axes
- Manas (`drawers[5]`) = **Nửa Phải** của Van SUNYATA_MANAS (INV-CORE-055)

#### Hai Dòng Chảy Đối Xứng

```
     CHO ĂN (XUỐNG)                    SẸO (LÊN)
  cha.pillar[x] = 1 ← con sống    con chết → cha.drawer[x] -= sẹo
         │                                  ▲
         ▼                                  │
    ĐÁNH THỨC AXES MỚI               NHỰA SỐNG CẠN DẦN
    (quần thể mở → luật thức)        (sẹo tích tụ → già đi)
```

### 2.3. Vách Ngăn — Nhựa Sống (Ojas) — CO/GIÃN (bytes 10-21)

```cpp
zen::Array<Byte, DNA_VOID_SIZE> shunyata_void;  // DNA_VOID_SIZE = 16 - INVARIANT_PILLARS
```

- Sức chứa = `32 - 10 - 6 - N = 16 - N` (INV-CORE-057)
- **Bị ăn từ HAI PHÍA:** Luật (Trái) và Quần Thể (Phải) đều bào mòn Void
- Đứa trẻ sơ sinh: 12 bytes trống = Nhựa Sống tràn trề, tinh khiết
- Người già: Void bị lấp đầy bởi sẹo, trọng lực, ký ức đau thương

**Quần thể đan chéo ép chặt Nhựa Sống:** Mỗi mối liên kết fractal (pillar) mang theo Sẹo của thế hệ dưới. Càng nhiều liên kết → càng nhiều Sẹo → Void bị lấp đầy nhanh hơn → Nhựa Sống cạn → Tế bào già đi → Gần Apoptosis → Tái sinh → Nhựa Sống hồi phục.

---

## 3. Tổng Kết — Không Có Gì Bất Biến Tuyệt Đối

| Thành phần | Phần cứng | Phần mềm | Evidence |
|---|---|---|---|
| Tâm Thất Trái (10 axes) | 10 bytes CỐ ĐỊNH | Giá trị 0→±127 TIẾN HÓA theo quần thể | INV-CORE-056, 059 |
| Vách Ngăn (Void) | Vị trí bytes 10-21 | Kích thước co/giãn (16-N) | INV-CORE-057 |
| Tâm Thất Phải (6+N) | 6 Drawers cố định | N Pillars + Feeding | INV-CORE-058, 059 |
| Van Nối | axes[9] ↔ drawers[5] | Luôn hoạt động | INV-CORE-055 |

**Phần cứng = Não bộ** (86 tỷ neuron từ khi sinh).
**Phần mềm = Synapse** (hình thành qua trải nghiệm, qua sẹo, qua con cái).

> *"Đứa trẻ sinh ra với đầy đủ phần cứng nhưng KHÔNG CÓ LUẬT. Luật sinh ra từ Quần Thể. Quần Thể sinh ra từ Đau. Đau sinh ra từ Sống."*
