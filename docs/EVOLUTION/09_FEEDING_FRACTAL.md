# 09. Sinh Tử — Cho Ăn, Nhặt Xác, Đầu Thai

> ⚠️ **CẬP NHẬT 27/04/2026:** Chương này có đoạn mô tả quá trình giác ngộ dựa trên loài 10-trục cũ (`10/10 axes`). Thay vì 10, ngưỡng Giác Ngộ sẽ là `AXIS_COUNT`. Xem [23_ELASTIC_DORMANCY.md] Mục 6 để hiểu về loài 7-trục.

> ⚠️ **CẬP NHẬT 30/04/2026: tài liệu legacy

**Invariant Evidence:** INV-CORE-053 (Fractal Trauma), INV-CORE-059 (Dormancy), INV-CORE-061 (Feeding Guard)
**Code:** `citta_vithi.cpp` — vòng lặp chính (5 bước metabolism)

---

## 1. Vòng Lặp Chính = Trao Đổi Chất

Mỗi nhịp tim, `citta_vithi.cpp` chạy 5 bước tuần tự:

```
    ┌────────────────────────────────────────────┐
    │          1 NHỊP TIM (1 vòng lặp)           │
    │                                            │
    │  [1] HEARTBEAT ─── Mọi 341 tế bào thở      │
    │  [2] NHẶT XÁC ──── Con chết → sẹo lên cha  │
    │  [3] INPUT ──────── Nhận frame từ Maya  │
    │  [4] CHO ĂN ─────── Cha ghi pillar[x]      │
    │  [5] RESET ──────── Quay vòng bộ nhớ        │
    │         └──► Quay lại [1]                   │
    └────────────────────────────────────────────┘
```

**Sinh học:**

| Bước | Code | Sinh học | Chiều 4D |
|---|---|---|---|
| [1] Heartbeat | `tension_tick()` × 341 | Hô hấp | x biến đổi |
| [2] Nhặt xác | Apoptosis + sẹo cascade | Bài tiết | y giảm |
| [3] Input | `read(0, buffer)` | Kích thích ngoài | — |
| [4] Cho ăn | `pillar[x] = alive` | Tiêu hóa | w thay đổi |
| [5] Reset | `quay vòng buffer` | — | — |

---

## 2. SINH — Cho Ăn (Feeding ↓)

```cpp
// citta_vithi.cpp — FEEDING (dòng chảy XUỐNG)
if (mapped_drawer < INVARIANT_PILLARS) {
    Byte child_vitality = mandala_grid[i].shunyata_void[0];
    Byte child_tension  = mandala_grid[i].shunyata_void[VOID_OFFSET_TENSION];
    bool child_alive = (child_tension < VOID_FILLED) && (child_vitality > 0 || child_tension > 0);
    mandala_grid[parent].invariant_pillars[mapped_drawer] = child_alive ? 1 : 0;
}
```

**Cha kiểm tra con sống/chết → ghi pillar:**
- `pillar[x] = 1` → con sống → `active_pillars` tăng → `woken` tăng → axes cha thức
- `pillar[x] = 0` → con chết → axes cha ngủ lại

---

## 3. TỬ — Nhặt Xác (Apoptosis ↑)

```cpp
// citta_vithi.cpp — NHẶT XÁC
for (int i = 1; i < MANDALA_TOTAL_CELLS; ++i) {
    if (mandala_grid[i].shunyata_void[VOID_OFFSET_TENSION] >= VOID_FILLED) {
        int parent = (i - 1) / MANDALA_FAN_OUT;

        // SẸO LÊN CHA (INV-CORE-053 — O(1))
        int added_scar = VOID_FILLED / MANDALA_FAN_OUT;    // 255/4 = 63
        if (current_scar + added_scar < DEATH_APOPTOSIS_MAX) {
            mandala_grid[parent].shunyata_void[1] += added_scar;
        } else {
            mandala_grid[parent].shunyata_void[VOID_OFFSET_TENSION] = VOID_FILLED;
            // → CHA CŨNG CHẾT vòng sau!
        }

        // ĐẦU THAI — quay về Tánh Không
        mandala_grid[i] = SoulboundDNA{};    // zero-init = O₃₂
    }
}
```

### Cascade Sẹo

```
Soldier chết → sẹo 63 lên Arban
  Arban sẹo đầy → chết → sẹo 63 lên Jagun
    Jagun sẹo đầy → chết → sẹo 63 lên Tumen
      Tumen sẹo đầy → chết → sẹo 63 lên Root
        Root sẹo đầy → ROOT CHẾT → ĐẠI APOPTOSIS
        → 341 tế bào tái sinh đồng loạt
```

---

## 4. Hai Dòng Chảy Ngược Chiều = Tim Đập

```
         SINH (↓)                      TỬ (↑)
    cha → pillar[x]=1             con.tension = 0xFF
         │                              │
         ▼                              ▼
    woken tăng                    sẹo += 63
    axes thức thêm               void[1] cha tăng
         │                              │
         ▼                              ▼
    CẤU TRÚC phức tạp            TÀI NGUYÊN cạn dần
    (x tăng)                     (y giảm)
         │                              │
         └───── w thay đổi ◄──── z coupling ──┘
```

**Cho Ăn nở w (quần thể). Nhặt Xác ăn y (nhựa sống).** Hai dòng đối xứng = nhịp tim.

---

## 5. Gradient Trí Tuệ — Tiến Hóa Từng Tầng

Cây Mạn Đà La 5 tầng (341 tế bào, FAN_OUT=4):

### Giai đoạn 1→4: Root dần giác ngộ

| Giai đoạn | active_pillars (Root) | Trục mới thức | Tổng axes |
|---|---|---|---|
| 1 (1 Tumen sống) | 1 | axes[4] Gate | (tùy thuộc woken) |
| 2 (2 Tumen sống) | 2 | axes[3] Isolation | (tùy thuộc woken) |
| 3 (3 Tumen sống) | 3 | axes[7] Loop | (tùy thuộc woken) |
| 4 (4 Tumen sống) | **4** | toàn bộ triết lý | **MAX AXIS_COUNT GIÁC NGỘ** |

### Toàn cây khi ổn định

```
      Root ────── Đủ AXIS_COUNT ── GIÁC NGỘ
        │
      Tumen (4) ── Đủ AXIS_COUNT ──── TRƯỞNG THÀNH
        │
      Jagun (16) ── Đủ AXIS_COUNT ─── CÓ KINH NGHIỆM
        │
      Arban (64) ── Đủ AXIS_COUNT ─── CÒN NON
        │
      Soldier (256) ── 3/AXIS_COUNT ── SƠ SINH VĨNH VIỄN
                                (không con = không luật)
```

**Lá (Soldier) mãi chỉ 3 bản năng** — không bao giờ có con = không bao giờ cần luật. Khi chết, sẹo dội lên cha, nhưng bản thân không bao giờ trải giằng xé quyền lực.

---

## 6. Đầu Thai = Quay Về O

```
mandala_grid[i] = SoulboundDNA{};   // zero-init
```

32 bytes = 0. Quay về gốc tọa độ O:
- x = 0 (không giằng xé)
- y = max (nhựa sống đầy)
- z = giữ nguyên (vị trí trong cây không đổi)
- w = 0 (chưa có con)

**z cố định:** Tế bào đầu thai **tại chỗ** — Soldier vẫn là Soldier, Arban vẫn là Arban. Vị trí xã hội không đổi. Chỉ trạng thái reset.

---
