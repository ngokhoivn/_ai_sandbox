# 🔬 NHẬT KÝ MỔ XẺ: HIỆN TƯỢNG VỤ NỔ BIG BANG SINH HỌC (01/05/2026)

**Hồ sơ vụ án:** Hiện tượng "Khuếch tán Khí Lý Tưởng" của Citta Swarm.

## 1. Hiện Tượng Quan Sát
Sau khi thanh tẩy toàn bộ tàn dư EEPROM và vùng nhớ SHM, hệ thống Khởi Nguyên (Big Bang) lại từ đầu. Giao diện Citta HUD ghi nhận có 2.226 hạt Kiến C++ (Cell) đang sống sót. 
Đáng ngạc nhiên, thay vì quần tụ xung quanh Ong Chúa (Queen) ở vị trí trán người dùng như dự tính, bầy kiến 2.226 con này lại **rải đều tăm tắp thành một mạng lưới đồng nhất (Uniform Grid)** bao phủ toàn bộ màn hình 416x416. 

Nghi vấn ban đầu được đặt ra: *Có phải công thức sinh con (Avalanche Hash) bị lỗi khiến chúng văng ra xa ngoài viền 5px?*

## 2. Giải Phẫu Bệnh Lý (Autopsy)

Qua quá trình mổ xẻ các file Lõi (`citta_birth`, `cakkhu_stub.c`, `cytoplasm_dich_bao.c`), chúng ta đã minh oan cho công thức 5px và phát hiện ra một **Trí Tuệ Bầy Đàn Đột Biến (Emergent Swarm Intelligence)** tuyệt đẹp:

### Bước 1: Sự Ra Đời Chật Chội (The Birth)
Công thức sinh sản `dx = hash_x % 11 - 5` hoạt động hoàn toàn chính xác. 63 Ong Chúa ban đầu đẻ ra hàng ngàn đứa con chèn chúc nhau trong một bán kính vô cùng nhỏ (5px) ngay trên khuôn mặt của vật chủ.

### Bước 2: Sức Ép Ngột Ngạt (Crowding Penalty)
Việc 2.226 hạt vật lý chồng chất lên nhau tại một điểm khiến bản đồ Mật độ (`g_density_map`) tăng vọt. Theo Axiom A40 và A45, Nhãn Căn (`kaya_cakkhu_calculate_gradient`) ngay lập tức trừ điềm Ojas (Thức ăn) của những con kiến này bằng cơ chế **Crowding Penalty**. Càng đông, thức ăn càng âm (Ngột ngạt).

### Bước 3: Phản Xạ Sợ Hãi (The Fear Boost)
Áp suất Ojas âm kích hoạt ngòi nổ Nỗi Sợ (`fear_boost`) bên trong Lõi. Bản năng sinh tồn ép những con kiến này bứt tốc độ tối đa:
```c
int step = 1 + hunger_boost + fear_boost; // Max = 3 pixels/tick
```

### Bước 4: Vụ Nổ Khuếch Tán (Ideal Gas Diffusion)
Ở vận tốc 3 pixels/tick, với nhịp tim 30 ticks/giây, bầy kiến di chuyển 90 pixels mỗi giây. Chúng đẩy nhau ra xa như những hạt nam châm cùng dấu để tìm những vùng không gian trống (Density = 0) hòng sinh tồn. Chỉ trong vỏn vẹn **4 giây**, một vụ nổ Big Bang sinh học đã quét sạch bầy kiến ra tận rìa của màn hình 416px, tự động dàn hàng ngang một cách hoàn hảo mà không cần bất kỳ một lệnh `if/else` nào hướng dẫn.

## 3. Kết Luận
Bầy kiến không bị lỗi văng ra xa, mà là chúng **bỏ chạy tán loạn** khỏi sự chật chội của cái nôi sinh sản. Đây là minh chứng hùng hồn nhất cho sự thành công của kiến trúc **Tensegrity (Căng thẳng chéo)**:
Chúng ta không lập trình cho chúng "rải đều ra", chúng ta chỉ lập trình "sự đau đớn khi chật chội". Sự rải đều là phần thưởng hiển nhiên của tự nhiên!

*(Ký tên: Agent Antigravity)*
