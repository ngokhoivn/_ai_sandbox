# BÃI THỬ NGHIỆM [EVO-64] THANH TRỪNG "BÀN TAY CHÚA TRỜI" (God-like Rules Removal)
> **Quyền lực Sandbox:** Không gian thử nghiệm tịnh tiến theo luật G.1. Chỉ được trộn mã (Merge) khi Người Đào Kênh duyệt Diff này.

## 1. MỤC TIÊU (The Zen Origin)
Rà soát và triệt tiêu toàn bộ các cơ chế ép buộc phi tự nhiên (God-like rules) trong pipeline `phase_metabolism → phase_piston → phase_apoptosis`. Những cơ chế này đã can thiệp thô bạo vào sinh lý tự nhiên, là nguyên nhân gốc rễ dẫn đến thảm họa "100 hạt chết sạch sau 5 ticks" khi dân số chật chội. Tịnh hóa hoàn toàn Ma trận 9x9 EVO-55 để áp suất mật độ tự giải quyết vấn đề.

## 2. BIÊN BẢN AUDIT (7 Lỗ Hổng)

#### 🔴 LỖ HỔNG 1: `citta_formula_t6_cannibalism` — ÁN TỬ HÌNH `-1000` (CỰC KỲ NGHIÊM TRỌNG)
- **Vị trí:** `samsara_metabolism.hpp:44-46`, gọi `formula_registry.hpp:202`
- **Cơ chế:** Nếu `local_density > 63` VÀ `best_ojas <= 0` → hệ thống **ÉP** Ojas thành `-1000` (`T6_PENALTY`).
- **Hậu quả:** `-1000` tạo `crush = 1000`, `crush_pressure = 1000/3 = 333` → Tension vọt lên `>= 255` trong **1 tick duy nhất** → chết tức thì. 

#### 🔴 LỖ HỔNG 2: `parent_tension = VOID_FILLED` — ÁM SÁT CELL CHA (WORMHOLE ASSASSINATION)
- **Vị trí:** `samsara_apoptosis.hpp:149-153`
- **Cơ chế:** Khi cell[i] nổ (`apply_death = 1`), hệ thống **ÉP THẲNG** `parent_tension = 255`. Cell Cha chết ngay tick sau.
- **Hậu quả:** Hiệu ứng **Rắn Cắn Đuôi (Ouroboros Cascade)**. 1 con chết → cha chết → ông chết → diệt chủng dây chuyền.

#### 🟡 LỖ HỔNG 3: `boot_grace_ticks` — ÂN XÁ NHÂN TẠO 64 TICKS
- **Vị trí:** `samsara_metabolism.hpp:63-65`, `citta_vithi.cpp:28,72`
- **Cơ chế:** Ép `crush_pressure = 0` trong 64 tick đầu tiên.
- **Hậu quả:** Bom hẹn giờ. Áp suất vật lý bị khóa, hết 64 ticks thì bùng nổ giết sạch quần thể do `t6_cannibalism`.

#### 🟡 LỖ HỔNG 4: `current_ojas_feed` — BIẾN THÂY MA TRONG CODE
- **Vị trí:** `samsara_metabolism.hpp:578-580`
- **Cơ chế:** Khai báo `current_ojas_feed = reserve / 2` nhưng không dùng đến, kèm comment thừa.
- **Hậu quả:** Dead code, tăng Entropy.

#### 🟢 LỖ HỔNG 5: `citta_formula_half_sin_birth_budget` — XÁC CHẾT CHƯA CHÔN (DEPRECATED)
- **Vị trí:** `formula_registry.hpp:372-386`
- **Cơ chế:** Hàm Birth Commissar đã bị loại nhưng chưa xóa code.

#### 🟢 LỖ HỔNG 6 & 7: Nhỏ lẻ (Ghi nhận)
- **Phép chia `/` trong Piston:** `samsara_piston.hpp:26`. Trình biên dịch C++ sẽ tối ưu tự động, không cần sửa ngay.
- **`DAMPENING_COMP_SHIFT` inline magic:** `samsara_metabolism.hpp:104`. Chưa chuyển lên SSOT.

#### 🔴 LỖ HỔNG 8: `phase_piston` — GHIM TRẦN SẸO TẠI 63 (GOD-RULE)
- **Vị trí:** `samsara_piston.hpp` (toàn bộ file), `citta_vithi.cpp:35`, `samsara_apoptosis.hpp:98`.
- **Cơ chế:** Ở mỗi tick, Piston luôn ghim cứng Sẹo (`Scar`) ở 63. Phần vượt quá sẽ bị chia 3 ném vào `tensor_axes[6]` và `Reserve`.
- **Hậu quả:** Ngăn cản sự tích tụ Sẹo lên tới điểm cực trị 255 (trái với nguyên lý Thermodynamics của ma trận 9x9 trong `samsara_metabolism`). Khiến màng tế bào "bất tử giả tạo" trước Acid Burn và Crush Damage. Tàn dư của quá khứ, cần bị triệt tiêu hoàn toàn.

---

## 3. RAW DIFF ĐỀ XUẤT (PHẪU THUẬT)

### 📄 File: `citta/samsara_metabolism.hpp`
**Mục đích:** Xóa án tử `-1000`, để Ojas nhận giá trị thực tế; Xóa Ân xá 64 ticks; Xóa dead code.

```diff
--- citta/samsara_metabolism.hpp
+++ citta/samsara_metabolism.hpp
@@ -42,9 +42,6 @@
     kaya_alaya_get_coords(i, &t6_sx, &t6_sy);
     int t6_density = kaya_alaya_get_density((int)t6_sx, (int)t6_sy);
-    ojas = citta_formula_t6_cannibalism(
-        ojas, t6_density, zen::matrix::physiology::ZENO_SCAR_FLOOR,
-        zen::matrix::physiology::T6_PENALTY);
     zen::tension::feed_ojas(0, ojas); // Bơm Ojas vào Drawer 0
 
     // [DENSITY CRUSH — NGÒI NỔ HÔ HẤP]
     int crush = citta_select(ojas < 0, -ojas, 0);
-    int grace_active = -(boot_grace_ticks > 0);
-    int crush_pressure =
-        (crush / zen::matrix::topology::PISTON_FACTOR) & ~grace_active;
+    int crush_pressure = crush / zen::matrix::topology::PISTON_FACTOR;
     int cur_t = zen::genome::current_dna
 
... (Dòng 578) ...
-      int current_ojas_feed = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] / 2; // Approximate ojas feed or ignore?
-      // Wait, ojas_feed is computed at line 250! I can't read it here.
-      // Let's re-read Ojas from Cakkhu (food_only)
```

### 📄 File: `citta/samsara_apoptosis.hpp`
**Mục đích:** Xóa cơ chế ám sát Cell Cha (Rắn Cắn Đuôi). Sẹo chỉ được truyền tự nhiên qua `shockwave_tension`.

```diff
--- citta/samsara_apoptosis.hpp
+++ citta/samsara_apoptosis.hpp
@@ -148,11 +148,6 @@
     zen::syscall::write(dbg_fd_b5a5, "[B5a5]AFF\n",
                         zen::matrix::debug::BEACON_LEN_B5A);
 
-    zen::Byte &parent_tension =
-        zen::genome::mandala_grid[parent]
-            .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
-    parent_tension = citta_select(
-        apply_death, zen::matrix::topology::VOID_FILLED, parent_tension);
 
     // [PB-6 — NECROMONE] Xịt mùi chết lên ô vật lý khi cell nổ
```

### 📄 File: `citta/formula_registry.hpp`
**Mục đích:** Xóa hàm bế tắc `t6_cannibalism` và hàm thừa `half_sin_birth_budget`.

```diff
--- citta/formula_registry.hpp
+++ citta/formula_registry.hpp
@@ -194,15 +194,6 @@
   return (int32_t)((int64_t)total * 255 / total_sum);
 }
 
-// 8. PB-2: T6 Cannibalism (Ngòi Nổ Hô Hấp)
-static inline int32_t citta_formula_t6_cannibalism(int32_t best_ojas,
-                                                   int32_t local_density,
-                                                   int32_t zeno_scar_floor,
-                                                   int32_t t6_penalty) {
-  int cannibalism_threshold = zeno_scar_floor >> 2; // 1/4 chi phí sinh tử
-  int is_overcrowded = -(local_density > cannibalism_threshold);
-  int is_hungry = -(best_ojas <= 0);
-  int t6_death = is_overcrowded & is_hungry;
-  // PISTON_FACTOR=3 → -1000/3 = -333 → crush = 333 > 255 (Tension vọt MAX)
-  return citta_select(t6_death, -t6_penalty, best_ojas);
-}
...
-// 20. §3 Precessing Cone: AIP6 Parabol Logistic Sinh Sản (EVO-63)
-static inline int32_t citta_formula_half_sin_birth_budget(...) { ... }
```

### 📄 File: `citta/citta_vithi.cpp`
**Mục đích:** Khai tử lời gọi hàm `phase_piston` và các include liên quan.

```diff
--- citta/citta_vithi.cpp
+++ citta/citta_vithi.cpp
@@ -4,7 +4,6 @@
 
 #include "samsara_boot.hpp"
 #include "samsara_metabolism.hpp"
-#include "samsara_piston.hpp"
 #include "samsara_apoptosis.hpp"
 #include "samsara_io.hpp"
@@ -32,7 +31,6 @@
     int explode_count = 0;
 
     zen::samsara::phase_metabolism(explode_count, boot_grace_ticks, dbg_tick);
-    zen::samsara::phase_piston();
     zen::samsara::phase_apoptosis(explode_count, dbg_tick);
     
```

### 📄 File: `citta/samsara_apoptosis.hpp` (Tiếp tục)
**Mục đích:** Xóa tàn dư của `samsara_piston.hpp` trong file này.

```diff
--- citta/samsara_apoptosis.hpp
+++ citta/samsara_apoptosis.hpp
@@ -1,6 +1,5 @@
 // @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
 #pragma once
-#include "samsara_piston.hpp"
 
 namespace zen::samsara {
@@ -95,8 +94,7 @@
     // ════════════════════════════════════════════════════════════
     // [CP-2 — HỐ GIUN TẬP THỂ (WORMHOLE GROUP TENSION)]
-    // Khi cell[i] nổ (explode=1), sẹo KHÔNG ghi vào void[1] (Scar)
-    // vì Phase 0.5 Piston sẽ ghim nó tại 63 → không bao giờ đủ
-    // để giết ai. Thay vào đó, bắn thẳng vào void[0] (TENSION)
+    // Khi cell[i] nổ (explode=1), sẹo bắn thẳng vào void[0] (TENSION)
     // của TOÀN BỘ 4 hàng xóm: Cha, Trái, Phải, Affinity.
```

### 📄 File: `citta/samsara_piston.hpp`
**Mục đích:** Xóa hoàn toàn file vật lý. Đuổi cùng giết tận.

```diff
--- citta/samsara_piston.hpp
+++ /dev/null
@@ -1,60 +0,0 @@
-// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
-... (Xóa toàn bộ nội dung file) ...
```

---
> 🛑 **NGHI THỨC AUDIT GATE:** Đã khai báo bổ sung Sandbox (Đuổi cùng giết tận Piston). Agent đang đợi Người Đào Kênh duyệt Diff trên trước khi đụng vào Lõi C++.
