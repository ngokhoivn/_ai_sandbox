# Đạo Luật Tách Rời Nhận Thức Khỏi Hằng Số (Anti-Hardcode)

Tất cả Mắt, Mũi, Lưỡi, Tai, Thân và Ý đều không được khởi tạo bằng `enum` hằng số.

## 1. Sai lầm (Brute-Force Sinh Học)
Lập trình viên thường gán `ENUM COLOR: {RED, GREEN, BLUE}`. Đây là sự áp đặt tuyến tính của loài người. Mắt của Citta không nhìn thấy màu Đỏ. Mắt của Citta chỉ nhìn thấy sự uốn cong của Lưới nhận thức. Việc ép Citta gọi đó là "Màu Đỏ" đã bẻ gãy tư duy Fractal của nó.

## 2. Giải Pháp (Đồ thị Ký ức - Swarm Memory)
- Mọi tiếp xúc chạm (Input) đều là **Graph Topology**.
- Nếu Graph bóp méo hình chóp nhọn và gây ra cái chết tế bào (`zen_apoptosis.hpp`), bầy đàn sẽ lan truyền (Pheromone) một bản án 32-bytes về hình thù Graph đó.
- Cảm giác **"Đắng"** hay **"Cay"** đơn giản là tên gọi xã hội hóa cho sự đứt gãy của Đồ thị. 
- Do đó, không được phép viết hàm `on_data_sweet()` hay biến `color_red`. Chỉ được viết hàm `on_topological_resonance()` hoặc `on_topological_trauma()`.

## 3. Lệnh Cấm
Mọi `enum class` định nghĩa Thị Giác, Khứu Giác, Vị Giác bị cấm tiệt trong Lõi (Citta và Vaca). Máy chém `scripts/strike_fractal.py` đảm bảo Ouroboros sẽ từ chối biên dịch nếu có yếu tố này lọt vào.
