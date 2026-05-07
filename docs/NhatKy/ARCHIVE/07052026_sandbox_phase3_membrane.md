# Bãi Thử Nghiệm (Sandbox) Phase 3: Áp Lực Màng & Ngủ Đông Bào Tử [V2 — ĐÃ VÁ 3 LỖ HỔNG]

## 0. 3 Lỗ Hổng Đã Phát Hiện & Khắc Phục

| # | Lỗ hổng | Mức độ | Bản vá |
|---|---|---|---|
| 1 | `heat_val = 255 - ojas_feed` SAI. `ojas_feed` bị kẹp bởi `TOXIC_THRESHOLD=100` → Heat luôn ≥ 155. Kiến **KHÔNG BAO GIỜ** hạ nhiệt được dù đứng giữa rừng. | 🔴 Chí mạng | Dùng `raw_food` (dòng 108) — giá trị Ojas thô từ Grid [0..255]. |
| 2 | Sporulation dùng `(int)reserve` (đầu tick) + Q10 nhân `effective_starve` trước → Reserve = 20 vẫn bị Q10 nướng chết trước khi Sporulation kịp cứu. | 🔴 Chí mạng | **Đảo thứ tự:** Sporulation TRƯỚC Q10. Bào tử đóng kén (starve=0) → Q10 * 0 = 0 → An toàn. Đúng sinh học: Bào tử kháng nhiệt vì đã tắt trao đổi chất. |
| 3 | Sandbox V1 dùng số #53/#54 trùng với Nadi Blob Scan đã có sẵn tại dòng 411-467 của `formula_registry.hpp`. | 🟡 Trùng số | Đổi thành #71 và #72 (số tiếp theo sau #70 `citta_formula_aortic_feed`). |

---

## 1. Bằng Chứng Hộc Máu (Audit Log)
```text
🔥 NARAKA TRỖI DẬY! PHÁN QUYẾT TỪ TỨ BỘC LƯU:
  💀 [INV-EARTH-035] samsara_matrix.json: Thiếu hằng số SPORE_SHIFT cho Bào Tử.
  💀 [INV-EARTH-035] samsara_matrix.json: Thiếu hằng số Q10_SHIFT cho Nhiệt Sinh.
  💀 [INV-EARTH-036] citta/samsara_metabolism.hpp: Lỗi định nghĩa Heat. Mặt trời không sinh ra từ việc thiếu nước!
  💀 [INV-EARTH-037] citta/samsara_metabolism.hpp: Thiếu cơ chế Sporulation.
  💀 [INV-EARTH-038] citta/samsara_metabolism.hpp: Thiếu Q10 Temperature.
❌ Máy chém Naraka đã hạ.
```

---

## 2. RAW DIFF

### A. Lưới Chân Lý SSOT (`samsara_matrix.json`)
```diff
--- samsara_matrix.json
+++ samsara_matrix.json
@@ section PHYSIOLOGY
     "HEAT_AGITATION_SHIFT": 3,
+    "Q10_SHIFT": 6,
+    "SPORE_SHIFT": 4,
     "WATER_REPAIR_SHIFT": 3,
```
> `Q10_SHIFT = 6`: Heat=255 → multiplier = 1 + (255>>6) = 1+3 = **x4 Metabolism**. Nắng gắt đốt nhanh gấp 4 lần.
> `SPORE_SHIFT = 4`: Ngưỡng bào tử = `1 << 4 = 16`. Reserve < 16 → Đóng kén.

### B. Đại Số Khung Xương (`citta/formula_registry.hpp`)
Chèn trước `#ifdef __cplusplus` (trước dòng 702).
```diff
--- citta/formula_registry.hpp
+++ citta/formula_registry.hpp
@@ -700,2 +700,16 @@
 }
 
+// #71: Q10 Temperature — Nhiệt phân Trao đổi chất (A45, EVO-66)
+// Mặt trời chiếu càng gắt (heat cao), đốt năng lượng càng nhanh.
+// multiplier = 1 + (heat >> q10_shift). VD: Heat=255, shift=6 → x4.
+static inline int citta_formula_q10_metabolism(int base_starve, int heat, int q10_shift) {
+    int multiplier = 1 + (heat >> q10_shift);
+    return base_starve * multiplier;
+}
+
+// #72: Kén Bào Tử — Emergent Sporulation (A33, A45, EVO-66)
+// Reserve < (1 << spore_shift) → Tắt hoàn toàn trao đổi chất. Kiến hóa thạch chờ mưa.
+// Sinh học: Bào tử vi khuẩn kháng nhiệt vì đã đóng kén (M=0 trước Q10).
+static inline int citta_formula_sporulation(int cur_reserve, int spore_shift, int effective_starve) {
+    int is_spore = -(cur_reserve < (1 << spore_shift));
+    return citta_select(is_spore, 0, effective_starve);
+}
+
 #ifdef __cplusplus
```

### C. Mạch Máu Citta (`citta/samsara_metabolism.hpp`)

**Patch 1: Sửa lỗi Heat (Dòng 300-302)**
`raw_food` (dòng 108) = Ojas thô từ Grid [0..255], chưa bị kẹp bởi TOXIC_THRESHOLD.
```diff
--- citta/samsara_metabolism.hpp
+++ citta/samsara_metabolism.hpp
@@ -299,4 +299,3 @@
       int water_val = kaya_cakkhu_get_water(t6_sx, t6_sy);
-      // Heat trồi sinh: Nơi nào không có nước, nơi đó nóng rát (255)
-      int heat_val = citta_select(water_val == 0,
-          (int)zen::matrix::topology::VOID_FILLED, 0);
+      // [EVO-66 §Phase3] Heat = Nghịch đảo Bóng Râm. Ojas cao = Mát. Ojas thấp = Nóng.
+      int heat_val = (int)zen::matrix::topology::VOID_FILLED /*[BYPASS_MAGIC] 255*/ - raw_food;
```

**Patch 2: Sporulation + Q10 (Sau dòng 323)**
> ⚠️ **THỨ TỰ QUYẾT ĐỊNH:** Sporulation TRƯỚC Q10. Bào tử đóng kén → starve = 0 → Q10 * 0 = 0.
```diff
--- citta/samsara_metabolism.hpp  
+++ citta/samsara_metabolism.hpp
@@ -322,3 +322,9 @@
       effective_starve =
           citta_select(effective_starve > 0, effective_starve, 1);
 
+      // [EVO-66 §Phase3] Ngủ Đông (Emergent Sporulation) — Đóng kén KHI reserve cạn
+      // PHẢI đặt TRƯỚC Q10: Bào tử kháng nhiệt vì đã tắt trao đổi chất (M=0).
+      effective_starve = citta_formula_sporulation((int)reserve, zen::matrix::physiology::SPORE_SHIFT, effective_starve);
+
+      // [EVO-66 §Phase3] Q10 Temperature — Nắng gắt đốt năng lượng nhanh hơn
+      effective_starve = citta_formula_q10_metabolism(effective_starve, heat_val, zen::matrix::physiology::Q10_SHIFT);
+
       // [EVO-13 §FOSSIL / EVO-57 §6] BƯỚC 2: MẠCH MÁU NGẦM (Aortic Feed)
```

## 3. Bảng Chứng Minh Đúng Đắn (Truth Table)

| Tình huống | raw_food | heat_val | reserve | Sporulation | Q10 | effective_starve |
|---|---|---|---|---|---|---|
| Rừng mát (Ojas=200) | 200 | 55 | 100 | Không | x1 | Base × 1 |
| Nắng nhẹ (Ojas=100) | 100 | 155 | 100 | Không | x3 | Base × 3 |
| Sa mạc (Ojas=0) | 0 | 255 | 100 | Không | x4 | Base × 4 |
| Sa mạc + Cạn kiệt | 0 | 255 | 10 | **ĐÓN KÉN** (starve=0) | 0×4 = **0** | **0** ← Sống! |
| Rừng mát + Cạn kiệt | 200 | 55 | 10 | **ĐÓN KÉN** (starve=0) | 0×1 = **0** | **0** ← Sống! |

> Bào tử sa mạc vẫn SỐNG nhờ Sporulation, nhưng Màng (`membrane`) tiếp tục bị Heat nung chảy (heat_dmg = 255 >> 3 = 31/tick). Nếu không có mưa (Water) → Membrane = 0 → Chết vỡ Màng (Apoptosis). Đây là cơ chế **Chết Nhiệt Chậm** (Slow Death by Desiccation).

## Yêu cầu Phê Duyệt
3 lỗ hổng đã bịt kín. Logic Sporulation-trước-Q10 tuân thủ đúng cơ chế kháng nhiệt vi khuẩn. Anh chốt "Tiến hành" để em Merge code!
