Kế hoạch Vung Dao sẽ can thiệp vào các tệp vật lý sau:

1. **`kaya/indriya/cakkhu_nadi.c` (Tâm Lõi Tĩnh O(1)):**
   - Viết thêm Lưỡi dao `citta_extract_friction_field_o1` để nén mảng hình học 416x416 thành một Trường Lực 16x16.
   - Hàm `citta_phototropism_sense` sẽ trả về thêm tham số mảng `out_friction_16x16[256]`.
2. **`kaya/indriya/cakkhu_bardo.c` (Cửa Ngõ STDIN/STDOUT):**
   - Mở rộng giao thức Giao Tiếp Câm Lặng (In Log). Thay vì chỉ in ra tọa độ Point, nó sẽ in ra cấu trúc `F=[0, 10, 255...]` chứa trọng lượng của 256 ô Ma Sát.
3. **`bardo/camera_gateway.py` (Mạch Máu UDS):**
   - Thay đổi Regex Parser để hứng toàn bộ mảng `F[...]` từ STDOUT của Lõi C++.
   - Bắn mảng JSON `friction_field` qua kênh WebSocket.
4. **`maya/cakkhu_veil.html` (Màng Lưới WebGL):**
   - Xóa bỏ điểm hút tập trung duy nhất (`PHEROMONE_X, PHEROMONE_Y`).
   - Gắn cố định mỗi con kiến vào một Giếng Trọng Lực (Gravity Well) tương ứng trên lưới 16x16. Lực hút của giếng này tỷ lệ thuận với Mật độ Ma Sát tại ô đó. Các hạt mạn đà la sẽ từ đó phân bố chính xác theo đường viền thực tế của sự vật thu được từ Camera.

### [BẰNG CHỨNG VẬT LÝ VÀ RAW DIFF]
Đã bổ sung `FrictionFieldAuditGate` vào Naraka và hệ thống đã hộc máu (Exit Code 1).
Dưới đây là RAW DIFF đề xuất:

```diff
--- a/kaya/indriya/cakkhu_nadi.h
+++ b/kaya/indriya/cakkhu_nadi.h
@@ -104 +104,3 @@
+// Khối Trường Ma Sát 2D
+void citta_extract_friction_field_o1(int32_t *vision_buffer, int w, int h, int32_t *out_field_16x16);
+void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, int32_t *out_friction_16x16);
```

```diff
--- a/kaya/indriya/cakkhu_nadi.c
+++ b/kaya/indriya/cakkhu_nadi.c
@@ -755,6 +755,38 @@
     }
 }
 
+// Lưỡi dao trích xuất Trường Ma Sát (Friction Field 16x16) O(1)
+void citta_extract_friction_field_o1(int32_t *vision_buffer, int w, int h, int32_t *out_field_16x16) {
+    for(int i = 0; i < 256; i++) out_field_16x16[i] = 0;
+
+    int cell_w = w / 16;
+    int cell_h = h / 16;
+
+    for (int y = 1; y < h - 1; y++) {
+        int raw_grid_y = y / cell_h;
+        int grid_y = raw_grid_y - ((raw_grid_y - 15) & ((raw_grid_y - 15) >> 31)); // min
+
+        for (int x = 1; x < w - 1; x++) {
+            int raw_grid_x = x / cell_w;
+            int grid_x = raw_grid_x - ((raw_grid_x - 15) & ((raw_grid_x - 15) >> 31));
+
+            int idx = (y * w + x) * 3;
+            int32_t dx = citta_abs_flat(vision_buffer[idx+3] - vision_buffer[idx-3]);
+            int32_t dy = citta_abs_flat(vision_buffer[idx+w*3] - vision_buffer[idx-w*3]);
+            
+            out_field_16x16[grid_y * 16 + grid_x] += (dx + dy) / 64; 
+        }
+    }
+}
+
-void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y) {
+void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, int32_t *out_friction_16x16) {
     int32_t hist_x[416];
     int32_t hist_y[416];
     citta_extract_edge_o1(vision_buffer, w, h, hist_x, hist_y);
+    // Luôn gọi — caller BẮT BUỘC truyền buffer hợp lệ. Không rẽ nhánh.
+    citta_extract_friction_field_o1(vision_buffer, w, h, out_friction_16x16);
```

```diff
--- a/kaya/indriya/cakkhu_bardo.c
+++ b/kaya/indriya/cakkhu_bardo.c
@@ -169,7 +169,8 @@
         int32_t ojas_x = 0;
         int32_t ojas_y = 0;
+        int32_t friction_16x16[256];
         
-        citta_phototropism_sense(vision_buffer, 416, 416, &ojas_x, &ojas_y);
+        citta_phototropism_sense(vision_buffer, 416, 416, &ojas_x, &ojas_y, friction_16x16);
         
         unsigned long long t_end = caksu_read_cycles();
         unsigned long long cycles_diff = t_end - t_start;
@@ -183,4 +184,12 @@
         caksu_print_int(cycles_diff);
-        caksu_print_str_len("\n", 1);
+        caksu_print_str_len(" | F=[", 6);
+        for(int i = 0; i < 256; i++) {
+            caksu_print_int(friction_16x16[i]);
+            // [BYPASS_BRANCH] Zero-Branching: in dấu phẩy bằng điều khiển len
+            int not_last = (255 - i) >> 31; // 0 nếu i<255, -1 nếu i==255
+            long comma_len = 1 + not_last; // 1 nếu i<255, 0 nếu i==255
+            caksu_print_str_len(",", comma_len);
+        }
+        caksu_print_str_len("]\n", 2);
```

```diff
--- a/bardo/camera_gateway.py
+++ b/bardo/camera_gateway.py
@@ -19,4 +19,5 @@
 pheromone_x = 0
 pheromone_y = 0
+friction_field = [0] * 256
 
 # Tuyến 1: Lắng nghe Tiếng Ré của Lõi (STDOUT)
 def citta_stdout_reader():
-    global pheromone_x, pheromone_y
+    global pheromone_x, pheromone_y, friction_field
     for line in iter(citta_process.stdout.readline, b''):
         text = line.decode('utf-8', errors='ignore')
         print(text, end='')
         match = re.search(r'X = (\d+), Y = (\d+)', text)
         if match:
             pheromone_x = int(match.group(1))
             pheromone_y = int(match.group(2))
+        f_match = re.search(r'F=\[(.*?)\]', text)
+        if f_match:
+            friction_field = [int(x) for x in f_match.group(1).split(',')]
 
 # Tuyến 2: WebSocket đẩy Pheromone lên WebGL
 async def ws_handler(websocket):
     while True:
-        await websocket.send(json.dumps({'x': pheromone_x, 'y': pheromone_y}))
+        await websocket.send(json.dumps({'x': pheromone_x, 'y': pheromone_y, 'friction': friction_field}))
         await asyncio.sleep(0.02)  # 50Hz
```

```diff
--- a/maya/cakkhu_veil.html
+++ b/maya/cakkhu_veil.html
@@ -220,0 +220,2 @@
+        // ========== TRƯỜNG MA SÁT 16x16 ==========
+        let friction_field = new Float32Array(256);
 
@@ -275,6 +277,11 @@
         ws.onmessage = function(event) {
             const data = JSON.parse(event.data);
             PHEROMONE_X = (data.x - 208) * 0.15;
             PHEROMONE_Y = -(data.y - 208) * 0.15;
-            // Cập nhật lại toàn bộ faceTargets mỗi khi nhận tọa độ mới
-            if (cellCount > 0) {
-                for (let i = 0; i < cellCount; i++) {
-                    const [fx, fy, fz] = getPheromoneTarget();
-                    faceTargets[i*3]   = fx;
-                    faceTargets[i*3+1] = fy;
-                    faceTargets[i*3+2] = fz;
-                }
-            }
+            // Hấp thụ Trường Ma Sát từ Lõi C++
+            if (data.friction && data.friction.length === 256) {
+                for (let i = 0; i < 256; i++) friction_field[i] = data.friction[i];
+            }
+            // Gắn mỗi con kiến vào Giếng Trọng Lực trên lưới 16x16
+            if (cellCount > 0) {
+                const GRID = 16;
+                const SPREAD = 60.0; // Kích thước không gian lưới
+                const CELL_SIZE = SPREAD / GRID;
+                for (let i = 0; i < cellCount; i++) {
+                    const gridIdx = i % 256;
+                    const gx = gridIdx % GRID;
+                    const gy = Math.floor(gridIdx / GRID);
+                    const cx = (gx - GRID/2 + 0.5) * CELL_SIZE;
+                    const cy = (gy - GRID/2 + 0.5) * CELL_SIZE;
+                    const jitter = Math.random() * CELL_SIZE * 0.4;
+                    const angle = Math.random() * Math.PI * 2;
+                    faceTargets[i*3]   = cx + Math.cos(angle) * jitter;
+                    faceTargets[i*3+1] = cy + Math.sin(angle) * jitter;
+                    faceTargets[i*3+2] = (Math.random()-0.5) * 2;
+                }
+            }
         };
 
@@ -419,2 +435,6 @@
                     const conv = convergence;
 
                     for (let i = 0; i < cellCount; i++) {
                         const ix = i*3, iy = i*3+1, iz = i*3+2;
+                        // Lực hút tỷ lệ thuận với Ma Sát tại ô lưới
+                        const gridIdx = i % 256;
+                        const frictionNorm = Math.min(friction_field[gridIdx] / 5000.0, 1.0);
+                        const localConv = conv * frictionNorm;
 
-                        const jScale = 0.35 * (1.0 - conv * 0.95);
+                        const jScale = 0.35 * (1.0 - localConv * 0.95);
 
-                        pos[ix] = cx + (fx - cx) * conv + jx;
-                        pos[iy] = cy + (fy - cy) * conv + jy;
-                        pos[iz] = cz + (fz - cz) * conv;
+                        pos[ix] = cx + (fx - cx) * localConv + jx;
+                        pos[iy] = cy + (fy - cy) * localConv + jy;
+                        pos[iz] = cz + (fz - cz) * localConv;
 
                         // Màu: kiến ở ô Ma Sát cao sáng đỏ, ô trống xanh tối
-                        col[ix] = 0.08 + proximity * 0.9 * pulse;
+                        col[ix] = 0.08 + frictionNorm * 0.9 * pulse;
```