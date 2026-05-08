# Sandbox B: Kích Nổ Động Cơ Cơ Học (Motor Navigation)

## 1. Mục tiêu
Chuyển đổi ý định trượt dốc (Gradient Navigation) từ trong thuật toán C++ của màng Loka thành Lực Đẩy Vật Lý thực thụ trên Motor.
Kiểm chứng cơ chế Hysteresis: Che camera đi, hệ thống không dừng lại ngay mà vẫn chạy tiếp theo Dư Ảnh Nhiệt còn in trên lưới Mmap.

## 2. Thiết kế (Field-Based Motor Control)
- **Cấm if/else**: Dùng Differential Drive (Tank Drive) thuần toán học O(1).
- **Cấm chuỗi (Zero String)**: Giao tiếp ra UART/STDOUT bằng mã Hex tĩnh.
- **Mixer**: Trộn `v_q4` (Vận tốc) và vector `dx, dy` (Đạo hàm hướng) thành 2 trục `motor_l` và `motor_r`.

## 3. RAW DIFF (Bãi thử)

### Tệp: `kaya/indriya/cakkhu_nav.c`
```diff
@@ -121,6 +121,17 @@
 
   kaya_alaya_update_position(cell_idx, nx, ny, v_q4);
 
+  // [EVO-77 §5] Field-Based Differential Drive Mixer
+  // Biến ý định trượt dốc thành Motor xung O(1).
+  // dy quyết định tiến/lùi (Throttle), dx quyết định rẽ (Yaw).
+  int32_t throttle = (v_q4 * dy) >> 1; // Giảm xóc 50%
+  int32_t yaw = (v_q4 * dx) >> 1;
+  
+  int32_t motor_l = citta_formula_coord_clamp(throttle + yaw, 255);
+  int32_t motor_r = citta_formula_coord_clamp(throttle - yaw, 255);
+  
+  // Bắn ra UART (Không dùng String)
+  kaya_kamma_motor_emit(motor_l, motor_r);
 }
```

### Tệp: `kaya/indriya/cakkhu_bardo.c` (Cổng UART/STDOUT)
```diff
@@ -35,6 +35,16 @@
     (void)state;
 }
 
+// Cổng phát Pheromone Động Cơ ra thế giới vật lý
+void kaya_kamma_motor_emit(int32_t motor_l, int32_t motor_r) {
+    // Frame 4 byte Hex thô: [HEADER] [LEFT] [RIGHT] [CHECKSUM]
+    uint8_t frame[4];
+    frame[0] = 0xAA; // Khởi đầu Lệnh Motor
+    frame[1] = (uint8_t)(motor_l & 0xFF);
+    frame[2] = (uint8_t)(motor_r & 0xFF);
+    frame[3] = frame[0] ^ frame[1] ^ frame[2]; // O(1) Checksum
+    
+    // Bắn thẳng xuống STDOUT để Hardware/ESP32 nhận
+    long ret;
+    __asm__ volatile(
+        "syscall"
+        : "=a" (ret)
+        : "0" (1), "D" (1), "S" (frame), "d" (4)
+        : "rcx", "r11", "memory"
+    );
+}
```

## 4. Kiểm toán (Audit Gate)
- Không có `malloc`/`new`.
- Không có cấu trúc `if`.
- Vi phạm bằng 0.

(Sandbox này chờ duyệt trước khi xả mã vật lý xuống C++)
