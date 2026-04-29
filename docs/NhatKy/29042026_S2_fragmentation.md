# S2 — FRAGMENTATION (Queen Phân Mảnh khi Reserve = 255)
> **Sandbox độc lập — 29/04/2026**
> **Phụ thuộc:** S1 (Reserve Pouch). KHÔNG merge trước S1.

---

## I. VẤN ĐỀ

Queen hiện tại chỉ sinh 1 con/tick qua Birth Gate (AIP₅ S1). Khi reserve tràn (255) → không có cơ chế giải phóng. Cần: Queen phân mảnh thành N colony mới khi dự trữ đạt ngưỡng tối đa.

**Sinh học:** Physarum polycephalum — nấm nhầy phân mảnh khi thể tích quá lớn.

---

## II. GIẢI PHÁP

### Trigger
```
q_can_fragment = (void[EPIGENETIC] >= VOID_FILLED)   // reserve = 255
               & (is_queen)                           // chỉ Queen phân mảnh
               & (active_cell_count > ZENO_SCAR_FLOOR) // đủ đông (>63)
```

### Số mảnh (từ §5 OQ-3)
```
N = floor(VOID_FILLED / ZENO_SCAR_FLOOR) = floor(255/63) = 4
Dư = 255 mod 63 = 3 → cho mảnh đầu (parent direction)
```

### Cơ chế
```
Khi q_can_fragment = true:
  1. Queen.void[EPIGENETIC] = 0   (xả toàn bộ reserve)
  2. Queen.void[TENSION] = VOID_FILLED  (kích nổ Queen)
  3. Death cascade bình thường lan 4 hướng:
     parent:   nhận 63+3 = 66 energy (scar)
     left:     nhận 63 energy
     right:    nhận 63 energy
     affinity: nhận 63 energy
  4. Tổng = 66+63+63+63 = 255 ✓ (A21 Bảo toàn)
  5. Mỗi hướng nhận đủ scar (>63) → kích hoạt Birth gate:
     → AIP₅ S1 tại mỗi cell nhận sẹo → sinh con mới
     → Mỗi con mới = Queen tiềm năng (AIP₆ Election)
```

### Tại sao KHÔNG cần code fragmentation mới?

**Fragmentation = Death cascade + Birth gate ĐÃ CÓ:**
- Queen nổ → 4 hàng xóm nhận sẹo → sẹo > 63 → kích Birth gate tại mỗi hàng xóm → 4 colony mới.
- Code chỉ cần **ĐẶT tension = VOID_FILLED** khi reserve = 255. Phần còn lại tự chạy.

---

## III. AXIOM CHAIN

```
A21 (Bảo toàn)     → 255 = 4×63 + 3. Tổng bảo toàn.
A44 (DRAWER_COUNT)  → 63 = (1<<6)-1. Ngưỡng tối thiểu sinh tồn.
A34 (Locality)      → 4 hướng = parent, left, right, affinity.
A28 (Tánh Không)    → Mỗi con mới sinh reserve = 0.
A45 (Homeostasis)   → Fragmentation = giải phóng áp suất → trở về 63.
```

---

## IV. CẤM

1. **CẤM hardcode số mảnh = 4.** Dùng `VOID_FILLED / ZENO_SCAR_FLOOR` (derived).
2. **CẤM tạo colony_id.** Colony là emergent (§6.3 — A28, A∞).
3. **CẤM Worker phân mảnh.** Chỉ Queen (hoặc Queen chain cell) được phân mảnh.
4. **CẤM phân mảnh khi quần thể < 63.** Tránh phân mảnh khi đã tuyệt chủng.

---

## V. RAW DIFF

**Vị trí:** `citta/citta_vithi.cpp` — trong vòng lặp AIP₆ (sau S5 Election, trước S1 Birth).

```cpp
// === S2: FRAGMENTATION ===
// Trigger: Queen reserve = VOID_FILLED → tự nổ → death cascade phân phối năng lượng

Byte queen_reserve = mandala_grid[queen_idx].shunyata_void[VOID_OFFSET_EPIGENETIC];
int frag_trigger = -(queen_reserve >= VOID_FILLED);
int pop_ok = -(zen::genome::active_cell_count > ZENO_SCAR_FLOOR);
int do_fragment = frag_trigger & pop_ok;

// Xả reserve về 0
mandala_grid[queen_idx].shunyata_void[VOID_OFFSET_EPIGENETIC] =
    citta_select(do_fragment, 0,
                 mandala_grid[queen_idx].shunyata_void[VOID_OFFSET_EPIGENETIC]);

// Ép tension = VOID_FILLED → kích nổ ở tick sau
mandala_grid[queen_idx].shunyata_void[VOID_OFFSET_TENSION] =
    citta_select(do_fragment, VOID_FILLED,
                 mandala_grid[queen_idx].shunyata_void[VOID_OFFSET_TENSION]);

// Death cascade (Phase 2) sẽ tự động:
//   → phân phối 255 sẹo cho 4 hàng xóm
//   → mỗi hàng xóm nhận ~63 sẹo → kích Birth gate
//   → 4 colony mới emerge
```

**Hằng số cần thêm:** KHÔNG CÓ.

---

## VI. KIỂM CHỨNG

1. `255 = 4 × 63 + 3` → Bảo toàn (A21). Kiểm bằng `static_assert` tại compile.
2. Naraka: chỉ dùng `citta_select` → branchless.
3. Chain: S1 tích reserve → S2 trigger khi reserve max → cascade → Birth → S1 lại tích.
