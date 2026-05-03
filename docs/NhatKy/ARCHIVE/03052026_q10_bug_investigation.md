# 🐛 BÁO CÁO TRA VẾT: TẠI SAO KIẾN ĐÓNG BĂNG Ở ĐÁY MÀN HÌNH?

> **Ngày:** 03/05/2026
> **Triệu chứng:** Bầy kiến (chấm đỏ) không bám vào khuôn mặt (Ojas) mà tụ tập thành một dải dày đặc và bất động ở nửa dưới màn hình, dính liền với dải màu trắng chết chóc.

Qua việc mổ xẻ mã nguồn lõi tại `kaya/indriya/cakkhu_stub.c`, tôi đã bắt mạch được 3 nguyên nhân cốt tử hợp lực tạo ra thảm họa này. Đây là một ca **sụp đổ hệ sinh thái** kinh điển do nợ kỹ thuật chồng chéo.

---

## 1. Hố Đen Viền Màn Hình (Ghost Gravity - Tác Nhân Cốt Lõi)
Tại hàm `citta_membrane_ca_step()`, vòng lặp Cellular Automata (CA) bỏ qua hoàn toàn các pixel ở biên (do lỗi code chặn viền tránh Index Out Of Bounds):
```c
for (int y = 1; y < CAKKHU_H - 1; y++) {
    for (int x = 1; x < CAKKHU_W - 1; x++) {
        // Chỉ phân rã (Decay) các pixel bên trong
```
- **Hệ quả:** Bất cứ giọt Pheromone (Kênh B) hoặc Mùi Tử Thi (Kênh G) nào rơi vãi ở tọa độ `y = CAKKHU_H - 1` (đáy) đều **KHÔNG BAO GIỜ BỊ PHÂN RÃ**.
- **Tác hại:** Chúng tích lũy thành vô cực theo thời gian, tạo ra vệt màu trắng chết chóc. Vệt tử thi này khuếch tán ngược mùi hôi lên trên, đóng vai trò như một **Siêu Nam Châm Trọng Lực (Ghost Gravity)**. Mọi con kiến đi lang thang khi ngửi thấy mùi này sẽ bị kéo tuột xuống đáy màn hình và mắc kẹt vĩnh viễn ở đó.

## 2. Ojas Bị Triệt Tiêu Phễu Khuếch Tán (EVO-44)
Ở session trước (EVO-44), chúng ta đã gỡ kênh Ojas (Kênh R) ra khỏi CA Decay để bảo toàn Ground Truth. 
- **Hệ quả:** Thức ăn (Khuôn mặt) **KHÔNG CÒN MÙI TỎA RA XUNG QUANH (Radius = 0)**. 
- **Tác hại:** Kiến ở xa hoàn toàn mù lòa trước mặt người. Nếu không vô tình đạp trúng ngay điểm ảnh có Ojas, chúng sẽ không biết mặt người ở đâu. 

## 3. Kiến Lang Thang Bằng Bước Nhảy Mù Lòa
Khi kiến ở vùng trống (`diff == 0`), chúng chỉ đi lang thang tại chỗ:
```c
int jitter_x = (((cx * 13) ^ ...) % 3) - 1; // Nhảy quanh vị trí -1, 0, 1
dx = citta_select(no_diff, jitter_x, dx * step);
```
- Vì đi lang thang không có định hướng (động lượng = 0), chúng nhanh chóng kiệt sức, chết, rớt xuống đáy màn hình. Tại đáy màn hình, xác chúng lại sinh ra dải màu trắng (Necromone) không bao giờ bị phân rã, càng làm Hố Đen mạnh thêm!

---

## 🎯 ĐƯỜNG LỐI TIẾP THEO (EVO-47)

Để sửa tận gốc hiện tượng này, ta cần làm 2 việc:
1. **Phẫu Thuật Dải Trắng:** Cập nhật CA để 강 chế xóa viền (Zero-out boundary) hoặc cho phép CA tính toán Decay tràn biên.
2. **Rose Curve Trajectory:** Áp dụng kỹ năng bay theo đường cong Hoa Hồng (Rose Curve) thay cho Random Walk, giúp kiến có khả năng chủ động quét toàn bộ màn hình khi đói thay vì lang thang mù lòa.
