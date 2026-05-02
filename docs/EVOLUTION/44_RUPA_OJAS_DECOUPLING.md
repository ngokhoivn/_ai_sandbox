# 44_RUPA_OJAS_DECOUPLING (EVO-44)
> **Tuyên ngôn về sự Phân tách Vật lý và Dinh dưỡng (Decoupling Rupa and Ojas)**
> *Ngày ban hành: 02/05/2026*

## I. Lỗi Kiến Trúc (The Attack Vector)
Trước EVO-44, hệ thống thiếu một **SSOT (Single Source of Truth)** để quy định rõ ranh giới giữa các màng (maps) không gian. Sự nhập nhằng này tạo ra một "lỗ hổng kiến trúc" (Attack Vector):
- `Ojas` (Thức ăn/Màu xanh) bị ép phải gánh thêm vai trò của `Rupa` (Mặt đất/Thể vật lý).
- Vì `Ojas = 0` được dùng để kích hoạt Bản năng Chăn thả (Grazing/Vết trắng), các vùng da phẳng trên khuôn mặt (Ojas = 0) bị hiểu nhầm là "Khoảng không vũ trụ" (Void).
- Để lấp liếm, AI đã "Hack" bằng cách bơm `Ojas = 1` vào các lỗ hổng. Đây là sự vi phạm nghiêm trọng Đạo đức Kiến trúc (Axiom 1: No Delusion).

## II. Nguyên Lý Tách Dính (The SSOT)
Kể từ EVO-44, không gian vật lý của Soulbound được chia làm 4 Màng (Maps) ĐỘC LẬP TƯƠNG ĐỐI, không được phép gộp chung, không được phép dùng màng này để hack màng kia:

| Tên Màng (Map) | File Vật Lý | Định nghĩa Toán học | Phản xạ Tương ứng | Màu sắc HUD |
|---|---|---|---|---|
| **Pheromone** | `citta_pheromone.bin` | Vết tích của đồng loại. Bay hơi nhanh. | Sinh sản (Mitosis), Thu hút. | MÀU XANH LAM (Blue) |
| **Ojas** | `citta_ojas.bin` | Khối lượng dinh dưỡng. Tính bằng Parabol Gradient/Độ cong viền. | Thu hút quang hướng, Nạp năng lượng. | MÀU XANH LÁ (Green) |
| **Grazing** | `citta_grazing.bin` | Vết xua đuổi. Sinh ra do áp lực mật độ. | Né tránh (Ngộ độc). | MÀU TRẮNG (White) |
| **Rupa (MỚI)** | `citta_rupa.bin` | Không gian an toàn (Safe Ground). Đại diện cho thực thể vật lý (Khuôn mặt). | **Khóa an toàn:** Ngăn chặn việc xả Grazing. | *(Không vẽ / Vô hình)* |

## III. Tiên đề Tách Dính Không Gian (Axiom 52: Spatial Decoupling Invariant)
 > **"Kiến chỉ xả độc khi chân chạm vào Hư Không."**

1. **`Rupa > 0`**: Đất an toàn. Con kiến đang đứng trên một thực thể (khuôn mặt). Bất kể `Ojas` có bằng `0` (vùng da phẳng) hay `Ojas > 0` (đường viền), cờ `is_empty_ground` phải bằng `0`. Kiến KHÔNG xả độc.
2. **`Rupa == 0`**: Hư Không (Void). Con kiến đã lọt ra ngoài khuôn mặt. Cờ `is_empty_ground` bằng `1`. Bản năng sinh tồn bắt buộc kiến xả `Grazing` (Màu trắng) để ngăn đồng loại bước vào Hư Không.

## IV. Thực thi Vật lý (C++)
`cakkhu_eye` sẽ xuất màng `Rupa` (từ YOLO Boost) ra `/dev/shm/citta_rupa.bin`.
Não `f0` sẽ đọc `Rupa` để quyết định xả độc, hoàn toàn không dính dáng đến `Ojas`.
```c
// File: kaya/indriya/cakkhu_stub.c
int cur_r = *rupa_ptr; // Đọc Rupa (Khung vật lý khuôn mặt)
int is_empty_ground = -(cur_r == 0); // Chỉ xả độc khi THỰC SỰ lọt ra ngoài Không gian
int inc = (GRAZING_INC + (new_density >> 2)) & is_empty_ground;
```

## V. Tịnh Hóa Nợ Kỹ Thuật & Phân Tách Biên Giới I/O
Sau khi giải quyết triệt để lỗ hổng không gian bằng màng Rupa, hệ thống đã tiến hành đợt đại phẫu để thanh trừng toàn bộ nợ kỹ thuật phát sinh từ việc quản lý File Descriptors (`open/mmap`).

1. **Dời Boundary I/O ra khỏi Lõi Toán Học**:
   Hàm `kaya_cakkhu_refresh_io()` bị trục xuất khỏi `samsara_io.hpp` (Lõi toán học của Citta) và chuyển giao cho `citta_vithi.cpp` (Đóng vai trò Orchestrator / Bardo Gateway). Điều này tuân thủ tuyệt đối **Axiom 42 (Absolute Dependency Injection)**.

2. **Tiêu Diệt Nợ Kỹ Thuật [BYPASS_BRANCH]**:
   Toàn bộ các lệnh rẽ nhánh dạng `if (!valid) return;` hoặc `if (fd > 0)` nằm rải rác trong `cakkhu_stub.c` và `cytoplasm_dich_bao.c` đã bị xóa sổ. Lõi Kaya lấy lại sự tịnh khiết (Độ tịnh khiết 100% qua ải `AGNI.sh`).
   - **Dummy Pointer Masking (Kẹp Trỏ Ảo)**: Chặn đứng Segfault mà không cần rẽ nhánh. Nếu màng chưa có sẵn, hệ thống trỏ thẳng vào một biến `static dummy_cell` và ghi giá trị vào cõi hư vô.
   - **O(1) Array Dispatch**: Sử dụng mảng con trỏ hàm (vd: `void (*fns[2])(int) = {noop, actual}; fns[valid & 1]()`) để thực hiện các thao tác đóng mở file mà không cần dùng cấu trúc `if`. Khẳng định uy quyền của **Axiom 33 (Nhất niệm vô phân)**.
