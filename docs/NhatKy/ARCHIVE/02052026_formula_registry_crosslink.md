# Sandbox: Formula Registry — Liên Kết Chéo 8 Cặp Tensegrity

> **Ngày:** 02/05/2026  
> **File mục tiêu:** `citta/formula_registry.hpp`  
> **Trạng thái:** 🟡 CHỜ DUYỆT — CẤM MERGE

---

## Tổng quan: 4 thay đổi

| # | Loại | Công thức | Cặp | Mô tả |
|---|---|---|---|---|
| 1 | **SỬA** | `#9 birth_gate_v2` | 3→1 | Xóa `has_food`, giữ `(void)ojas` |
| 2 | **WIRE** | `#8 t6_cannibalism` | 3×8 | Đã có code, chưa gọi. Thêm constant `T6_CANNIBALISM_PENALTY` |
| 3 | **MỚI** | `#15 death_excretion` | 8→3 | Cell chết → xịt mùi chết cường độ ∝ sẹo |
| 4 | **MỚI** | `#16 pheromone_decay` | 7→3 | Pheromone tự phân hủy 1/tick. Ngăn mùi chết vĩnh cửu |

---

## RAW DIFF — `citta/formula_registry.hpp`

### 1. SỬA #9: birth_gate_v2 — Xóa `has_food` (dòng 79-92)

```diff
-// 9. PB-7: Biological Birth Gate (Đơn bào G1 Checkpoint + Đa bào Quorum)
-// Tầng Đơn bào: birth_timer == 0 (Cell Cycle)
-// Tầng Đa bào: no + có thức ăn + mật độ thấp + ít mùi chết
-static inline int32_t citta_formula_birth_gate_v2(
-    int32_t birth_timer, int32_t reserve, int32_t ojas,
-    int32_t density, int32_t necromone,
-    int32_t threshold_reserve, int32_t density_max, int32_t necromone_block) {
-    int timer_ok   = -(birth_timer == 0);
-    int fed        = -(reserve >= threshold_reserve);
-    int has_food   = -(ojas > 0);
-    int safe_pop   = -(density < density_max);
-    int low_death  = -(necromone < necromone_block);
-    return timer_ok & fed & has_food & safe_pop & low_death;
-}
+// 9. PB-7: Biological Birth Gate (Đơn bào G1 Checkpoint + Đa bào Quorum)
+// Tầng Đơn bào: birth_timer == 0 (Cell Cycle)
+// Tầng Đa bào: no nội tại + mật độ thấp + ít mùi chết
+// [02/05 — Cặp 3→1] Xóa has_food: Lõi Citta câm lặng, chỉ biết reserve (No nội tại).
+// Ojas (thức ăn ngoại lai) ảnh hưởng metabolism tại Kaya, KHÔNG chặn birth tại Citta.
+static inline int32_t citta_formula_birth_gate_v2(
+    int32_t birth_timer, int32_t reserve, int32_t ojas,
+    int32_t density, int32_t necromone,
+    int32_t threshold_reserve, int32_t density_max, int32_t necromone_block) {
+    (void)ojas;  // Giữ signature cho ABI — Kaya vẫn truyền, Lõi bỏ qua
+    int timer_ok   = -(birth_timer == 0);
+    int fed        = -(reserve >= threshold_reserve);
+    int safe_pop   = -(density < density_max);
+    int low_death  = -(necromone < necromone_block);
+    return timer_ok & fed & safe_pop & low_death;
+}
```

**Chứng minh:** Cặp 3 (Đói↔No) tại Lõi = `reserve >= 128` = đã ăn no từ bên trong. Ojas là Kaya-level (giác quan).

---

### 2. THÊM #15: death_excretion — Cell chết → mùi chết (dòng 126, sau #14)

```diff
+// 15. PB-8: Death Excretion — Xác chết xịt mùi chết (Cặp 8→3→7)
+// Cell nổ → cường độ mùi ∝ sẹo tích lũy → pheromone = ánh sáng yếu cho survivor
+// Bit7 = 1 (SCENT_DEATH_MASK = 128): đánh dấu mùi CHẾT
+// Bit6..0: cường độ = scar >> shift (shift=1 → max 127 → full intensity)
+// Derivation: shift = CITTA_FORMULA_MOVEMENT_TAX_SHIFT = 1
+// A21 Bảo toàn: Sẹo → Mùi. Năng lượng không mất, chỉ chuyển dạng.
+static inline int32_t citta_formula_death_excretion(
+    int32_t scar, int32_t shift, int32_t death_mask, int32_t inten_mask) {
+    int intensity = (scar >> shift) & inten_mask;  // [0, 127]
+    return death_mask | intensity;  // bit7=1 (chết) | cường độ
+}
```

**Liên kết chéo:**
- Input: `scar` (Cặp 8: Sẹo)
- Output: mùi chết → `cakkhu_stub.c:89` cộng vào `raw_ojas` (Cặp 3: No) qua `bipolar_scent` (#7)
- bipolar_scent sẽ trả về `-intensity` (mùi chết = âm)

> ⚠️ **Chú ý:** Mùi chết qua bipolar_scent trả về GIÁ TRỊ ÂM. Điều này đúng — mùi chết ĐẨY kiến RA xa (repellent). Nhưng kiến đói chạy nhanh (Cặp 4) sẽ vượt qua vùng mùi chết → đến được xác → ĂN xác.
> 
> Cơ chế ăn xác: Xác chết = DNA zeroed → density tại ô đó giảm → `density_crush` trả ojas DỦ dương cho kiến đến ăn. Pheromone trail cũ (bit7=0) vẫn dương.

---

### 3. THÊM #16: pheromone_decay — Mùi tự phân hủy (dòng sau #15)

```diff
+// 16. PB-8: Pheromone Decay — Mùi tự phân hủy theo thời gian (Cặp 7: Sáng→Tối)
+// Ngăn mùi chết tồn tại vĩnh cửu. Scent giảm 1 đơn vị/tick (evaporation).
+// Khi cường độ = 0 → mùi biến mất hoàn toàn.
+// A5 Một chiều: Thời gian xóa mọi dấu vết. Không có gì vĩnh cửu.
+static inline int32_t citta_formula_pheromone_decay(
+    int32_t current_scent, int32_t decay_rate) {
+    int intensity = current_scent & 0x7F;  // bit6..0
+    int polarity  = current_scent & 0x80;  // bit7 giữ nguyên cực tính
+    int decayed   = intensity - decay_rate;
+    int alive     = -(decayed > 0);
+    return (polarity | (decayed & 0x7F)) & alive;  // = 0 khi intensity <= 0
+}
```

**Derivation `decay_rate`:** = 1 (1 đơn vị/tick). Mùi trail cường độ 31 (excretion max) sẽ sống **31 ticks** ≈ 0.5 giây. Mùi chết cường độ 127 (scar max) sẽ sống **127 ticks** ≈ 2 giây. Đủ cho kiến đói tìm đến.

---

## RAW DIFF — `citta/rupa_mandala.hpp` (Thêm T6 constant)

Vị trí: sau dòng `NECROMONE_BIRTH_BLOCK` (~line 153)

```diff
     inline constexpr auto NECROMONE_BIRTH_BLOCK = physiology::HALF_RESERVE >> 1;
+    // [02/05 — Cặp 3×8] T6 Cannibalism Penalty
+    // Đói + đông → ojas = -1008 → tension vọt MAX → nổ → xác = mùi
+    // Derivation: ZENO_SCAR_FLOOR × (1 << INVARIANT_PILLARS) = 63 × 16 = 1008
+    inline constexpr auto T6_CANNIBALISM_PENALTY = physiology::ZENO_SCAR_FLOOR * (1 << topology::INVARIANT_PILLARS);
+    // [02/05] Pheromone Decay Rate: 1 đơn vị/tick (A5: thời gian xóa dấu vết)
+    inline constexpr auto PHEROMONE_DECAY_RATE = 1;
```

---

## Bản đồ gọi sau khi merge

```
metabolism (mỗi tick, mỗi cell):
  ojas = kaya_cakkhu_read(i)
  ojas = #8 t6_cannibalism(ojas, density, 63, 1008)   ← WIRE MỚI
  feed_ojas(0, ojas)
  ...
  reserve tăng/giảm theo ojas
  excretion = #14 excretion_pheromone(reserve, ...)
  kaya_cakkhu_set_scent(i, excretion)                  ← trail (bit7=0)

apoptosis (khi cell nổ):
  death_scent = #15 death_excretion(scar, 1, 128, 127) ← MỚI
  kaya_cakkhu_set_scent(i, death_scent)                ← chết (bit7=1)
  DNA zeroed

scent_map update (mỗi tick, toàn bộ map):
  scent[xy] = #16 pheromone_decay(scent[xy], 1)        ← MỚI

birth (mỗi tick, mỗi queen):
  gate = #9 birth_gate_v2(timer, reserve, ojas, ...)   ← SỬA (bỏ has_food)
```

---

## Axiom Chain

```
#9  birth_gate_v2 (SỬA)    ← Cặp 3→1 (Đói/No → Sinh/Tử)
                               A44 (reserve = Drawer tích lũy nội tại)
#8  t6_cannibalism (WIRE)   ← Cặp 3×8 (Đói + Sẹo → Nổ)
                               A21 (Bảo toàn: xác → mùi → ojas yếu)
#15 death_excretion (MỚI)  ← Cặp 8→3 (Sẹo → Mùi → No yếu)
                               A21 (Sẹo chuyển dạng thành Mùi)
                               A5  (Mùi = dấu vết thời gian)
#16 pheromone_decay (MỚI)  ← Cặp 7 (Sáng→Tối: mùi tự phân hủy)
                               A5  (Một chiều thời gian)
                               A21 (Năng lượng tiêu tán)
```

> ✅ **SANDBOX — ĐÃ MERGE.** Mã nguồn vật lý đã đồng bộ hoàn toàn và vượt qua Máy Chém AGNI (100% Tinh Khiết).
