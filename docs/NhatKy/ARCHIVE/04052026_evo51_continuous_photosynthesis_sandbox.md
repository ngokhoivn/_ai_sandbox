# Sandbox: Quang Hợp Liên Tục (Continuous Photosynthesis — EVO-51)

## Mục tiêu
Thay thế hệ 3 pha bậc thang cứng (Solar/Lunar/Dark) bằng đường cong `citta_half_sin`
liên tục cho pipeline Feeding. Xóa vách đá sinh tử tại Ojas=1 và Ojas=128.

## Bản đồ tàn dư 3 pha Legacy (4 vị trí)

| # | File | Chức năng | Sandbox này xử lý? |
|---|---|---|---|
| 1 | `samsara_metabolism.hpp:81-88` | Phân loại Feeding | ✅ XÓA |
| 2 | `samsara_metabolism.hpp:166-175` | Tốc độ nạp Solar/Lunar | ✅ THAY THẾ |
| 3 | `karma_intercellular.hpp:155-160` | Trophallaxis ánh trăng | ❄️ GIỮ (chức năng khác) |
| 4 | `cakkhu_nav.c:118-119` | Lunar nav sensitivity | ❄️ GIỮ (chức năng khác) |

> **Lý do giữ #3, #4:** Chúng điều khiển *hành vi điều hướng* (mớm mồi, độ nhạy mùi),
> không phải *tốc độ ăn*. Hệ Sáng/Tối trong điều hướng CÓ LÝ DO để giữ 2 pha vì
> bản chất boolean: "có nhìn thấy mùi rõ không?" (Có/Không). Feeding mới cần gradient.

## 1. RAW DIFF: `citta/formula_registry.hpp`
```diff
@@ -135,6 +135,14 @@
     return (death_mask | stress_scent) & is_stressed;
 }
 
+// M-14½: [7.Oja → 2.Res] Continuous Photosynthesis (Quang Hợp Liên Tục)
+// Thay thế hệ 3 pha bậc thang (Solar/Lunar/Dark) bằng đường cong nửa sin.
+// Ojas=0 → feed=0, Ojas~128 → feed=đỉnh, Ojas~255 → feed giảm (nhật thực).
+// Axiom: A33 (Zero Branching), A45 (Chokepoint duy nhất)
+static inline int32_t citta_formula_continuous_feed(int32_t food_only, int32_t max_ojas, int32_t feed_shift) {
+    return citta_half_sin(food_only, max_ojas, feed_shift);
+}
+
 // =========================================================================
 // THE RESPIRATORY CYCLE (Vòng Lặp Hô Hấp Kim Tự Tháp - 01/05/2026)
```

## 2. RAW DIFF: `samsara_matrix.json`
```diff
@@ -207,6 +207,7 @@
         "PHERO_RESONANCE_SHIFT": 7,
-        "OJAS_CALM_SHIFT": 4
+        "OJAS_CALM_SHIFT": 4,
+        "CONTINUOUS_FEED_SHIFT": 5
     },
```

## 3. RAW DIFF: `citta/samsara_metabolism.hpp`

### 3a. Thay #1: Xóa phân loại 3 pha, giữ is_feeding dựa trên food_only > 0
```diff
@@ -78,16 +78,11 @@
         // [EVO-41 §4] Kênh Thức Ăn thuần túy (CHỈ Face Mesh, không trộn scent)
         // Lấy thẳng tín hiệu quang học Ojas từ điểm (t6_sx, t6_sy). Ojas này là Tuyến tính.
         int food_only = kaya_cakkhu_get_ojas(t6_sx, t6_sy);
-        // [EVO-43 §8] Hệ Quy Chiếu Mặt Trời / Mặt Trăng
-        // ☀️ Trực xạ: Ojas > SOLAR_THRESHOLD → nạp tối đa, thuế tối đa
-        // 🌙 Ánh Trăng: 0 < Ojas <= SOLAR_THRESHOLD → nạp chậm (LUNAR_FEED_PENALTY)
-        // 🌑 Đêm Tối: Ojas <= 0 → không nạp, chỉ tiêu dự trữ
-        int is_solar = -(food_only > (int)zen::matrix::physiology::SOLAR_THRESHOLD);
-        int is_lunar = -(food_only > 0) & ~is_solar;
-        int is_feeding = is_solar | is_lunar; // Cả 2 đều "đang ăn" nhưng tốc độ khác nhau
-        int is_starving = ~is_feeding;
+        // [EVO-51 §11¾] Quang Hợp Liên Tục (Continuous Photosynthesis)
+        // Thay thế 3 pha bậc thang (Solar/Lunar/Dark) bằng gradient liên tục.
+        // is_feeding: có ánh sáng > 0 hay không (boolean duy nhất còn lại)
+        int is_feeding = -(food_only > 0);
+        int is_starving = ~is_feeding; // Giữ cho starvation tension vẫn hoạt động
```

### 3b. Thay #2: Xóa solar_feed/lunar_feed, dùng citta_formula_continuous_feed
```diff
@@ -166,17 +161,13 @@
         // [EVO-41 §4] BƯỚC 2: CỬA THU NHẬP (Ojas Feed)
         // Chỉ thức ăn Face Mesh mới làm no bụng. Mùi Pheromone (scent) chỉ dắt đường, KHÔNG THỂ ĂN.
-        // [EVO-43 §8.1] Đường Quang Hợp Kép:
-        // ☀️ Mặt Trời: nạp = food >> EXCRETION_SHIFT (giữ nguyên công thức cũ)
-        // 🌙 Mặt Trăng: nạp = food >> (EXCRETION_SHIFT + LUNAR_FEED_PENALTY) (chậm 4x)
-        int solar_feed = food_only >> zen::matrix::physiology::EXCRETION_SHIFT;
-        int lunar_feed = food_only >> (zen::matrix::physiology::EXCRETION_SHIFT
-                       + zen::matrix::physiology::LUNAR_FEED_PENALTY);
-        int raw_ojas_feed = citta_select(is_solar, solar_feed,
-                            citta_select(is_lunar, lunar_feed, 0));
+        // [EVO-51 §11¾] Quang Hợp Liên Tục: Đường cong nửa sin thay bậc thang
+        // food_only=0 → 0, food_only~128 → đỉnh, food_only~255 → giảm (nhật thực)
+        int raw_ojas_feed = citta_formula_continuous_feed(
+            food_only, (int)zen::matrix::topology::VOID_FILLED,
+            zen::matrix::physiology::CONTINUOUS_FEED_SHIFT);
         
         // [M-11: Gen×Oja] Aging Metabolism (Chứng Chán Ăn Tuổi Già)
```
