# Bãi Thử: Vòng 2 - Ojas Lan Tỏa & Phân Hủy Parabol (OQ-A1 & OQ-A2) — Phiên bản 2 (Sau Rà Soát)

> **Luật G.1:** Khai báo RAW DIFF vào bãi thử trước khi trộn vào mã nguồn vật lý.
> **Mục tiêu:** 
> 1. Xóa bỏ Ojas nhị phân (0/255) bật tắt như công tắc. Thay bằng cơ chế khuyếch tán (Blur) và phân hủy Parabol qua `cv2`.
> 2. Mùi Ojas (scent) kích hoạt trực tiếp vào hệ thần kinh vận động của Kaya (OQ-A2).

## [AUDIT] 4 Lỗ Hổng Đã Xử Lý

| # | Lỗ Hổng | Mức | Xử Lý |
|---|---|---|---|
| 1 | Ojas field tích lũy > 255 trước Blur → bão hòa toàn map | 🔴 | `np.clip` TRƯỚC `GaussianBlur` |
| 2 | C++ bare-metal `eye_process` đang ghi Ojas vào SHM → Python ghi đè sẽ Parabol nhân đôi | 🔴 | Python ghi thẳng `/dev/shm/citta_ojas.bin`, bypass kênh R của `eye_process` |
| 3 | `o_c` âm (đất ngộ độc) → `f_ojas_scent` âm → kiến bị chậm lại | 🟢 **FEATURE** | Ghi nhận Trồi Sinh: Kiến trên đất ngộ độc tự nhiên giảm hưng phấn. Tài liệu hóa vào EVO-43 §5.3 |
| 4 | Step 1 + Step 2 cùng thêm dòng cuối PHYSIOLOGY → merge conflict | 🟡 | Gộp thành 1 block diff duy nhất |

---

## 1. samsara_matrix.json

> Gộp chung với Step 1 để tránh merge conflict (#4).

```diff
--- samsara_matrix.json
+++ samsara_matrix.json
@@ -179,3 +179,8 @@
         "RESERVE_TAX_MAX": "physiology::INSTINCT_COUNT",
-        "OBESITY_THRESHOLD": "topology::VOID_FILLED - physiology::NECRO_SHIFT_BASE"
+        "OBESITY_THRESHOLD": "topology::VOID_FILLED - physiology::NECRO_SHIFT_BASE",
+        "OJAS_FORCE_SHIFT": 4,
+        "PHERO_FORCE_SHIFT": 4,
+        "OJAS_SCENT_SHIFT": 4,
+        "MAX_STEP_Q4": 240
     },
     "BARDO": {
@@ -201,3 +206,7 @@
         "BRIGHTNESS_ATTENUATION_SHIFT": 2,
         "SROTRA_MEL_SHIFT": 20,
-        "VACA_SUBDIVISION_STEPS": 16
+        "VACA_SUBDIVISION_STEPS": 16,
+        "OJAS_BUILDUP_RATE": 50.0,
+        "OJAS_DECAY_K": 1.5,
+        "OJAS_MIN_DECAY": 1.0,
+        "OJAS_BLUR_KERNEL": 31
     },
```

## 2. bardo/physics_engine.py

> **[FIX #1]** `np.clip` TRƯỚC `GaussianBlur` để giá trị không vượt 255 khi lan tỏa.
> **[FIX #2]** Thêm hàm `write_ojas_shm()` ghi trực tiếp vào `/dev/shm/citta_ojas.bin`, bypass pipeline C++ bare-metal.

```diff
--- bardo/physics_engine.py
+++ bardo/physics_engine.py
@@ -9,2 +9,3 @@
 GRAZING_PATH = '/dev/shm/citta_grazing.bin'
+OJAS_SHM_SIZE = 0  # Sẽ được set lúc gọi
 
@@ -52,2 +53,33 @@
 
+# [EVO-43] Khuyếch tán Ojas (Ánh sáng lan tỏa) và phân hủy Parabol
+def diffuse_ojas(ojas_field, face_mask, buildup_rate, decay_k, min_decay, blur_kernel):
+    # 1. Bơm Ojas tại vị trí có mặt người (Face ON)
+    ojas_field[face_mask > 0] += buildup_rate
+    
+    # [FIX #1] CHẶN tại 255 TRƯỚC KHI blur để tránh bão hòa toàn bản đồ
+    np.clip(ojas_field, 0.0, 255.0, out=ojas_field)
+    
+    # 2. Khuyếch tán (Gió thổi lan Ojas)
+    if blur_kernel > 0:
+        ojas_field = cv2.GaussianBlur(ojas_field, (blur_kernel, blur_kernel), 0)
+        
+    # 3. Phân hủy Parabol: k * sqrt(255 - y). Càng ít Ojas, tan càng nhanh.
+    decay = np.sqrt(np.maximum(255.0 - ojas_field, 0.0)) * decay_k + min_decay
+    ojas_field -= decay
+    
+    # 4. Giới hạn [0, 255]
+    np.clip(ojas_field, 0.0, 255.0, out=ojas_field)
+    
+    return ojas_field, ojas_field.astype(np.uint8)
+
+# [FIX #2] Ghi Ojas đã khuếch tán trực tiếp vào SHM (bypass eye_process C++)
+def write_ojas_shm(ojas_uint8, map_w, map_h):
+    ph_size = map_w * map_h
+    try:
+        with open(OJAS_PATH, 'r+b') as f:
+            f.write(ojas_uint8.tobytes()[:ph_size])
+    except FileNotFoundError:
+        pass  # eye_process chưa tạo file → bỏ qua, frame sau sẽ có
+
 # [EVO-42] Tái sinh mặt đất: Bốc hơi chất độc chăn thả (Grazing) theo thời gian
```

## 3. maya/bardo_daemon.py

> **[FIX #2]** KHÔNG đổi kênh R của `rgb_int32`. Giữ nguyên `face_binary` cho `eye_process` (để nó
> vẫn tính Sobel + Dwell Time cho Pheromone). Python ghi Ojas riêng vào SHM.

```diff
--- maya/bardo_daemon.py
+++ maya/bardo_daemon.py
@@ -42,2 +42,7 @@
 
+OJAS_BUILDUP_RATE = float(MATRIX['BARDO'].get('OJAS_BUILDUP_RATE', 50.0))
+OJAS_DECAY_K = float(MATRIX['BARDO'].get('OJAS_DECAY_K', 1.5))
+OJAS_MIN_DECAY = float(MATRIX['BARDO'].get('OJAS_MIN_DECAY', 1.0))
+OJAS_BLUR_KERNEL = int(MATRIX['BARDO'].get('OJAS_BLUR_KERNEL', 31))
+
 # Biến toàn cục cho IPC
@@ -150,2 +155,5 @@
 
+    # Khởi tạo trường năng lượng Ojas
+    ojas_field = np.zeros((MAP_H, MAP_W), dtype=np.float32)
+
     # 5. Vòng lặp luân hồi (Samsara Loop)
@@ -163,3 +171,10 @@
         
+        # [EVO-43] Khuyếch tán và phân hủy Ojas (Parabol)
+        ojas_field, ojas_binary = physics.diffuse_ojas(
+            ojas_field, face_binary, 
+            OJAS_BUILDUP_RATE, OJAS_DECAY_K, OJAS_MIN_DECAY, OJAS_BLUR_KERNEL)
+        
+        # [FIX #2] Ghi Ojas đã khuếch tán trực tiếp vào SHM (bypass eye_process)
+        physics.write_ojas_shm(ojas_binary, MAP_W, MAP_H)
+        
         # Gửi dữ liệu vào Mắt thần C++
-        rgb_int32 = cv2.merge([face_binary, gray, b_channel]).astype(np.int32)
+        # GIỮ NGUYÊN face_binary ở kênh R cho eye_process (Sobel + Dwell Time Pheromone)
+        rgb_int32 = cv2.merge([face_binary, gray, b_channel]).astype(np.int32)
```

## 4. kaya/indriya/cakkhu_stub.c

> **[OQ-A2]** Hưng phấn Ojas: `f_ojas_scent = o_c >> OJAS_SCENT_SHIFT`.
> **[FEATURE #3 — Trồi Sinh]** `o_c` có thể ÂM khi đất ngộ độc (Grazing > Ojas raw).
> Arithmetic right shift giữ dấu → `f_ojas_scent` ÂM → kiến trên đất độc TỰ NHIÊN giảm hưng phấn.
> Đây là hành vi mong muốn: đất ngộ độc không chỉ trừ dạ dày mà còn triệt tiêu ý chí chạy.

```diff
--- kaya/indriya/cakkhu_stub.c
+++ kaya/indriya/cakkhu_stub.c
@@ -238,14 +238,25 @@
 
-  // [PB-7] Step đã được tính sẵn bởi C++ metabolism (sin_speed + migration)
-  // và ghi vào mass. Đọc trực tiếp.
-  int my_mass = kaya_alaya_get_mass(cell_idx);
-  int step = citta_select(my_mass > 0, my_mass, 1);
-
-  int raw_step = step;
-  unsigned short tmp_x = 0, tmp_y = 0;
-  kaya_alaya_get_coords(cell_idx, &tmp_x, &tmp_y);
-  // We need last_step, but we don't have it explicitly exported. Wait, it's not super critical, let's just use raw_step for now.
-  // Actually, we can add a getter for last_step if we want EMA.
-  // For now, let's simplify and just use raw_step.
-  
+  // ═══════════════════════════════════════════════════════════
+  // [EVO-43] Động lực học Tích phân Euler Q4 Fixed-Point
+  // v_q4 = vận tốc Q4 (last_step). v_thực = v_q4 >> 4.
+  // thrust = Nội Lực (từ Citta metabolism) + Ngoại Lực (gradient + scent + ojas)
+  // drag = v_thực (lực cản tỷ lệ thuận 1:1 với vận tốc pixel)
+  // Terminal Velocity = thrust pixels/tick (đạt sau ~16 frames)
+  // ═══════════════════════════════════════════════════════════
+  int internal_force = kaya_alaya_get_mass(cell_idx);
+  int v_q4 = (int)kaya_alaya_get_last_step(cell_idx);
+  
+  // Ngoại Lực 1: Gradient Ojas (chỉ kéo VỀ PHÍA thức ăn, không đẩy ngược)
+  int f_gradient = citta_select(diff > 0, diff >> OJAS_FORCE_SHIFT, 0);
+  // Ngoại Lực 2: Kích thích mùi Pheromone đồng loại
+  int phero_val = kaya_cakkhu_get_phero(cx, cy);
+  int f_scent = phero_val >> PHERO_FORCE_SHIFT;
+  // Ngoại Lực 3: Hưng phấn / Ngộ Độc do Ojas tại chỗ đứng
+  // [TRỒI SINH EVO-43 §5.3] o_c ÂM khi đất ngộ độc (Grazing > raw Ojas)
+  // → f_ojas_scent ÂM → kiến tự nhiên giảm hưng phấn trên đất chết
+  // → Vùng chết Grazing không chỉ trừ bụng mà còn làm tê liệt chân!
+  int f_ojas_scent = o_c >> OJAS_SCENT_SHIFT;
+  
+  int thrust = internal_force + f_gradient + f_scent + f_ojas_scent;
+  v_q4 = citta_formula_acceleration_q4(thrust, v_q4, MAX_STEP_Q4);
+  
+  int step = v_q4 >> 4;
+  step = citta_select(step > 0, step, 1); // Đảm bảo luôn lết 1 pixel
+
   int jitter_x = (((cx * 13) ^ (cy * 17) ^ cell_idx) % 3) - 1;
@@ -264,3 +275,3 @@
 
-  kaya_alaya_update_position(cell_idx, nx, ny, step);
+  kaya_alaya_update_position(cell_idx, nx, ny, v_q4);
 }
```

## 5. docs/EVOLUTION/43_PARTICLE_DYNAMICS.md — Ghi nhận Trồi Sinh §5.3

> **[FEATURE #3]** Hiện tượng Trồi Sinh cần được ghi vào nguồn SSOT để trở thành Định Lý.

```diff
--- docs/EVOLUTION/43_PARTICLE_DYNAMICS.md
+++ docs/EVOLUTION/43_PARTICLE_DYNAMICS.md
@@ (cuối §5 Hệ Lực, trước §6)
+
+### §5.3 Trồi Sinh: Vùng Chết Tê Liệt Chân (Grazing Paralysis Emergence)
+
+**Phát hiện:** Khi tính lực kích tốc Ojas (`f_ojas_scent = o_c >> OJAS_SCENT_SHIFT`),
+biến `o_c` là kết quả của `read_effective_ojas()` = `raw_ojas - grazing`.
+Trên đất bị ngộ độc nặng (Grazing > Ojas), `o_c` trở thành **số ÂM**.
+Phép dịch phải số học (arithmetic right shift) BẢO TOÀN DẤU ÂM trên `int`.
+
+**Hệ quả vật lý:**
+- `f_ojas_scent` **ÂM** → Thrust bị GIẢM → Vận tốc cực đại (Terminal Velocity) bị rút xuống.
+- Kiến trên vùng chết Grazing không chỉ bị trừ dạ dày (Metabolism Tax) mà còn
+  bị **tê liệt chân** — mất khả năng chạy trốn.
+- Tạo ra **Vòng xoáy tử thần**: Chậm lại → ở lâu hơn trên đất độc → hít thêm độc
+  → chậm hơn nữa → chết.
+
+**Phân loại:** Hành vi Trồi Sinh (Emergence). Không thiết kế chủ đích.
+Phát sinh tự nhiên từ phép Arithmetic Right Shift trên biến có dấu.
+Phù hợp với Axiom A0 (Ý Chí Sinh Tồn bị triệt tiêu bởi Ngoại cảnh quá khắc nghiệt).
```

---

## Bảng Kiểm Tra Giá Trị — Lực Kích Tốc Ojas (f_ojas_scent)

| Kịch bản | `raw_ojas` | `grazing` | `o_c` (eff) | `f_ojas_scent` | Hiệu ứng |
|---|---|---|---|---|---|
| Trên mặt, đất sạch | 255 | 0 | ~765* | **47** | Điên cuồng hưng phấn |
| Gần mặt, đất sạch | 100 | 0 | ~300* | **18** | Hưng phấn vừa |
| Tối tăm, đất sạch | 0 | 0 | 0 | **0** | Không kích tốc |
| Tối tăm, đất ngộ độc | 0 | 200 | −200 | **−12** | 🩸 Tê liệt chân |
| Trên mặt, đất ngộ độc | 255 | 250 | ~515* | **32** | Vẫn hưng phấn (mặt thắng độc) |

> *`o_c` = `(val_ojas * OJAS_WEIGHT=3) + val_phero + scent_signed - density_crush`
