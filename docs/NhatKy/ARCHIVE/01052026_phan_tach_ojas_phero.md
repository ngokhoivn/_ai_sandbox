# BÁO CÁO KIỂM TOÁN: LỖI GỘP CHUNG THỨC ĂN VÀ PHEROMONE
*Ngày: 01/05/2026*

## 1. Tuyên bố Sai lầm
Việc gộp chung Thức ăn (Ojas) và Mùi đồng loại (Pheromone) thành một mảng duy nhất là **SAI HOÀN TOÀN** về mặt kiến trúc mô phỏng bầy đàn. 
- Thức ăn là mục tiêu tĩnh (hoặc chuyển động chậm từ môi trường).
- Pheromone là vết tích động do bầy kiến tự tiết ra để giao tiếp.
- Nếu gộp chung, bầy kiến sẽ tự đuổi theo đuôi của nhau thành các vòng tròn tử thần (Death spiral) thay vì tỏa ra đi tìm thức ăn mới, vì mũi của chúng không thể phân biệt được đâu là "miếng mồi thật" và đâu là "cái đuôi của thằng đi trước".

## 2. Bằng chứng vật lý (Evidence) từ Lõi C++ và Python

Quá trình gộp này đang diễn ra ở 3 chốt chặn quan trọng trong kiến trúc hiện tại:

### Bằng chứng 1: Điểm Bơm Pheromone từ Python xuống C++
Tại `bardo/camera_gateway.py` (Dòng 398-403), Python tính toán mật độ kiến (Pheromone Field), làm mờ Gaussian, sau đó nhét nó vào Kênh B (Blue) của `rgb_int32` rồi đẩy thẳng vào cuống họng của C++ (`vision_buffer`):

```python
        # Ghép 3 kênh: R=FaceMesh, G=Camera, B=Pheromone Field
        rgb_int32 = np.zeros((MAP_H, MAP_W), dtype=np.uint32)
        rgb_int32 |= (facemesh_mask.astype(np.uint32)) # R
        rgb_int32 |= (gray.astype(np.uint32) << 8) # G
        rgb_int32 |= (pheromone_uint8.astype(np.uint32) << 16) # B [ĐÂY LÀ PHEROMONE]
```

### Bằng chứng 2: Nồi Lẩu Thập Cẩm tại Lõi Thị Giác C++
Tại `kaya/indriya/cakkhu_nadi.c` (Dòng 164-171), hàm `citta_extract_pheromone_map_native` đã rút Pheromone từ kênh B ra, sau đó **CỘNG TRỰC TIẾP** với Thức ăn chớp nhoáng (`temporal_ojas`), rồi nén tất cả vào một mảng duy nhất là `out_map`.

```c
            // Pheromone thuần khiết (mùi đồng loại) từ kênh B
            int32_t pheromone_b = vision_buffer[idx+2];
            
            // [CHOKEPOINT BỐC HƠI] Đưa Ojas/Pheromone cũ giảm dần về 0
            int32_t decayed_map = ((int32_t)out_map[out_idx] * 245) >> 8;
            
            // [BẰNG CHỨNG GỘP]: Thức ăn (temporal_ojas) và Mùi kiến (pheromone_b) bị cộng làm 1
            int32_t current = decayed_map + temporal_ojas + pheromone_b;
            
            out_map[out_idx] = (uint8_t)citta_clamp(current, 0, 255); // A33: Không rẽ nhánh
```

Mảng `out_map` này chính là file `/dev/shm/citta_pheromone.bin` được chia sẻ ngược ra ngoài.

### Bằng chứng 3: Kiến bị mù lòa, không phân biệt được Mồi và Mùi
Tại `kaya/indriya/cakkhu_stub.c` (Dòng 230-234), khi kiến dò đường, nó gọi hàm `read_effective_ojas`. Hàm này chỉ đọc đúng một biến `raw_ojas` từ bộ nhớ dùng chung (`cakkhu_pheromone`). Nó hoàn toàn mù tịt không biết cục màu xanh lá đằng trước là mồi ngon hay là cục Pheromone do con kiến khác thải ra.

```c
  // Cắt vĩ độ, kinh độ
  unsigned char *ptr = cakkhu_pheromone + cy * CAKKHU_W + cx;
  // [HẬU QUẢ]: raw_ojas chứa cả Thức ăn lẫn Pheromone. Kiến đuổi theo mùi bậy.
  int raw_ojas = *ptr;
```

---

## 3. Kiến nghị Giải phẫu (Phương án Phân tách)

Để sửa sai lầm kiến trúc này mà không phá vỡ tính O(1), ta BẮT BUỘC phải duy trì 2 mảng nhớ dùng chung (Shared Memory) riêng biệt:
1. `/dev/shm/citta_ojas.bin`: Chứa Thức Ăn Thuần (Sinh ra từ `surprise` chuyển động). Kiến ăn vào sẽ tăng Reserve/Máu.
2. `/dev/shm/citta_pheromone.bin`: Chứa Mùi Đồng Loại (Sinh ra từ bước chân của kiến). Kiến dùng để bâu lại với nhau, nhưng không ăn được.

Và trong `cakkhu_stub.c`, hàm `read_effective_ojas` sẽ tính phương trình Lực Hấp Dẫn bao gồm 2 biến độc lập, ví dụ: 
`Lực hút = (Ojas * Trọng lượng Mồi) + (Pheromone * Trọng lượng Đàn)`.

*(Tài liệu này đóng vai trò Bản cáo trạng và Kế hoạch Phân tách. Đang chờ người dùng kiểm duyệt để tiến hành đập đi xây lại mạch máu Cakkhu).*

## 4. Kế Hoạch Thực Thi (Sandbox RAW DIFF) — PHIÊN BẢN 2 (VÁ 5 LỖ HỔNG)

> **5 lỗ hổng đã vá:**
> 1. THIẾU file header `cakkhu_nadi.h` → Đã bổ sung (File #1)
> 2. THIẾU reset mảng Ojas trong `cakkhu_nadi.c` dòng 137 → Đã bổ sung
> 3. SAI tên biến: dùng `cakkhu_pheromone` nhưng thực tế là `g_shared_map` → Đã sửa
> 4. Vi phạm A33 (dùng `if` trong retry) → Dùng `[BYPASS_BRANCH]` đúng chuẩn I/O Guard
> 5. Tràn số: Ojas bị nhân x16 thay vì x4 → Sửa công thức trộn trước khi vào `eff_ojas`

Dưới đây là chi tiết mã nguồn cho **7 file** sẽ bị mổ xẻ để tách biệt 2 luồng máu độc lập: Thức ăn thật (`citta_ojas.bin`) và Mùi Pheromone (`citta_pheromone.bin`).

### 1. `bardo/bardo_shm.h`
Định nghĩa đường dẫn SHM mới.
```diff
--- bardo/bardo_shm.h
+++ bardo/bardo_shm.h
@@ -20,6 +20,7 @@
 
 // Path to the Memory Mapped file shared with Bardo Gateway
 #define SHM_PHERO    "/dev/shm/citta_pheromone.bin"
+#define SHM_OJAS     "/dev/shm/citta_ojas.bin"
```

### 2. `kaya/indriya/cakkhu_bardo.c`
Tạo và mmap thêm file Ojas để chia sẻ với UI.
```diff
--- kaya/indriya/cakkhu_bardo.c
+++ kaya/indriya/cakkhu_bardo.c
@@ -171,7 +171,11 @@
     int mmap_fd = zen_abi_open("/dev/shm/citta_pheromone.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
+    int ojas_fd = zen_abi_open("/dev/shm/citta_ojas.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
     #define CAKKHU_MAP_W 416
     #define CAKKHU_MAP_H 416
     zen_abi_ftruncate(mmap_fd, CAKKHU_MAP_W * CAKKHU_MAP_H); // Cap kich thuoc chinh xac cho file
+    zen_abi_ftruncate(ojas_fd, CAKKHU_MAP_W * CAKKHU_MAP_H);
     uint8_t* shared_map = (uint8_t*)zen_abi_mmap(0, CAKKHU_MAP_W * CAKKHU_MAP_H, ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, mmap_fd, 0);
+    uint8_t* shared_ojas_map = (uint8_t*)zen_abi_mmap(0, CAKKHU_MAP_W * CAKKHU_MAP_H, ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, ojas_fd, 0);
@@ -189,2 +193,2 @@
-        citta_phototropism_sense(vision_buffer, 416, 416, &ojas_x, &ojas_y, shared_map);
+        citta_phototropism_sense(vision_buffer, 416, 416, &ojas_x, &ojas_y, shared_map, shared_ojas_map);
```

### 3. `kaya/indriya/cakkhu_nadi.h`
Cập nhật Header File.
```diff
--- kaya/indriya/cakkhu_nadi.h
+++ kaya/indriya/cakkhu_nadi.h
@@ -27,3 +27,3 @@
-void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h, uint8_t *out_map);
-void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, uint8_t *out_map_native);
+void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h, uint8_t *out_phero_map, uint8_t *out_ojas_map);
+void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, uint8_t *out_phero_map, uint8_t *out_ojas_map);
```

### 4. `kaya/indriya/cakkhu_nadi.c`
Tách đôi thuật toán bốc hơi, dội Thức ăn và Mùi vào 2 mảng riêng biệt. Thêm khởi tạo mảng Ojas.
```diff
--- kaya/indriya/cakkhu_nadi.c
+++ kaya/indriya/cakkhu_nadi.c
@@ -135,4 +135,4 @@
-void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h, uint8_t *out_map) {
-    for(int i=0; i<w*h; i++) out_map[i] = 0;
+void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h, uint8_t *out_phero_map, uint8_t *out_ojas_map) {
+    for(int i=0; i<w*h; i++) { out_phero_map[i] = 0; out_ojas_map[i] = 0; }
@@ -165,6 +165,8 @@
             int32_t pheromone_b = vision_buffer[idx+2];
             
-            // [CHOKEPOINT BỐC HƠI] Đưa Ojas/Pheromone cũ giảm dần về 0 (nhân với 245/256 ~ giảm 4% mỗi frame)
-            int32_t decayed_map = ((int32_t)out_map[out_idx] * 245) >> 8;
-            int32_t current = decayed_map + temporal_ojas + pheromone_b;
-            
-            out_map[out_idx] = (uint8_t)citta_clamp(current, 0, 255); // A33: Không rẽ nhánh
+            // Tách biệt bốc hơi cho 2 mảng riêng biệt
+            int32_t decayed_ojas = ((int32_t)out_ojas_map[out_idx] * 245) >> 8;
+            int32_t decayed_phero = ((int32_t)out_phero_map[out_idx] * 245) >> 8;
+            
+            out_ojas_map[out_idx] = (uint8_t)citta_clamp(decayed_ojas + temporal_ojas, 0, 255);
+            out_phero_map[out_idx] = (uint8_t)citta_clamp(decayed_phero + pheromone_b, 0, 255);
@@ -183,3 +185,3 @@
-void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, uint8_t *out_map_native) {
+void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, uint8_t *out_phero_map, uint8_t *out_ojas_map) {
@@ -189,3 +191,3 @@
     // Luôn gọi — caller BẮT BUỘC truyền buffer hợp lệ. Không rẽ nhánh.
-    citta_extract_pheromone_map_native(vision_buffer, w, h, out_map_native);
+    citta_extract_pheromone_map_native(vision_buffer, w, h, out_phero_map, out_ojas_map);
```

### 5. `kaya/indriya/cakkhu_stub.c`
Bầy kiến ngửi cả 2 mùi và trộn lại. Sửa lỗi tên biến `g_shared_map`, vá công thức tràn số và thêm retry (A33 branchless bypass).
```diff
--- kaya/indriya/cakkhu_stub.c
+++ kaya/indriya/cakkhu_stub.c
@@ -11,2 +11,3 @@
 static zen_u8 *g_shared_map = (zen_u8 *)-1;
+static zen_u8 *g_ojas_map = (zen_u8 *)-1;
 static int g_mmap_retry_counter = 0;
@@ -51,2 +52,3 @@
   int pfd = zen_abi_open("/dev/shm/citta_pheromone.bin", ZEN_O_RDONLY, 0);
+  int ofd = zen_abi_open("/dev/shm/citta_ojas.bin", ZEN_O_RDONLY, 0);
@@ -54,3 +56,5 @@
   g_shared_map =
       (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
                              ZEN_PROT_READ, ZEN_MAP_SHARED, fd_use, 0);
+  g_ojas_map = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
+                             ZEN_PROT_READ, ZEN_MAP_SHARED, ofd > 0 ? ofd : fd_use, 0);
@@ -229,5 +234,13 @@
   // Cắt vĩ độ, kinh độ
-  long cond1 = (long)(g_shared_map == (zen_u8 *)-1);
-  long cond2 = (long)(g_shared_map == (zen_u8 *)0);
-  long valid = -((1 - cond1) & (1 - cond2));
-  static zen_u8 dummy = 0;
-  zen_u8 *ptr = (zen_u8 *)(((long)(g_shared_map + map_idx) & valid) |
-                           ((long)&dummy & ~valid));
-  int raw_ojas = *ptr;
+  long valid_p = -(((long)g_shared_map != -1) & ((long)g_shared_map != 0));
+  long valid_o = -(((long)g_ojas_map != -1) & ((long)g_ojas_map != 0));
+  static zen_u8 dummy = 0;
+  zen_u8 *ptr_p = (zen_u8 *)(((long)(g_shared_map + map_idx) & valid_p) | ((long)&dummy & ~valid_p));
+  zen_u8 *ptr_o = (zen_u8 *)(((long)(g_ojas_map + map_idx) & valid_o) | ((long)&dummy & ~valid_o));
+  int val_phero = *ptr_p;
+  int val_ojas = *ptr_o;
+  // Trọng số: Thức ăn x3 + Mùi x1. Max = 255*3 + 255 = 1020.
+  // Hàm eff_ojas phía sau tự động điều chỉnh nên không lo tràn kiểu int.
+  int raw_ojas = (val_ojas * 3) + val_phero;
@@ -262,4 +275,10 @@
       zen_abi_close(retry_fd_raw);
       // Chỉ cập nhật g_shared_map nếu mmap thành công
       long new_valid = -((long)new_map > 0);
       g_shared_map = (zen_u8 *)(((long)new_map & new_valid) |
                                 ((long)g_shared_map & ~new_valid));
     }
+    int retry_ofd = zen_abi_open("/dev/shm/citta_ojas.bin", ZEN_O_RDONLY, 0);
+    if (retry_ofd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
+      zen_u8 *new_ojas = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H, ZEN_PROT_READ, ZEN_MAP_SHARED, retry_ofd, 0);
+      zen_abi_close(retry_ofd);
+      long ojas_valid = -((long)new_ojas > 0);
+      g_ojas_map = (zen_u8 *)(((long)new_ojas & ojas_valid) | ((long)g_ojas_map & ~ojas_valid));
+    }
```

### 6. `bardo/camera_gateway.py`
HIển thị Pheromone thành màu Blue, Ojas thành màu Green.
```diff
--- bardo/camera_gateway.py
+++ bardo/camera_gateway.py
@@ -406,12 +406,19 @@
         pheromone_path = /dev/shm/citta_pheromone.bin
+        ojas_path = /dev/shm/citta_ojas.bin
         if os.path.exists(pheromone_path):
             with open(pheromone_path, rb) as f:
                 map_bytes = f.read(PHEROMONE_SIZE)
                 if len(map_bytes) == PHEROMONE_SIZE:
                     ph_array = np.frombuffer(map_bytes, dtype=np.uint8).reshape((MAP_H, MAP_W))
-                    ph_resized = cv2.resize(ph_array, (HUD_W, HUD_H), interpolation=cv2.INTER_NEAREST)
-                    
-                    # [SANDBOX FIX] CHIẾM DỤNG MÀN HÌNH CHỈ ĐỂ HIỆN THỨC ĂN (Ojas)
-                    # Tắt tối nền thật (chia 4) để làm nổi bật thức ăn
-                    frame[:, :, 0] = frame[:, :, 0] >> 2 # Kênh Blue tối đi
-                    frame[:, :, 2] = frame[:, :, 2] >> 2 # Kênh Red tối đi
-                    # Dùng nguyên 100% cường độ Ojas đập vào kênh Green, nếu Ojas = 0 thì giữ nền mờ
-                    frame[:, :, 1] = np.clip((frame[:, :, 1] >> 2).astype(np.int16) + ph_resized, 0, 255).astype(np.uint8)
+                    ph_ant_resized = cv2.resize(ph_array, (HUD_W, HUD_H), interpolation=cv2.INTER_NEAREST)
+                    frame[:, :, 0] = np.clip((frame[:, :, 0] >> 2).astype(np.int16) + ph_ant_resized, 0, 255).astype(np.uint8) # Mùi kiến -> BLUE
+
+        if os.path.exists(ojas_path):
+            with open(ojas_path, rb) as f:
+                ojas_bytes = f.read(PHEROMONE_SIZE)
+                if len(ojas_bytes) == PHEROMONE_SIZE:
+                    ojas_array = np.frombuffer(ojas_bytes, dtype=np.uint8).reshape((MAP_H, MAP_W))
+                    ojas_resized = cv2.resize(ojas_array, (HUD_W, HUD_H), interpolation=cv2.INTER_NEAREST)
+                    frame[:, :, 2] = frame[:, :, 2] >> 2 # Kênh Red tối đi
+                    frame[:, :, 1] = np.clip((frame[:, :, 1] >> 2).astype(np.int16) + ojas_resized, 0, 255).astype(np.uint8) # Thức ăn thuần -> GREEN
```

### 7. `naraka/ditthogha.py`
Audit Gate: Bắt buộc mở đủ 2 file Shared Memory, thiếu 1 trong 2 là báo Hoại Tử.
```diff
--- naraka/ditthogha.py
+++ naraka/ditthogha.py
@@ -380,3 +380,5 @@
         if "citta_pheromone.bin" not in bardo:
             v.append(Violation(self.gate_id, "HOẠI TỬ", "kaya/indriya/cakkhu_bardo.c", 0, "Cửa Ngõ chưa mở mảng Pheromone (citta_pheromone.bin) qua mmap!"))
+        if "citta_ojas.bin" not in bardo:
+            v.append(Violation(self.gate_id, "HOẠI TỬ", "kaya/indriya/cakkhu_bardo.c", 0, "Cửa Ngõ chưa mở mảng Ojas (citta_ojas.bin) qua mmap!"))
```

