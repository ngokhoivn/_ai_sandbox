# SANDBOX H31 — Habituation Relocation (Nhờn Thuốc Chuyển Nhà)
> **Ngày:** 30/04/2026 | **Trạng thái:** ✅ ĐÃ MERGE (02:52)
> **Axiom:** Anti-Semantic Gate, INV-MAYA-EC (Efference Copy)
> **Registry:** #31 (Habituation Decay)
> **Cross-ref:** G9 (đã xóa shadow_ojas), S7 §6.2

---

## 1. Mổ xẻ thiết kế: Bản chất của Habituation

Habituation (nhờn thuốc) là việc giảm phản ứng với kích thích lặp lại.
Nếu Rắn Mắt gặp một cái viền cực sáng (Sobel) nhưng ảnh **TĨNH** (không cử động), nó sẽ bò đến và đứng im ở đó mãi mãi (vì Ojas cực cao, Reserve đầy đủ).
Điều này trái với triết lý "Ma sát sinh ra sự sống".

Nếu ta đem Habituation áp dụng vào tầng Maya (Pheromone Map):
```python
# Điểm ảnh không đổi = similarity cao
similarity = 255 - absdiff(curr_frame, prev_frame)
attenuation = similarity >> 3
curr_ojas = curr_ojas - attenuation
```
Đây chính xác là thuật toán **Temporal Sobel (Phát hiện viền chuyển động)!**
- Viền sáng tĩnh → nhờn thuốc → Ojas cạn → Rắn bò đi tìm mồi khác.
- Chớp mắt / Nháy môi → thay đổi đột ngột → Ojas bùng nổ → Rắn lao tới.

**Kết luận:** Habituation KHÔNG thừa. Nó biến Citta từ kẻ ăn xác chết (viền tĩnh) thành Kẻ săn mồi (bắt chuyển động).

## 2. Vị trí đặt mã

Vì `cakkhu_eye` (C program) đang lo việc tính toán Ojas, còn `camera_gateway.py` lo gọi `cakkhu_eye`. Nếu ta can thiệp vào `camera_gateway.py`:
`cv2.absdiff(curr_sobel, prev_sobel)` là cách nhanh nhất bằng Numpy. Nhưng wait, `cakkhu_eye` hiện tại đang làm nhiệm vụ gì?
Hiện tại, Pheromone Map không do `cakkhu_eye` sinh ra, mà do `camera_gateway.py` ghi vào SHM (`/dev/shm/zen_pheromone_map`).
Vì vậy, Habituation bằng Numpy tại Python là cực kỳ tối ưu và đúng chuẩn kiến trúc.

## 3. RAW DIFF — `bardo/camera_gateway.py`

> ⚠️ **ĐỐI CHIẾU FIX:** Sandbox cũ viết class `BardoGateway` — code thật **KHÔNG CÓ CLASS** (hàm `main()` thẳng).
> `absdiff` và `last_frame_gray` ĐÃ CÓ SẴN (dòng 204-209) nhưng tính trên `gray` — chỉ để render, không ảnh hưởng pheromone.

### 🔴 LỖ HỔNG: Race Condition SHM

Nếu Python đọc→sửa→ghi lại `/dev/shm/citta_pheromone.bin` trong khi `cakkhu_eye` đang ghi → dữ liệu rách.

**Giải pháp:** Trừ habituation **TRƯỚC KHI** gửi frame vào `cakkhu_eye`. Python suy hao frame gray → `cakkhu_eye` tính Sobel trên frame đã suy hao → Pheromone map tự chứa temporal edge. Không cần ghi lại SHM.

### RAW DIFF (Phương án cuối — Không race condition):

```diff
 # camera_gateway.py — Dòng 195-201
         resized = cv2.resize(frame, (416, 416))
-        rgb = cv2.cvtColor(resized, cv2.COLOR_BGR2RGB)
-        rgb_int32 = rgb.astype(np.int32)
-
-        if eye_process and eye_process.poll() is None:
-            eye_process.stdin.write(rgb_int32.tobytes())
-            eye_process.stdin.flush()
-
-        gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)
-        if last_frame_gray is not None:
-            diff = cv2.absdiff(gray, last_frame_gray)
-            diff_sum = int(np.sum(diff))
-            pass  # [G9] Ojas STDIN đã bị xóa
-                    
-        last_frame_gray = gray
+        gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)
+
+        # [H31] Habituation: Trừ viền tĩnh TRƯỚC khi gửi vào cakkhu_eye
+        # Viền không đổi (tĩnh) → similarity cao → attenuation cao → gray giảm
+        # Viền mới (chớp mắt/cử động) → similarity thấp → giữ nguyên
+        if last_frame_gray is not None:
+            diff = cv2.absdiff(gray, last_frame_gray)
+            similarity = np.subtract(np.uint8(255), diff, dtype=np.uint16).astype(np.uint8)
+            attenuation = similarity >> 3  # HABITUATION_SHIFT = 3 (rupa_mandala.hpp:73)
+            gray = cv2.subtract(gray, attenuation)
+
+        last_frame_gray = gray.copy()
+
+        # Rebuild RGB từ gray đã suy hao (cakkhu_eye chỉ cần Sobel = grayscale)
+        rgb_hab = cv2.merge([gray, gray, gray])
+        rgb = cv2.cvtColor(rgb_hab, cv2.COLOR_BGR2RGB)
+        rgb_int32 = rgb.astype(np.int32)
+
+        if eye_process and eye_process.poll() is None:
+            eye_process.stdin.write(rgb_int32.tobytes())
+            eye_process.stdin.flush()
```

## 4. Đánh giá lỗ hổng

| Tiêu chí | Trạng thái |
|---|---|
| Anti-Semantic Gate | ✅ Chỉ thao tác ma trận pixel |
| Stateless Gate (Indriya) | ✅ State lưu ở Maya (Python), không ở Indriya (C) |
| `HABITUATION_SHIFT = 3` | ✅ Đã có `rupa_mandala.hpp:73` |
| Race Condition | ✅ KHÔNG CÓ — suy hao trước khi gửi, không ghi lại SHM |
| Backward compatible | ✅ `last_frame_gray = None` → bỏ qua frame đầu |
| Mất màu RGB | 🟡 HUD render sẽ mất màu vì frame = gray. **Cần giữ `resized` gốc cho HUD** |

### 🟡 LỖ HỔNG PHỤ: Mất màu HUD

Phần render HUD (dòng 211+) dùng `frame` gốc (có màu). Nếu ta sửa `rgb` thành grayscale, HUD sẽ mất màu.

**Fix:** Giữ nguyên `resized` (RGB gốc) cho HUD. Chỉ gửi `gray_hab` vào `cakkhu_eye`. Code hiện tại đã đúng vì `frame` (dùng cho HUD) không bị sửa — chỉ `rgb_int32` (gửi cho eye) bị sửa.

