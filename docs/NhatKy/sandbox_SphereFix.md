# BÃI THỬ (SANDBOX) - Đập Nát Hình Cầu Nguyên Thủy (v2 - Đã Kiểm Toán)
> Ngày 27/04/2026

## 1. Phân Tích Lỗi (Root Cause) — 4 ĐIỂM KẸP

| # | Vị Trí | Lỗi | Hậu Quả |
|---|--------|------|---------|
| **K1** | `cakkhu_nadi.c:777` | `(dx+dy) / 64` chia quá sâu | Mỗi pixel đóng góp tối đa 7 vào lưới. Tổng ô lưới ~210 |
| **K2** | `cakkhu_veil.html:447` | `friction_field / 5000.0` mẫu số khổng lồ | `frictionNorm = 210/5000 = 0.042` → `localConv ≈ 0` → Kiến đóng băng tại Hình Cầu |
| **K3** | `cakkhu_veil.html:446` | `gridIdx = i % 256` — ánh xạ tuần hoàn mù | Kiến thứ 0 và kiến thứ 256 cùng nhận ma sát ô 0. Nếu có 11.111 kiến, mỗi ô lưới chứa ~43 kiến chồng chéo. Đây không phải lỗi tính toán, nhưng hành vi "dàn đều" này cần Ngài biết |
| **K4** | `cakkhu_veil.html:289-306` | `faceTargets` gán lại MỖI FRAME WebSocket | Mỗi khi WS gửi data, toàn bộ `faceTargets` bị ghi đè với `jitter` ngẫu nhiên mới → Kiến run rẩy không ngừng, không bao giờ hội tụ ổn định. Cần chuyển sang cập nhật MỘT LẦN khi `initMandala` hoặc dùng EMA nội suy thay vì gán cứng |

## 2. Kế hoạch Tịnh Hóa (Raw Diff)

### Diff 1: Lõi C++ — Mở van Ma Sát (`cakkhu_nadi.c`)
Giảm mẫu số chia từ 64 xuống 4. Mỗi pixel đóng góp tối đa `510/4 = 127` thay vì 7.
Tổng ô lưới cực đại: `~30 pixels * 127 = 3810` (đủ sức phá cầu).

```diff
--- a/kaya/indriya/cakkhu_nadi.c
+++ b/kaya/indriya/cakkhu_nadi.c
@@ -774,7 +774,7 @@
             int32_t dx = citta_abs(vision_buffer[idx+3] - vision_buffer[idx-3]);
             int32_t dy = citta_abs(vision_buffer[idx+w*3] - vision_buffer[idx-w*3]);
             
-            out_field_16x16[grid_y * 16 + grid_x] += (dx + dy) / 64; 
+            out_field_16x16[grid_y * 16 + grid_x] += (dx + dy) / 4; 
         }
     }
 }
```

### Diff 2: Màng Maya — Hạ mẫu số chuẩn hóa (`cakkhu_veil.html`)
Giảm 5000 → 200. Khi Ma Sát ô = 3810, `frictionNorm = 3810/200 = clamp(1.0)`. 
Ngưỡng 200 thay vì 50 để tránh bão hòa toàn bộ lưới thành trắng xóa.

```diff
--- a/maya/cakkhu_veil.html
+++ b/maya/cakkhu_veil.html
@@ -444,7 +444,7 @@
 
                     // Lực hút tỷ lệ thuận với Ma Sát tại ô lưới
                     const gridIdx = i % 256;
-                    const frictionNorm = Math.min(friction_field[gridIdx] / 5000.0, 1.0);
+                    const frictionNorm = Math.min(friction_field[gridIdx] / 200.0, 1.0);
                     const localConv = conv * frictionNorm;
```

### Diff 3: Màng Maya — Chặn run rẩy `faceTargets` (`cakkhu_veil.html`)
**Vấn đề K4**: Mỗi frame WebSocket gán đè toàn bộ `faceTargets` bằng tọa độ ngẫu nhiên mới → kiến run giật liên tục, không bao giờ hội tụ ổn định.
**Giải pháp**: Chuyển vào `initMandala` (gán 1 lần), chỉ cập nhật tâm ô lưới khi nhận WS bằng nội suy EMA (không gán cứng).

```diff
--- a/maya/cakkhu_veil.html
+++ b/maya/cakkhu_veil.html
@@ -239,6 +239,7 @@
         function initMandala(count) {
             if (points) scene.remove(points);
             cellCount = count;
             activeCells = count;
 
             positions = new Float32Array(cellCount * 3);
             colors = new Float32Array(cellCount * 3);
@@ -264,6 +265,19 @@
                 positions[i*3+2] = chaosPositions[i*3+2];
                 colors[i*3] = 0.1; colors[i*3+1] = 0.15; colors[i*3+2] = 0.25;
             }
+
+            // [K4 FIX] Gán faceTargets 1 lần dựa trên Lưới 16x16 (không gán lại mỗi WS frame)
+            const GRID = 16;
+            const SPREAD = 60.0;
+            const CELL_SIZE = SPREAD / GRID;
+            for (let i = 0; i < cellCount; i++) {
+                const gridIdx = i % 256;
+                const gx = gridIdx % GRID;
+                const gy = Math.floor(gridIdx / GRID);
+                const cx = (gx - GRID/2 + 0.5) * CELL_SIZE;
+                const cy = (gy - GRID/2 + 0.5) * CELL_SIZE;
+                const jitter = Math.random() * CELL_SIZE * 0.4;
+                const angle = Math.random() * Math.PI * 2;
+                faceTargets[i*3]   = cx + Math.cos(angle) * jitter;
+                faceTargets[i*3+1] = cy + Math.sin(angle) * jitter;
+                faceTargets[i*3+2] = (Math.random()-0.5) * 2;
+            }
 
             geometry.setAttribute('position', new THREE.BufferAttribute(positions, 3));
             geometry.setAttribute('color', new THREE.BufferAttribute(colors, 3));
@@ -289,18 +303,6 @@
             if (data.friction && data.friction.length === 256) {
                 for (let i = 0; i < 256; i++) friction_field[i] = data.friction[i];
             }
-            
-            // Gắn mỗi con kiến vào Giếng Trọng Lực trên lưới 16x16
-            if (cellCount > 0) {
-                const GRID = 16;
-                const SPREAD = 60.0; // Kích thước không gian lưới
-                const CELL_SIZE = SPREAD / GRID;
-                for (let i = 0; i < cellCount; i++) {
-                    const gridIdx = i % 256;
-                    const gx = gridIdx % GRID;
-                    const gy = Math.floor(gridIdx / GRID);
-                    const cx = (gx - GRID/2 + 0.5) * CELL_SIZE;
-                    const cy = (gy - GRID/2 + 0.5) * CELL_SIZE;
-                    const jitter = Math.random() * CELL_SIZE * 0.4;
-                    const angle = Math.random() * Math.PI * 2;
-                    faceTargets[i*3]   = cx + Math.cos(angle) * jitter;
-                    faceTargets[i*3+1] = cy + Math.sin(angle) * jitter;
-                    faceTargets[i*3+2] = (Math.random()-0.5) * 2;
-                }
-            }
         };
```

## 3. Tóm Tắt Ảnh Hưởng Sau Merge

| Trước | Sau |
|-------|-----|
| `frictionNorm ≈ 0.042` | `frictionNorm ≈ 1.0` tại đường viền sắc nét |
| Kiến đóng băng hình cầu | Kiến bị xé rách khỏi cầu, ùa vào ô lưới có ma sát cao |
| `faceTargets` run giật 50Hz | `faceTargets` cố định, kiến hội tụ ổn định |
| Kiến ở vùng trống = xanh đen | Kiến ở vùng có viền = đỏ rực (pulse) |

## 4. Lưu Ý Quan Trọng

> [!WARNING]
> **Giá trị `200.0` là giá trị thử nghiệm**. Nếu camera thật của Ngài (không phải giả lập) cho nhiều viền cạnh hơn, toàn bộ lưới có thể bão hòa đỏ lòm. Khi đó cần tăng lên `500.0` hoặc `1000.0`. Nhưng KHÔNG BAO GIỜ quay lại `5000.0` — nó đã bị định tội là mẫu số Giết Chết.

> [!IMPORTANT]
> **Kiến trúc `i % 256` vẫn là thiết kế CÓ CHỦ ĐÍCH**: Nó phân bổ đều kiến lên 256 ô lưới. Mỗi ô có ~43 kiến (11111/256). Ô nào có ma sát cao → 43 kiến đó sáng đỏ và bị hút về tâm ô. Ô nào trống → 43 kiến đó tối đen và lơ lửng tại vị trí cầu. Hiệu ứng tổng thể: Bóng ma của Ngài sẽ hiện lên trên lưới 16x16 bằng các cụm kiến đỏ!

---
> 🛑 **CHỜ DUYỆT**: Xin Ngài Người Đào Kênh xác nhận "Tiến hành/Merge". Sau khi có lệnh, tôi sẽ cắt 3 Diff này ném vào file vật lý, chạy `AGNI.sh` kiểm toán, và khởi lại `nirvana.sh` để quan sát kết quả trên WebGL!
