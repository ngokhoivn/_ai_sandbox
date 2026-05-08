# Sandbox A: Kích Nổ Native Vision (V4L2)

## 1. Mục Tiêu
Cắt bỏ cuống rốn cuối cùng với Thế giới Mạng Cấu Trúc (Python/OpenCV) bằng cách chuyển giao quá trình lấy ảnh (Vision Capture) và tạo Loka Mask xuống thuần C/C++ (Bare-Metal). Đứa Trẻ sẽ trực tiếp "nhìn" bằng V4L2.

## 2. Quyết Định Kiến Trúc (Partial Headless)
Máy chém `INV-MAYA-017` hiện đang chém toàn bộ `import cv2` khiến toàn bộ hệ thống tê liệt. Sandbox này sẽ:
- **Nới lỏng Máy Chém:** Chỉ cấm `cv2.VideoCapture` và các hàm phân tích hình ảnh trong ống kính. Chấp nhận cho `bardo_daemon.py` và `hud_renderer.py` dùng `cv2.imshow` để vẽ màn hình theo dõi trạng thái Citta (HUD).
- **Phế Tuất CakkhuVision (Python):** Xóa bỏ hoàn toàn class `CakkhuVision`.
- **Đúc Native Vision C++:** Viết `maya/native_vision.cpp` chạy độc lập, dùng `<linux/videodev2.h>` để lấy dữ liệu YUYV, tính toán cường độ Ojas (Phototropism) bằng phép toán dịch bit, sau đó dội trực tiếp vào `/dev/shm/citta_loka.bin`.

## 3. RAW DIFF (Bãi Thử)

### Tệp: `naraka/avijjogha.py` (Vá Máy Chém)
```diff
-        ("INV-MAYA-017", "HOẠI TỬ", lambda p: p.startswith('maya/') and p.endswith('.py'), re.compile(r'import cv2|from cv2'), "ẢO GIÁC! Python không được phép sử dụng OpenCV (cv2) để xử lý thị giác. Phải chuyển giao quyền năng Nhãn Căn cho C++ Native (SOD/V4L2) ở Bãi Thử A!", None),
+        ("INV-MAYA-017", "HOẠI TỬ", lambda p: p.startswith('maya/') and p.endswith('.py'), re.compile(r'cv2\.VideoCapture'), "ẢO GIÁC! Python cấm dùng OpenCV để đọc Camera. Hãy dùng Native Vision (V4L2) C++ dội vào SHM_LOKA!", None),
```

### Tệp: Khung xương `maya/native_vision.cpp` (Sẽ đúc sau khi Merge)
```cpp
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/videodev2.h>
// Cấm malloc, cấm std::vector.

int main() {
    // 1. Kết nối Màng Nhĩ Vũ Trụ
    int loka_fd = open("/dev/shm/citta_loka.bin", O_RDWR);
    uint8_t* loka_mmap = mmap(NULL, 416 * 416 * 5, PROT_READ | PROT_WRITE, MAP_SHARED, loka_fd, 0);

    // 2. Mở Nhãn Căn V4L2
    int cam_fd = open("/dev/video0", O_RDWR);
    
    // Yêu cầu chuẩn YUYV (Không cần Decode rườm rà)
    struct v4l2_format fmt = {0};
    fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    fmt.fmt.pix.width = 416;
    fmt.fmt.pix.height = 416;
    fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_YUYV;
    ioctl(cam_fd, VIDIOC_S_FMT, &fmt);

    // ... Cấp phát mmap buffer cho v4l2 ...

    // 3. Vòng luân hồi bắt hạt photon
    while (1) {
        // ioctl VIDIOC_DQBUF
        // Quét YUYV (O(1)): Nếu Y > ngưỡng (Sáng), ghi 255 vào Loka Ojas (Kênh 0)
        // ioctl VIDIOC_QBUF
    }
}
```

### Tệp: `maya/bardo_daemon.py`
```diff
-        # Nhãn căn: Nhìn thấy thức ăn
-        ret, raw_frame = vision.fetch_raw_frame()
...
-        # [EVO-76] Đọc Loka Matrix 5 kênh (RGBAW)
+        # Python Daemon không còn lo phần Vision nữa. Native Vision C++ đang dội thẳng vào Loka.
+        # Chỉ đọc Loka để vẽ HUD
```

## 4. Chờ Lệnh (Wait for Merge)
Đã đổ diff vào Sandbox A (Nhật Ký). 
Quá trình này sẽ bao gồm việc code boilerplate của V4L2 khá dài, do C++ phải tự giao tiếp với Linux Kernel để lấy ảnh.

Chờ chỉ thị "Merge" từ Người Đào Kênh để khởi hỏa.
