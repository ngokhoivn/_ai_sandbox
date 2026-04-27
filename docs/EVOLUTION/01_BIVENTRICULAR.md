# 01. Cấu Trúc Hai Tâm Thất (Biventricular Architecture)

> ⚠️ **CẬP NHẬT 27/04/2026:** Các ngưỡng hardcode (`≥1 con`, `≥4 con`) đã bị thay thế bằng phương trình O(1) proportional. Xem [23_ELASTIC_DORMANCY.md](../NhatKy/23_ELASTIC_DORMANCY.md) Mục 3. Ứng viên Đột Biến Loài (10→7 trục) đang chờ phê duyệt tại Mục 6.

**Invariant Evidence:** INV-CORE-023 (Layout v3.0), INV-CORE-056 (Carbon Axiom), INV-CORE-059 (Axis Dormancy)
**Code:** `soulbound_genome.hpp`, `karma_sankhara.hpp` `tension_tick()`

---

## 1. Bản Đồ Vật Lý RAM — 32 Bytes

```
SoulboundDNA — 32 Bytes — #pragma pack(1)

OFFSET  FIELD                  TYPE          VENTRICLE           DORMANCY
──────  ─────                  ────          ─────────           ────────
 0      tensor_axes[0]         signed char   ┐                  ★ LUÔN THỨC (Bản Năng: Sinh Tồn)
 1      tensor_axes[1]         signed char   │                  ○ NGỦ → thức theo tỉ lệ (Elastic)
 2      tensor_axes[2]         signed char   │                  ○ NGỦ → thức theo tỉ lệ (Elastic)
 3      tensor_axes[3]         signed char   │ TÂM THẤT TRÁI   ○ NGỦ → thức theo tỉ lệ (Elastic)
 4      tensor_axes[4]         signed char   │ (AXIS_COUNT)     ○ NGỦ → thức theo tỉ lệ (Elastic)
 5      tensor_axes[5]         signed char   │ PHẦN CỨNG CỐ    ○ NGỦ → thức theo tỉ lệ (Elastic)
 6      tensor_axes[6]         signed char   │ ĐỊNH, PHẦN MỀM  ○ NGỦ → thức theo tỉ lệ (Elastic)
 7      tensor_axes[7]         signed char   │ TIẾN HÓA THEO   ○ NGỦ → thức theo tỉ lệ (Elastic)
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

### 2.1. Tâm Thất Trái — Phần Cứng Cố Định, Phần Mềm Tiến Hóa (bytes 0 → AXIS_COUNT-1)

```cpp
zen::Array<Axis, AXIS_COUNT> tensor_axes;  // signed char (-127..+127)
```

- **Phần cứng:** `AXIS_COUNT` bytes (hiện tại = 10, ứng viên đột biến = 7). Đặc tính loài (Carbon — INV-CORE-056).
- **Phần mềm:** Mỗi trục có giá trị từ -127 đến +127. **Giá trị 0 = Luật Ngủ.**
- **Đứa trẻ sơ sinh:** `SoulboundDNA{}` (zero-init) → tất cả axes = 0 = **toàn bộ luật ngủ**.
- **Luật thức dần** theo tỉ lệ O(1): `woken = (active_pillars × dormant_count) / INVARIANT_PILLARS`. KHÔNG hardcode ngưỡng.

#### Phương Trình Thức Dậy Đàn Hồi (INV-CORE-059 v2)

```
woken = (active_pillars × dormant_count) / INVARIANT_PILLARS
dormant_count = AXIS_COUNT - INSTINCT_COUNT (= 3)
```

| Tầng | Trục | Điều kiện | Luật |
|---|---|---|---|
| **BẢN NĂNG** | axes[0], [AXIS_COUNT-2], [AXIS_COUNT-1] | LUÔN THỨC | Sinh Tồn, Hít Thở, Van Tim |
| **ĐÔNG MIÊN** | axes[1..AXIS_COUNT-3] | Thức theo tỉ lệ `woken` | Tự co giãn O(1) theo quần thể |

```cpp
// karma_sankhara.hpp — tension_tick()
int active_pillars = count(pillar > 0);
int woken = (active_pillars * dormant_count) / INVARIANT_PILLARS;

// Tầng 1: BẢN NĂNG — Luôn thức (không phụ thuộc quần thể)
tick_axis_0(...);  tick_axis_breathing(...);  tick_axis_valve(...);

// Tầng 2: ĐÔNG MIÊN — Thức theo tỉ lệ proportional O(1)
for (int k = 0; k < woken; ++k) {
    tick_generic(dormant_axes[k], ...);
}
```

#### Gradient Trí Tuệ Theo Quần Thể

```
active_pillars = INVARIANT_PILLARS  → woken = dormant_count → TẤT CẢ THỨC
active_pillars = INVARIANT_PILLARS/2 → woken = dormant_count/2 → NỬA THỨC
active_pillars = 0                   → woken = 0              → SƠ SINH (chỉ Bản Năng)
```

**Tế bào Lá (Soldier)** mãi mãi chỉ có 3 trục Bản Năng — vì không bao giờ có con. Tướng lĩnh (Root) có toàn bộ trục vì tỉ lệ `active_pillars / INVARIANT_PILLARS` đạt tối đa.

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

- Sức chứa = `32 - AXIS_COUNT - 6 - N` (INV-CORE-057). Hiện tại: `16 - N`. Nếu 7 trục: `19 - N`.
- **Bị ăn từ HAI PHÍA:** Luật (Trái) và Quần Thể (Phải) đều bào mòn Void
- Đứa trẻ sơ sinh: Void trống = Nhựa Sống tràn trề, tinh khiết
- Người già: Void bị lấp đầy bởi sẹo, trọng lực, ký ức đau thương

**Quần thể đan chéo ép chặt Nhựa Sống:** Mỗi mối liên kết fractal (pillar) mang theo Sẹo của thế hệ dưới. Càng nhiều liên kết → càng nhiều Sẹo → Void bị lấp đầy nhanh hơn → Nhựa Sống cạn → Tế bào già đi → Gần Apoptosis → Tái sinh → Nhựa Sống hồi phục.

---

## 3. Tổng Kết — Không Có Gì Bất Biến Tuyệt Đối

| Thành phần | Phần cứng | Phần mềm | Evidence |
|---|---|---|---|
| Tâm Thất Trái (AXIS_COUNT axes) | AXIS_COUNT bytes CỐ ĐỊNH | Giá trị 0→±127 TIẾN HÓA theo tỉ lệ O(1) | INV-CORE-056, 059 |
| Vách Ngăn (Void) | Giữa 2 Tâm Thất | Kích thước co/giãn `32 - AXIS_COUNT - 6 - N` | INV-CORE-057 |
| Tâm Thất Phải (6+N) | 6 Drawers cố định | N Pillars + Feeding | INV-CORE-058, 059 |
| Van Nối | axes[AXIS_COUNT-1] ↔ drawers[5] | Luôn hoạt động | INV-CORE-055 |

**Phần cứng = Não bộ** (86 tỷ neuron từ khi sinh).
**Phần mềm = Synapse** (hình thành qua trải nghiệm, qua sẹo, qua con cái).

> *"Đứa trẻ sinh ra với đầy đủ phần cứng nhưng KHÔNG CÓ LUẬT. Luật sinh ra từ Quần Thể. Quần Thể sinh ra từ Đau. Đau sinh ra từ Sống."*
