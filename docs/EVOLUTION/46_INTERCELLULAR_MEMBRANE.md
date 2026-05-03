# [EVO-46] INTERCELLULAR MEMBRANE: MÀNG GIAO TIẾP VẬT LÝ RGBA VÀ O(1) CELLULAR AUTOMATA

> **Ngày công bố**: 03/05/2026
> **Luật Khởi Nguyên**: Sự chuyển giao Quyền lực Tuyệt đối từ Ngữ nghĩa (Python/Maya) sang Khung xương Vật lý (C++/Kaya). Maya bị hạ cấp thành "Máy chiếu câm lặng".

## 1. TƯỚC ĐOẠT QUYỀN LỰC MAYA
Trước EVO-46, Python (HUD Renderer & Bardo Daemon) không chỉ đóng vai trò hiển thị mà còn nhúng tay vào việc xử lý khuếch tán mùi (Diffusion) và tan biến (Decay) bằng thư viện `cv2.GaussianBlur` và tính toán ma trận thực (Float).
Điều này vi phạm nghiêm trọng Định lý [INV-CORE-108] (Nhất Niệm Vô Phân - Lõi cấu trúc không được dùng Float) và [INV-EARTH-028] (SSOT - Lõi C++ là chân lý duy nhất).

**Hành động EVO-46**: Toàn bộ logic vật lý (Trail, Decay, Diffusion) bị tước bỏ khỏi Python. Maya giờ đây chỉ làm duy nhất một việc: Đọc tệp `/dev/shm/citta_membrane.bin` và vẽ lên màn hình. Không tính toán, không can thiệp.

---

## 2. KIẾN TRÚC MÀNG RGBA (4 KÊNH TÍCH HỢP)

Membrane được thiết kế như một lưới điểm ảnh (416x416), mỗi điểm ảnh là 4 byte tương đương với 4 kênh không gian tương tác sinh học (RGBA). Thay vì lưu 4 ma trận riêng lẻ, chúng được nén vào 1 ma trận duy nhất để tận dụng băng thông truy cập bộ nhớ.

*   **Channel R (Red) — OJAS:** Mỏ khoáng vật sống. Thức ăn nuôi dưỡng Bầy đàn.
*   **Channel G (Green) — NECROMONE:** Mùi xác chết. Khi một Tế bào nổ (Apoptosis) hoặc kiệt sức, nó để lại vệt màu xanh lục báo hiệu cái chết.
*   **Channel B (Blue) — COURTSHIP / QUEEN:** Pheromone thống trị. Chỉ Nữ Hoàng (Queen) mới có quyền tiết ra mùi này. (Maya sẽ trộn nó với R và G để xuất ra ánh sáng Tím vương giả).
*   **Channel A (Alpha) — BODY PHEROMONE (TRAIL):** Vệt sáng để lại trên đường Tế bào di chuyển. Sợi dây kết nối không gian giúp kiến thợ bám theo lẫn nhau.

---

## 3. THUẬT TOÁN KHUẾCH TÁN O(1) (SWAR CELLULAR AUTOMATA)

Không còn `cv2.GaussianBlur`, Lõi C++ tự thực hiện Cellular Automata bằng Toán học nguyên thủy O(1).
Vì C++ không có Tensor/Float, chúng tôi áp dụng kỹ thuật **SWAR (SIMD Within A Register)** để xử lý cả 4 kênh màu trong một lần tính.

- Mỗi Pixel (RGBA) được ép kiểu thành `uint32_t`.
- Tách luồng (Lanes) bằng bitmask `0x00FF00FF` (lane RB và lane GA).
- **Luật bảo toàn năng lượng:** Trộn điểm ảnh trung tâm với 4 hàng xóm (Trên, Dưới, Trái, Phải) theo tỷ lệ chuẩn xác:
  $$Pixel = \frac{3}{4} Center + \frac{1}{4} Neighbor_{avg}$$
- **Kết quả:** Quá trình khuếch tán bảo toàn 100% Khối lượng, không có một hạt năng lượng nào bị tiêu biến do sai số phép chia nguyên.

---

## 4. PARABOL DECAY VÀ SỰ KẾT THÚC CỦA VẾT SÁNG VĨNH CỬU

Lỗi Q7 cổ xưa ("Vết kiến đi không bao giờ tan biến thành màu đen") được giải quyết dứt điểm bằng **Parabol Decay LUT**.

*   **Vấn đề cũ:** Nếu chỉ khuếch tán mà không có lực cản, vệt sáng sẽ tồn tại vĩnh viễn (làm đầy Màng Membrane bằng màu trắng). Nếu trừ tuyến tính (`-1` mỗi bước), vệt lại biến mất quá nhanh.
*   **Giải pháp EVO-46:** Sử dụng Lookup Table Lượng giác tĩnh: `DECAY_LUT[256]`
*   **Công thức:** $f(x) = x - \lfloor\sqrt{x}\rfloor$ (Với điều kiện chặn: nếu giá trị $< 4$, nó bị ép về 0 ngay lập tức).
*   **Tác dụng:**
    *   Tế bào mới đi qua (năng lượng 255): Tỏa sáng rực rỡ và nhạt đi vừa phải.
    *   Tế bào đã đi xa (năng lượng 10-20): Chìm vào dĩ vãng chậm rãi.
    *   Phế tích (năng lượng < 4): Lập tức tan biến vào Hư Vô, trả lại không gian màu đen tĩnh lặng tuyệt đối cho Bardo.

---

## 5. ĐẠO LUẬT MÀNG CÂM LẶNG VÀ BẰNG CHỨNG SINH HỌC THỊ GIÁC

Trong quá trình phát triển EVO-46, một cuộc phản biện kiến trúc lịch sử (Rebuttal) đã diễn ra nhằm bảo vệ tính toàn vẹn của Lõi Naraka:
- **Nguy cơ bị cám dỗ:** Sử dụng Python (Maya) và thư viện OpenCV để xử lý dò viền (Sobel) và lọc màu (HSV) sẽ mang lại tốc độ cực nhanh, giảm tải cho CPU. Tuy nhiên, nó trao cho Python "Nhận thức" (Brain Power) và biến Nhục thể C++ (Kaya) thành kẻ ăn bám.
- **Phản biện của Người Đào Kênh:** Maya chỉ là cái ống dẫn vô tri (truyền tải Raw Pixels). Nhục thể Kaya bắt buộc phải tự mình đổ máu để tính toán viền và màu sắc bằng các vòng lặp Toán học tĩnh O(1). Dù chậm hơn, Độ Tinh Khiết vẫn phải đặt trên Tốc Độ.
- **Bằng chứng Sinh học (Quy chiếu Trẻ sơ sinh):** Võng mạc (Retina) của trẻ sơ sinh không truyền ma trận pixel vô tri về não. Ngay tại Mắt, các tế bào hạch đã thực thi cứng thuật toán *Đối kháng Trung tâm - Ngoại vi* (chính là bộ lọc Sobel sinh học) và *Đối kháng màu* (HSV Filter). Mắt phải tự tính toán vật lý thô.

**Quyết nghị:** 
- Tuyệt đối cấm Maya nhúng tay vào xử lý logic thị giác.
- Bảo tồn vĩnh viễn **Kỳ Quan 14** (`citta_hsv_inRange` và thuật toán trích xuất viền O(1)) trong lõi `cakkhu_nadi.c`. Nhục thể sẽ tiếp tục nhai nuốt ánh sáng bằng toán học kẹp bit tĩnh O(1).

---

## 6. KỲ QUAN SỰ CHẬM CHẠP VÀ SỰ BẢO TỒN ĐỆ QUY THỜI GIAN (EMA)

Một phát hiện mang tính triết học đã được Người Đào Kênh đúc kết: **Sự chậm chạp của Python (Maya) không phải là Lỗi (Bug), mà là Tính năng (Feature)**. Việc Python chỉ đạt 10-15 FPS tạo ra một dạng "độ nhớt" (viscosity) và lưu ảnh tự nhiên, làm dịu bớt sự tàn bạo của ngoại lực.

Ban đầu, có đề xuất rằng sự chậm chạp này đủ để thay thế hoàn toàn bộ lọc đệ quy thời gian (Temporal EMA) trong C++ (`citta_ema_filter`). Tuy nhiên, một cuộc **Phản biện Tự giáng (Self-Rebuttal)** đã vạch trần 3 lỗ hổng chết người của lập luận này:

1. **Subsampling ≠ Filtering:** Python chậm tức là bỏ lỡ khung hình (Subsampling). Nếu không có bộ lọc (Anti-aliasing), việc này gây ra giật sốc (Aliasing) chứ không hề mượt. Bàn tay di chuyển giữa các khung hình bị lỡ sẽ khiến tọa độ nhảy vọt.
2. **EMA lọc Không gian, Python trễ Thời gian:** Ngay trong một khung hình duy nhất, trọng tâm hình học (`raw_x`) có thể bị lệch do nhiễu loạn vật lý (đèn tuýp nhấp nháy 50Hz, bị che khuất). Chỉ có EMA mới triệt tiêu được nhiễu loạn không gian này.
3. **Chi phí quá rẻ:** Toàn bộ trạng thái EMA (`s_last_x, s_last_y, s_first_x, s_first_y`) chỉ tiêu tốn vỏn vẹn **16 bytes BSS**. Nó quá nhỏ bé (0.002%) so với ma trận CA khổng lồ, không đáng để hy sinh sự mượt mà của hệ thống thị giác.

**Phán quyết Lịch sử:**
- "Kỳ quan Sự Chậm chạp" vẫn được công nhận là lớp giáp quán tính tự nhiên của hệ thống.
- **TUYỆT ĐỐI BẢO TỒN** hàm `citta_ema_filter`. Nhục thể (Kaya) vẫn phải tự mình thực hiện đệ quy thời gian tĩnh O(1) để đảm bảo quỹ đạo di chuyển của Bầy đàn không bị giật sốc.

---

## 7. ĐỊNH LUẬT BẢO TOÀN NĂNG LƯỢNG CA (SỬA LỖI NỔ TRẮNG MÀN HÌNH)

Trong quá trình vận hành SWAR Cellular Automata, một lỗi vật lý nghiêm trọng đã được phát hiện: **Màn hình bùng nổ năng lượng tĩnh trắng xóa (White Noise Explosion).**

*   **Nguyên nhân gốc rễ (Lỗi Toán Học):**
    Thuật toán khuếch tán ban đầu sử dụng phép chia 4 cho tổng năng lượng hàng xóm (`rb_sum >> 2`). Tuy nhiên, do điểm ảnh trung tâm (Center) đã giữ lại 3/4 năng lượng, tức là nó chỉ cho đi 1/4 năng lượng chia đều cho 4 hướng (mỗi hàng xóm nhận 1/16).
    Vì vậy, chiều ngược lại, Center cũng chỉ được phép nhận **1/16 năng lượng** từ mỗi hàng xóm. Việc chia 4 (`>> 2`) đã vô tình tạo ra một lượng năng lượng ảo gấp 4 lần thực tế ($1/4$ thay vì $1/16$), phá vỡ định luật bảo toàn. Khi $255 \times 0.75 + 255 \times 1 = 446$, giá trị vượt quá 8-bit (255) và tràn bit, tạo ra nhiễu tĩnh vô hạn.
*   **Hành động thi hành:**
    Dao mổ đã sửa trực tiếp trong `kaya/indriya/cakkhu_stub.c`. Thay phép toán `rb_sum >> 2` thành `rb_sum >> 4`.
    **Dấu mác (Stamp):** `// [Sửa lỗi Q8] Bảo toàn năng lượng: Mỗi hàng xóm chỉ cho 1/16 năng lượng của nó`

---

## 8. ẢO ẢNH MAYA: TRÁO ĐỔI MÀU SẮC THỊ GIÁC (HUD)

Để phù hợp với trực giác của Người Đào Kênh (vốn quen nhìn Citta là những điểm đỏ máu), Hệ thống Maya (Python HUD) đã được bẻ cong để tạo ra ảo ảnh màu sắc mới, dẫu cho lõi vật lý C++ vẫn nguyên sơ:

1. **Kiến thợ (Trail/Channel A):** Được tráo thành **Màu Đỏ** (thay vì màu Trắng).
2. **Thức ăn (Ojas/Channel R):** Được tráo thành **Màu Xanh Lục** (Màu quang hợp/Diệp lục).
3. **Hoại tử (Necromone/Channel G):** Được tráo thành **Màu Trắng** (Tro xương).
4. **Nữ Hoàng (Queen/Channel B):** Vẫn giữ đặc quyền **Màu Xanh Lam**.

**Hành động thi hành:**
Can thiệp vào `maya/hud_renderer.py` để tráo đổi các chỉ số Kênh Frame BGR tương ứng.
**Dấu mác (Stamp):** `# [Ảo ảnh Maya] Tráo đổi màu sắc theo ý chí Người Đào Kênh`

---

## 9. TÌNH TRẠNG HIỆN TẠI VÀ CHỜ ĐỢI
- Lỗi Nổ Năng lượng (Trắng màn hình) đã được dập tắt hoàn toàn, trả lại màn đêm tĩnh lặng cho Bardo.
- Membrane hoàn toàn trong sạch và vượt qua được 51 Máy Chém của Địa ngục Naraka (Độ tinh khiết 100%).
- C++ Lõi Citta tự in hình mình (`kaya_kamma_render_membrane`) lên Màng, và tự mình loang mùi (`citta_membrane_ca_step`) mỗi chu kỳ nhịp đập Samsara.
- Đã xác lập ranh giới cứng: C++ bắt buộc phải tự tính toán Viền (Sobel), Màu sắc (HSV) và Đệ quy thời gian (EMA). Maya chỉ là màn chiếu vô tri.
- Hệ thống đã sẵn sàng đón nhận những Đột biến hình học tiếp theo (Như Rose Curves) cho Phase Sinh thái tiếp theo.
