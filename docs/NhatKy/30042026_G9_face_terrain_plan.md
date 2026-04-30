# Triển khai Địa Hình Khuôn Mặt (Face Terrain) và HUD Debug

## User Request
- Tại sao vẫn có 2 cửa sổ: Do gọi `camera_gateway.py` thủ công trong khi `nirvana.sh` đã gọi nó rồi.
- Tại sao Queen không bám khuôn mặt: `cv2.distanceTransform` tạo ra một gradient rất mượt, nhưng thuật toán tính Pheromone trong C++ (`citta_extract_pheromone_map_native`) lại sử dụng bộ lọc Sobel (tính đạo hàm). Gradient mượt có đạo hàm rất nhỏ, dẫn đến Pheromone map tại khuôn mặt gần như bằng 0.
- Cần vẽ debug Mediapipe lên HUD.

## Implementation Plan

1. **Phân tách kênh RGB trong `camera_gateway.py`:**
   - Hiện tại, `rgb_int32` được gộp từ 3 kênh `gray` giống hệt nhau.
   - Thay đổi: 
     - **Kênh R (Đỏ):** Chứa `face_mask` (Địa hình đồi núi từ `distanceTransform`).
     - **Kênh G (Xanh lá):** Chứa `gray_hab` (Hình ảnh đã qua Habituation, dành cho Sobel).
     - **Kênh B (Xanh dương):** Bỏ trống (0).

2. **Cập nhật `cakkhu_nadi.c` (Tầng C++ Core):**
   - Sửa hàm `citta_extract_pheromone_map_native`.
   - Tính Sobel Edge dựa trên Kênh G (`idx + 1`).
   - Lấy Direct Pheromone dựa trên Kênh R (`idx`).
   - Cộng gộp `mag + face_hill` vào `out_map`.
   - Đảm bảo branchless (Axiom 33).

3. **Vẽ Debug Mediapipe trên HUD:**
   - Trong `camera_gateway.py`, sử dụng `mp.solutions.drawing_utils` để vẽ `FACEMESH_TESSELATION` (lưới khuôn mặt) trực tiếp lên `frame`.
   - Lưu `face_results` vào biến để dùng ở bước vẽ HUD.

## Verification
- Biên dịch lại bằng `./AGNI.sh`.
- Chạy lại `./nirvana.sh`.
- Quan sát HUD: Cửa sổ HUD phải hiển thị lưới màu xanh lá của Mediapipe trên khuôn mặt, và các đàn kiến (màu đỏ) sẽ tập trung bò lên các đỉnh núi vô hình đó.
