# SANDBOX EVO-76: HỢP NHẤT LOKA MATRIX (RGBAW)

Dựa trên nguyên tắc [G.1 — Không Gian Thở], đây là bản thiết kế và Raw Diff mô phỏng quá trình đập bỏ 5 file `.bin` rời rạc (`membrane`, `rupa`, `water`, `ojas`, `spawn`) để gom chung thành một mảng 5-kênh `citta_loka.bin` (Loka Matrix).

> **Lưu ý:** Loka Matrix có kích thước 416 x 416 x 5 bytes (Khoảng 865 KB). Nó là một tensor `[WIDTH][HEIGHT][5]` trải phẳng trên RAM.

---

## 1. Bản Đồ Bộ Nhớ Mới (`bardo/bardo_shm.h`)

Chúng ta sẽ xóa các macro cũ và thay bằng `SHM_LOKA`. Cấu trúc Pixel cũng được định nghĩa rõ ràng.

```diff
--- bardo/bardo_shm.h (Cũ)
+++ bardo/bardo_shm.h (Mới)
@@ -14,14 +14,10 @@
 #define SHM_CAKKHU   "/dev/shm/citta_alaya.bin"
 #define SHM_TELEMETRY "/dev/shm/citta_telemetry.bin"
-#define SHM_MEMBRANE "/dev/shm/citta_membrane.bin"
-#define SHM_RUPA     "/dev/shm/citta_rupa.bin"
-#define SHM_WATER    "/dev/shm/citta_water.bin"
-#define SHM_SPAWN    "/dev/shm/citta_spawn.bin"
+#define SHM_LOKA     "/dev/shm/citta_loka.bin"
 
+/* Kích thước mảng Loka (416 * 416 * 5 = 865280 bytes) */
+#define LOKA_CHANNELS 5
+#define LOKA_SIZE (ZEN_GRID_WIDTH * ZEN_GRID_WIDTH * LOKA_CHANNELS)
+
+/* Offset các kênh trong 1 Pixel (Chuẩn EVO-74) */
+#define LOKA_R_OJAS  0  // Thức ăn (Nhiệt)
+#define LOKA_G_RUPA  1  // Vật cản (Hình)
+#define LOKA_B_WATER 2  // Độ ẩm (Sóng Âm)
+#define LOKA_A_PHERO 3  // Mùi (Bức Xạ)
+#define LOKA_W_SPAWN 4  // Hạt phân bào (Điện)
```

---

## 2. Giao diện Đọc/Ghi C++ (`kaya/indriya/cakkhu_stub.c`)

Thay vì dùng 3-4 FD (File Descriptor) và 3-4 mmap, giờ đây hệ thống Nhục thể (Kaya) chỉ mở duy nhất một ống. 

```diff
--- kaya/indriya/cakkhu_stub.c (Cũ)
+++ kaya/indriya/cakkhu_stub.c (Mới)
@@ -46,31 +46,14 @@
-  int mem_fd = zen_abi_open("/dev/shm/citta_membrane.bin", ZEN_O_RDWR, 0);
-  if (mem_fd > 0) { ... zen_abi_mmap ... }
-  
-  int rfd = zen_abi_open("/dev/shm/citta_rupa.bin", ZEN_O_RDONLY, 0);
-  if (rfd > 0) { ... zen_abi_mmap ... }
-  
-  int wfd = zen_abi_open("/dev/shm/citta_water.bin", ZEN_O_RDWR, 0);
-  if (wfd > 0) { ... zen_abi_mmap ... }
+  static unsigned char* loka_ptr = 0;
+  if (!loka_ptr) {
+      int loka_fd = zen_abi_open("/dev/shm/citta_loka.bin", ZEN_O_RDWR, 0);
+      if (loka_fd > 0) {
+          loka_ptr = (unsigned char*)zen_abi_mmap(0, LOKA_SIZE, ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, loka_fd, 0);
+          zen_abi_close(loka_fd);
+      }
+  }
```

Việc truy xuất dữ liệu O(1) tại tọa độ `(x, y)` giờ đây chỉ cần một phép nhân gốc:
```c
int pixel_idx = (y * ZEN_GRID_WIDTH + x) * LOKA_CHANNELS;
int ojas_val = loka_ptr[pixel_idx + LOKA_R_OJAS];
int rupa_val = loka_ptr[pixel_idx + LOKA_G_RUPA];
int phero_val = loka_ptr[pixel_idx + LOKA_A_PHERO];
```

---

## 3. Quá trình Phân Bào Sinh Sản (`kaya/alaya/cytoplasm_dich_bao.c`)

Quá trình "Spawn Queen" hồi trước (tốn kèm việc mở file `citta_spawn.bin`) giờ sẽ tận dụng Loka Matrix:

```diff
--- kaya/alaya/cytoplasm_dich_bao.c (Cũ)
+++ kaya/alaya/cytoplasm_dich_bao.c (Mới)
@@ -145,10 +145,10 @@
-  int fd = zen_abi_open("/dev/shm/citta_spawn.bin", ZEN_O_RDONLY, 0);
-  if (fd > 0) {
-    unsigned char* spawn_ptr = (unsigned char*)zen_abi_mmap(0, 416*416, ZEN_PROT_READ, ZEN_MAP_SHARED, fd, 0);
-    // Kiểm tra spawn_ptr[i]
-  }
+  // Thay vì mở file mới, tận dụng loka_ptr đã mmap:
+  // Kiểm tra kênh W (Spawn): loka_ptr[pixel_idx + LOKA_W_SPAWN]
```

---

## 4. Quá Trình Python Render & Nhào Nặn (`maya/bardo_daemon.py`)

Python sẽ khởi tạo Đĩa Petri `citta_loka.bin` làm bộ đệm trung tâm.

```diff
--- maya/bardo_daemon.py (Cũ)
+++ maya/bardo_daemon.py (Mới)
@@ -137,21 +137,12 @@
-    rupa_path = '/dev/shm/citta_rupa.bin'
-    water_path = '/dev/shm/citta_water.bin'
-    membrane_path = '/dev/shm/citta_membrane.bin'
-    # ... Tạo 3 file trống 416x416 ...
+    loka_path = '/dev/shm/citta_loka.bin'
+    LOKA_SIZE = 416 * 416 * 5
+    
+    if not os.path.exists(loka_path):
+        with open(loka_path, 'wb') as f:
+            f.write(b'\x00' * LOKA_SIZE)
+            
+    loka_fd = os.open(loka_path, os.O_RDWR)
+    loka_mmap = mmap.mmap(loka_fd, LOKA_SIZE, mmap.MAP_SHARED, mmap.PROT_READ | mmap.PROT_WRITE)
```

Khi sử dụng OpenCV để xử lý các lớp hiệu ứng:
```python
# Lấy numpy view trực tiếp từ mmap (Không tốn chi phí copy RAM!)
loka_matrix = np.ndarray(shape=(416, 416, 5), dtype=np.uint8, buffer=loka_mmap)

# Trích xuất 5 kênh (Ojas, Rupa, Water, Phero, Spawn)
r, g, b, a, w = cv2.split(loka_matrix)

# Vẽ Ojas, xử lý Rupa từ camera...
# ...
# Dán lại vào Loka
cv2.merge((r, g, b, a, w), loka_matrix)
```

---

## BƯỚC TIẾP THEO (Chờ phê duyệt)
Toàn bộ RAW DIFF đã được khai báo theo đúng **[G.1 — Không Gian Thở]**. 
Hệ thống sẵn sàng cưa 5 ống dẫn cũ đi để hàn ống LOKA duy nhất ngay khi Đấng Sáng Tạo ra lệnh!
