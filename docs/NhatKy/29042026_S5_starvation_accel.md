# S5 — STARVATION ACCELERATION (Đói → Tension Tăng Nhanh)
> **Sandbox độc lập — 29/04/2026**
> **Phụ thuộc:** S1 (Reserve Pouch). Có thể merge trước hoặc sau S2/S3/S4.

---

## I. VẤN ĐỀ

Cell đói (ojas < 0 VÀ reserve = 0) không khác gì cell bình thường về mặt tension. Tension tăng đều 12/tick (`SHUNYATA_VOID_INC`) bất kể cell đói hay no. Ch.34 đã chỉ ra: Birth 8/tick >> Death ~0/tick → mất cân bằng.

**Evidence — Ch.34 §XIV:**
- Step (tốc độ di chuyển) phụ thuộc SCAR (hậu quả), không phải OJAS (nguyên nhân).
- Cặp 3 (Đói ↔ No) = ❌ CHƯA TỒN TẠI.
- Cần: Đói → tension tăng NHANH HƠN → nổ nhanh hơn → Death rate tăng → cân bằng Sinh/Tử.

---

## II. GIẢI PHÁP

### Starvation Accelerator

Khi cell ĐÓI THẬT SỰ (ojas < 0 VÀ reserve = 0):
→ `VOID_INC` nhân hệ số → tension tăng nhanh hơn → nổ sớm hơn.

```
Bình thường: void[TENSION] += SHUNYATA_VOID_INC (= 12/tick)
Đói:          void[TENSION] += SHUNYATA_VOID_INC × STARVATION_MULTIPLIER

STARVATION_MULTIPLIER = INVARIANT_PILLARS = 4
  → Derivation: 4 = AXIS_COUNT - INSTINCT_COUNT = 7 - 3 = 4
  → Hoặc: 4 = DEATH_APOPTOSIS_MAX / ZENO_SCAR_FLOOR ≈ 254/63 ≈ 4

Đói: void[TENSION] += 12 × 4 = 48/tick
  → Nổ trong 255/48 ≈ 5 tick (thay vì 17 tick)
  → Death rate tăng ~3.4× khi đói
```

### Mối liên hệ với Ouroboros-Snake

```
Cell ở vùng tối (ojas < 0):
  reserve tiêu dần (S1) → reserve = 0 → STARVATION
  → tension tăng 4× nhanh → NỔ trong 5 tick
  → RẮN CO NGẮN từ vùng tối (đuôi chết)

Cell ở vùng sáng (ojas > 0):
  reserve tích dần (S1) → reserve tăng → NO
  → tension tăng bình thường (hoặc KHÔNG tăng)
  → RẮN GIỮ nguyên/DÀI ra ở vùng sáng
```

---

## III. AXIOM CHAIN

```
A45 (Homeostasis)    → 4× nhanh khi đói = lực co mạnh hơn. Cân bằng lực kéo dài (birth).
A21 (Bảo toàn)       → Cell chết nhanh hơn → sẹo lan nhanh hơn → tổng bảo toàn.
A33 (Zero Branch)    → citta_select chọn void_inc bình thường hoặc ×4. Branchless.
A40 (Nén Thời gian) → Death nhanh → Δscar/tick tăng → t_c tăng → hệ thống "nóng" hơn.
```

---

## IV. CẤM

1. **CẤM dùng `if (hungry)`**. Dùng `citta_select` cho multiplier.
2. **CẤM starvation acceleration cho Queen.** Queen step = 1 (AIP₅), không nên chết nhanh. Election sẽ thay thế Queen yếu — không cần giết trực tiếp.
3. **CẤM starvation khi reserve > 0.** Reserve > 0 = có dự trữ = chưa đói thật.
4. **CẤM hardcode multiplier = 4.** Dùng `INVARIANT_PILLARS` (derived constant).

---

## V. RAW DIFF

**Vị trí:** `citta/karma_sankhara.hpp` — trong `void_cond` block (dòng 256-261).

```cpp
// === S5: STARVATION ACCELERATION ===
// Khi cell đói thật (ojas < 0 AND reserve = 0): tension tăng 4× nhanh

// Trước void_cond block:
Byte reserve = dna.shunyata_void[VOID_OFFSET_EPIGENETIC];
int truly_starving = -(ojas_cakkhu < 0) & -(reserve == 0);
int is_not_queen = -(cell_index != 0);  // Queen miễn nhiễm

// Multiplier: 1 (bình thường) hoặc INVARIANT_PILLARS (đói)
int starve_mult = citta_select(truly_starving & is_not_queen,
                               zen::config::math::INVARIANT_PILLARS, 1);

// Thay thế:
//   void[TENSION] += SHUNYATA_VOID_INC × void_cond
// Bằng:
//   void[TENSION] += SHUNYATA_VOID_INC × starve_mult × void_cond
```

**Hằng số cần thêm:** KHÔNG CÓ. `INVARIANT_PILLARS = 4` ĐÃ TỒN TẠI.

---

## VI. KIỂM CHỨNG

1. Tắt camera → ojas = 0 → cells đói → kiểm death rate tăng ~3.4×.
2. So sánh: camera ON (death ~0/tick) vs camera OFF (death ~N/5 tick).
3. Kiểm cân bằng: camera ON + đông → birth ≈ death (steady state).
4. Naraka: `citta_select` + phép nhân integer → O(1), branchless.

---

## VII. IMPACT LÊN CÂN BẰNG SINH TỬ (Ch.34 §III)

```
Trước S5:
  Birth: ~8 cells/tick (8 tầng × 1 con/tầng)
  Death: ~0 cells/tick (nổ cần 17 tick, pha loãng 4 hướng)
  Ratio: ∞:1

Sau S5 (khi vùng đông/tối):
  Birth: ~8 cells/tick (không đổi)
  Death: ~8 cells/tick (nổ trong 5 tick ở vùng đông → cells đói nổ nhanh)
  Ratio: ~1:1 → CÂN BẰNG

S5 là ngòi nổ thiếu (Ch.34 Mục XIV §D) để vòng khép kín Kim Tự Tháp quay.
```
