import cv2
import numpy as np

# Cảm biến Ngột ngạt (Claustrophobia) - [Luật Thép 01/05]
# Thay thế hoàn toàn YOLO. Đo lường sự ngột ngạt dựa trên 2 yếu tố:
# 1. Diện tích bóng đen che khuất camera (Darkness).
# 2. Mật độ viền/vật cản chằng chịt bủa vây (Edge Density / Noise).

def measure_claustrophobia(frame, dark_threshold=50, edge_density_weight=0.3):
    """
    Input: numpy array (H, W, 3) BGR frame.
    Output: int [0, 255] - Chỉ số ngột ngạt (0: Trống trải, 255: Cực kỳ ngột ngạt/Mù lòa).
    """
    if frame is None or frame.size == 0:
        return 255 # Không có tầm nhìn = Tối đa ngột ngạt

    # 1. Chuyển sang Grayscale để đo sáng
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    
    # 2. Tính diện tích Bóng Đen (Darkness Ratio)
    # Vật thể che sát camera thường tạo ra mảng tối lớn.
    dark_pixels = np.sum(gray < dark_threshold)
    total_pixels = gray.size
    dark_ratio = dark_pixels / total_pixels
    
    # 3. Tính mật độ Viền / Vật cản chằng chịt (Edge Density)
    # Quá nhiều vật thể vây quanh (nhiễu trắng) = Ngột ngạt.
    edges = cv2.Canny(gray, 50, 150)
    edge_pixels = np.sum(edges > 0)
    edge_ratio = edge_pixels / total_pixels
    
    # 4. Tính tổng chỉ số Claustrophobia (0.0 -> 1.0)
    # Bóng đen chiếm ưu thế (weight 1.0), Nhiễu viền đóng góp thêm (weight 0.3)
    claustrophobia_score = dark_ratio + (edge_ratio * edge_density_weight)
    
    # 5. Kẹp về [0, 255] và xuất ra 1 byte Ma sát
    claustrophobia_index = int(np.clip(claustrophobia_score * 255, 0, 255))
    
    return claustrophobia_index

if __name__ == "__main__":
    # Test mô phỏng
    # Giả lập màn hình tối thui (tay che camera)
    black_frame = np.zeros((416, 416, 3), dtype=np.uint8)
    print(f"[TEST] Màn hình đen thui -> Claustrophobia: {measure_claustrophobia(black_frame)}")
    
    # Giả lập màn hình trắng (không gian mở)
    white_frame = np.ones((416, 416, 3), dtype=np.uint8) * 255
    print(f"[TEST] Bầu trời quang đãng -> Claustrophobia: {measure_claustrophobia(white_frame)}")
