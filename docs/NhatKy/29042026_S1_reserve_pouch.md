# S1 — RESERVE POUCH (`void[3]` Tích Trữ)
> **Sandbox độc lập — 29/04/2026**
> **Phụ thuộc:** Không. Có thể merge độc lập.

---

## I. VẤN ĐỀ

Hệ thống hiện tại không có cơ chế TÍCH TRỮ năng lượng. Cell nhận ojas → dùng ngay → hết. Không có "dự trữ mùa đông" như kiến thật.

**Evidence:** `shunyata_void[3]` tồn tại (`VOID_OFFSET_EPIGENETIC = 3`) nhưng chỉ bị A28 xóa khi sinh. Không có code đọc/ghi nó trong vòng lặp chính.

### 2 TẦNG DỰ TRỮ

| Tầng | Đơn vị | Slot/Cơ chế | Ví dụ sinh học |
|---|---|---|---|
| **Tầng 1: Đơn bào** | 1 cell | `void[3]` (Reserve Pouch) — 0..255 | Glycogen trong 1 tế bào |
| **Tầng 2: Quần thể** | Cả colony (Rắn) | Σ reserve toàn bộ cells = **Rắn mập / Rắn ốm** | Mỡ cơ thể toàn con rắn |

**Tầng 1 (S1 này):** Mỗi cell tự tích/tiêu reserve riêng. Cell ở vùng sáng → reserve tăng → cell béo. Cell ở vùng tối → reserve giảm → cell gầy → chết.

**Tầng 2 (EMERGENT — không cần code):** Tổng `void[3]` của tất cả cells sống = "mỡ" của con rắn.
- Rắn ở vùng thức ăn dồi dào → nhiều cell béo (reserve cao) → **Rắn mập** → chạy chậm, sinh nhiều.
- Rắn ở vùng khan hiếm → cells gầy (reserve thấp) → **Rắn ốm** → chạy nhanh, ít sinh, ưu tiên sống sót.
- Rắn mập quá → reserve tràn 255 → Fragmentation (S2) → chia đàn.
- Rắn ốm quá → reserve = 0 + ojas < 0 → Starvation Acceleration (S5) → co rút.

**Tầng 2 không cần implement riêng** — nó TRỒI SINH từ tổng hợp Tầng 1 trên density_map.

---

## II. GIẢI PHÁP

### Slot: `shunyata_void[3]`

| Trạng thái | Hành vi |
|---|---|
| ojas > 0 (no) | `void[3] += 1` (tích lũy, clamp 255) |
| ojas < 0 AND void[3] > 0 (đói nhưng có dự trữ) | `void[3] -= 1` (tiêu dùng) |
| ojas < 0 AND void[3] == 0 (đói, hết dự trữ) | Starvation trigger → tension tăng nhanh |

### 3 ngưỡng chuyển pha (từ §5 OQ-2):
```
  0                    63                    255
  |──── ĐÓI ──────────|──── CÂN BẰNG ──────|──── NỔ ────|
  Starvation           Homeostasis           Fragmentation
```

- **0:** Reserve rỗng. NẾU ojas cũng < 0 → STARVATION thật sự.
- **63:** `ZENO_SCAR_FLOOR` — điểm cân bằng.
- **255:** `VOID_FILLED` — quá tải → kích hoạt Fragmentation (§5 OQ-3).

---

## III. AXIOM CHAIN

```
A28 (Tánh Không)   → void[3] = 0 khi sinh (ĐÃ CÓ)
A21 (Bảo toàn)     → Tích lũy = ojas dư thừa, không tạo từ hư vô
A45 (Homeostasis)  → Cân bằng tại 63
A33 (Zero Branch)  → Branchless: dùng citta_select cho clamp
```

---

## IV. CẤM

1. **CẤM dùng `if/else`** cho tích lũy/tiêu dùng. Dùng `citta_select`.
2. **CẤM tích lũy khi cell chết** (DNA = 0 → skip).
3. **CẤM truyền reserve cho con** khi sinh (A28: Tánh Không — con sinh ra reserve = 0).
4. **CẤM reserve ảnh hưởng trực tiếp drawer** — reserve là "túi dự trữ", không phải "giác quan".

---

## V. RAW DIFF

**Vị trí:** `citta/citta_vithi.cpp` — trong vòng lặp metabolism (sau Phase 1 feed_ojas, trước Phase 2 apoptosis).

```cpp
// === S1: RESERVE POUCH ===
// Vị trí: sau khi feed_ojas(0, ojas), trước apoptosis cascade
// Cell i, ojas đã tính từ kaya_cakkhu_read(i)

Byte reserve = mandala_grid[i].shunyata_void[VOID_OFFSET_EPIGENETIC];
int ojas_positive = -(ojas > 0);      // -1 nếu no, 0 nếu đói
int ojas_negative = -(ojas < 0);      // -1 nếu đói, 0 nếu no
int has_reserve = -(reserve > 0);     // -1 nếu còn dự trữ

// Tích lũy khi no (clamp 255)
int can_add = ojas_positive & -(reserve < VOID_FILLED);
int new_reserve_add = reserve + (1 & can_add);

// Tiêu dùng khi đói và còn dự trữ
int can_sub = ojas_negative & has_reserve;
int new_reserve_sub = reserve - (1 & can_sub);

// Chọn: no → tích, đói → tiêu, khác → giữ nguyên
int new_reserve = citta_select(ojas_positive, new_reserve_add,
                   citta_select(ojas_negative, new_reserve_sub, reserve));

// Chỉ cập nhật nếu cell sống (dna_or != 0)
int is_alive = -(dna_or != 0);
new_reserve = citta_select(is_alive, new_reserve, 0);

mandala_grid[i].shunyata_void[VOID_OFFSET_EPIGENETIC] =
    static_cast<Byte>(new_reserve);
```

**Hằng số cần thêm:** KHÔNG CÓ. Dùng `VOID_OFFSET_EPIGENETIC = 3`, `VOID_FILLED = 0xFF`, `ZENO_SCAR_FLOOR = 63` — tất cả ĐÃ TỒN TẠI.

---

## VI. KIỂM CHỨNG

1. Naraka audit: `void[EPIGENETIC]` được ghi bằng phép bit + `citta_select` → không vi phạm A33.
2. Bảo toàn: Reserve tăng/giảm 1/tick. Tổng reserve toàn hệ thống = tổng ojas dư qua thời gian → A21 OK.
3. Tánh Không: Con mới sinh → `birth_zero_init()` → `void[3] = 0` → ĐÃ CÓ.
