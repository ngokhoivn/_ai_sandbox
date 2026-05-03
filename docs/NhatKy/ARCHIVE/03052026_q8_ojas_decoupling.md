# TÁCH DÍNH KÊNH OJAS KHỎI CA DIFFUSION (INV-INDRIYA-044)

> **Ngày:** 03/05/2026
> **Bối cảnh:** Máy chém `INV-INDRIYA-044` đã giáng xuống `cakkhu_stub.c:320`. Kênh R (Ojas/Thức ăn) trong Màng Membrane 4 kênh (`citta_membrane.bin`) đang bị thuật toán SWAR Cellular Automata khuếch tán và bốc hơi (Decay) chung với Pheromone. Điều này vi phạm EVO-44 (Ojas là Ground Truth vật lý, không phải mùi hương bốc hơi).

## 1. Bản Thiết Kế (Sandbox Diff)

**Mục tiêu:** Cắt đứt Kênh R (ch0 - Ojas) ra khỏi thuật toán bốc hơi và khuếch tán.

**Giải pháp (O(1)):** 
Trong hàm `citta_membrane_ca_step()` tại `kaya/indriya/cakkhu_stub.c`, thay vì đưa kênh R của `mixed` vào `DECAY_LUT`, chúng ta sẽ lấy trực tiếp `c & 0xFF` (giá trị nguyên bản chưa khuếch tán của Center) để bảo toàn tuyệt đối Ojas từ Camera, giao phó sinh mệnh của Ojas hoàn toàn cho Webcam.

```diff
--- kaya/indriya/cakkhu_stub.c
+++ kaya/indriya/cakkhu_stub.c
@@ -316,9 +316,11 @@
             zen_u32 final_ga = (c_34_ga + ga_in) & 0x00FF00FF;
             
             zen_u32 mixed = final_rb | (final_ga << 8);
-            zen_u8 ch0 = DECAY_LUT[(mixed      ) & 0xFF];
+            
+            // [EVO-44] Bypass kênh R (Ojas) khỏi CA Step. Ojas là Ground Truth, không khuếch tán, không bốc hơi.
+            zen_u8 ch0 = c & 0xFF;  // Lấy nguyên bản từ Center
             zen_u8 ch1 = DECAY_LUT[(mixed >>  8) & 0xFF];
             zen_u8 ch2 = DECAY_LUT[(mixed >> 16) & 0xFF];
             zen_u8 ch3 = DECAY_LUT[(mixed >> 24) & 0xFF];
             
             buffer[idx] = (zen_u32)ch0 | ((zen_u32)ch1 << 8) | ((zen_u32)ch2 << 16) | ((zen_u32)ch3 << 24);
```

## 2. Checklist Chốt Hạ
- [ ] Áp dụng Diff vào `cakkhu_stub.c`
- [ ] Khởi hỏa lại `./AGNI.sh` để kiểm chứng Máy chém `INV-INDRIYA-044` được xoa dịu.
- [ ] Xác nhận Độ Tinh Khiết 100%.

**(Đang chờ Lệnh Merge từ Người Đào Kênh)**
