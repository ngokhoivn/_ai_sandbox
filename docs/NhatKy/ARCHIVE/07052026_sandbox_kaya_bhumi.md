# BÃI THỬ NGHIỆM ĐỊA HÌNH KAYA BHUMI (07/05/2026)

> **Tuân thủ Luật Sandbox (G.1):** Tuyệt đối không chạm vào mã nguồn vật lý C++ cho đến khi được duyệt. Bãi thử này phơi bày toàn bộ mã `raw diff` để kiến tạo Không gian.

## 1. MẢNG TĨNH: `kaya/kaya_bhumi.h`

Khởi tạo Trái Đất với một vùng Lục Địa (255) bao bọc xung quanh một vùng Biển Sâu (0) ở chính giữa (Mô phỏng hình dáng Củng Mạc và Giác Mạc).

```c
#ifndef KAYA_BHUMI_H
#define KAYA_BHUMI_H

#include <stdint.h>

#define BHUMI_W 14
#define BHUMI_H 14

// 255: Lục Địa (Mainland) - Nơi kiến đi lại
// 0: Biển Sâu (Deep Sea) - Nơi tảo sinh sôi
const uint8_t KAYA_BHUMI_MAP[BHUMI_W * BHUMI_H] = {
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255,   0,   0,   0,   0,   0,   0, 255, 255, 255, 255,
    255, 255, 255,   0,   0,   0,   0,   0,   0,   0,   0, 255, 255, 255,
    255, 255,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 255, 255,
    255, 255,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 255, 255,
    255, 255,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 255, 255,
    255, 255,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 255, 255,
    255, 255,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 255, 255,
    255, 255,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 255, 255,
    255, 255, 255,   0,   0,   0,   0,   0,   0,   0,   0, 255, 255, 255,
    255, 255, 255, 255,   0,   0,   0,   0,   0,   0, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255
};

#endif // KAYA_BHUMI_H
```

## 2. RAW DIFF: TÍCH HỢP VÀO `kaya/kamma/kamma_ca.c`

Trói chặt Phương trình Nhiệt Động Học vào cấu trúc Giải phẫu.

```diff
--- a/kaya/kamma/kamma_ca.c
+++ b/kaya/kamma/kamma_ca.c
@@ -2,12 +2,15 @@
 #include <string.h>
 #include <stdio.h>
 #include <stdlib.h>
+#include "../kaya_bhumi.h"
 
 #define GRID_W 14
 #define GRID_H 14
 
-static const uint32_t HEAT_DECAY = 5;
+// Loại bỏ hằng số tĩnh vì Heat Decay giờ đây phụ thuộc vào Địa hình (Măng-ti)
+static const uint32_t DEEP_SEA_DECAY = 15; // Biển Sâu: Bốc hơi nhanh, hút nhiệt mạnh
+static const uint32_t MAINLAND_DECAY = 2;  // Lục Địa: Giữ ấm lâu
 static const uint32_t HEAT_DIFFUSION = 20; 
 static const uint32_t ALGAE_GROWTH_THRESHOLD = 150;
 static const uint32_t TOXIC_DAMAGE = 5;
 
@@ -34,6 +37,9 @@
         uint32_t my_heat = extract_channel(curr, 0); // Kênh R
         uint32_t my_garb = extract_channel(curr, 1); // Kênh G
         uint32_t my_algae = extract_channel(curr, 2); // Kênh B
         uint32_t my_amip = extract_channel(curr, 3); // Kênh A
+        
+        // ĐỌC ĐỊA HÌNH KAYA BHUMI
+        uint8_t terrain = KAYA_BHUMI_MAP[i];
 
         // 1. Ojas (R) - Lan truyền và Hấp thụ (Tản nhiệt Măng-ti)
         uint32_t sum_heat = my_heat;
@@ -48,7 +54,8 @@
                 sum_heat += neighbor_heat;
             }
         }
-        uint32_t new_heat = sum_heat / (1 + HEAT_DIFFUSION / 10);
-        new_heat = (new_heat > HEAT_DECAY) ? (new_heat - HEAT_DECAY) : 0;
+        
+        uint32_t current_decay = (terrain == 0) ? DEEP_SEA_DECAY : MAINLAND_DECAY;
+        uint32_t new_heat = sum_heat / (1 + HEAT_DIFFUSION / 10);
+        new_heat = (new_heat > current_decay) ? (new_heat - current_decay) : 0;
         
         // 2. Amip Metabolism (A)
@@ -62,6 +69,12 @@
             }
         }
+
+        // LUẬT SINH TỒN THEO ĐỊA HÌNH (BHUMI CONSTRAINTS)
+        // - Kiến rớt xuống Biển Sâu (0) -> Chết đuối (Biến thành rác)
+        if (terrain == 0 && new_amip > 0) {
+            new_garb += new_amip * 2; // Xác kiến thành rác chìm dưới biển
+            new_amip = 0;
+        }
+        // - Tảo bị dạt lên Lục Địa (255) -> Chết khô
+        if (terrain == 255 && new_algae > 0) {
+            new_algae = 0;
+        }
 
         // Cập nhật lại Cell (Toán tử Bit tĩnh)
```

## Phân Tích Cơ Học:
1. **Lớp Măng-ti tản nhiệt (Hắc mạc):** Tốc độ tản nhiệt (Decay) bây giờ không còn cào bằng. Ở Biển Sâu (`terrain == 0`), nhiệt bốc hơi cực nhanh (`15`) tạo Dòng thăng. Ở Lục Địa (`255`), nhiệt tản chậm (`2`) giúp đàn Amip bám trụ giữ ấm.
2. **Luật Biên (Border Constraints):**
   - Amip không thể bơi. Bước xuống mảng 0 là chết đuối, biến thành mồi nuôi tảo.
   - Tảo (Algae) không thể mọc trên cạn. Tràn lên Lục Địa (255) là bốc hơi.
   - Rác (Garbage) sinh ra từ Lục Địa sẽ từ từ trôi dạt (Diffusion) xuống Biển và tích tụ lại đó để nuôi Tảo.

---
> Chờ lệnh duyệt từ Người Đào Kênh để Merge! Đã bật khiên Hard Block!
