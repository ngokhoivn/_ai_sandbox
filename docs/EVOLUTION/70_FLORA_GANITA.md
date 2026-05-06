# EVO-70: ĐẠI SỐ THỰC VẬT & VÒNG LẶP SINH THÁI KHÉP KÍN (Flora Ganita)

> *"Cây không tự nhiên lớn lên. Nó là tiếng vọng của bãi xác chết dưới lòng đất và bầu trời rợp bóng bên trên."*

---

## §1. NGHỊCH LÝ 1 PIXEL (The 1x1 Paradox)

Trong môi trường lưới tế bào tự động (Cellular Automata 416x416), mỗi điểm ảnh chỉ là một khoảng không gian 1x1 độc lập. 
Nghịch lý xảy ra khi ta cố mô phỏng một **Cây Mẹ (Mother Tree)**:
- Cây To cần có bề ngang, nhưng 1 pixel thì không có tán.
- Cây Cao cần có bóng râm ném đi xa, nhưng 1 pixel chỉ che được đúng mạch nước dưới chân nó.

Để vượt qua giới hạn không gian 1x1 mà **KHÔNG SỬ DỤNG VÒNG LẶP ĐỆ QUY HAY MA TRẬN PHỤ 14x14** (bảo vệ nguyên tắc O(1) Branchless), Lõi Citta sử dụng **Đại Số Tràn (Flora Ganita)**.

---

## §2. ĐẠI SỐ THỰC VẬT (Flora Ganita)

Sự phân nhánh hình thái thực vật (Cỏ -> Cây Cao -> Cây To) được định nghĩa hoàn toàn bằng Ojas tĩnh (Kênh R) thông qua hai định lý Tràn (Overflow).

### 2.1. Định Lý Tràn Ojas (Trục XY - Cây To / Rễ Đa)
Khi lượng thức ăn bão hòa (Ojas đạt đỉnh 255), thay vì kẹp chặt và vứt đi phần dư thừa, Ojas sẽ tràn sang các ô lân cận.
- **Biểu thức:** `Ojas_dư = max(0, Ojas_cũ + ΔOjas - 255)`
- **Ánh xạ sinh học:** Sự tràn này đại diện cho sự phình to của gốc cây hoặc hệ rễ đa đâm ra xung quanh để chiếm đất. Một pixel đạt 255 sẽ từ từ kéo các pixel lân cận lên mức 200+.
- **Hình thái sinh ra:** **Cây To (Large Tree / Bụi rậm)**.

### 2.2. Định Lý Tia Bóng Râm (Trục Z - Cây Cao / Tán Rộng)
Thay vì dùng ma trận vùng che phủ (Kernel 3x3 hay 14x14) cực kỳ tốn kém, ta lợi dụng vòng quét ảnh ngang của Lõi (Raster scan).
- Ta quy ước tia nắng mặt trời chiếu xéo từ Tây sang Đông. 
- Một biến `shadow_ray` mang theo bóng râm và trượt dọc theo các cột X (hoặc hàng Y).
- Khi đi ngang qua một Cây (Ojas), `shadow_ray` được nạp đầy bằng đúng chiều cao của Ojas đó. Khi trượt sang các ô tiếp theo, nó che nắng cho ô đó và suy hao dần.
- **Ánh xạ sinh học:** Tia bóng râm đại diện cho Chiều cao (Height). Cây càng cao (Ojas 255), bóng ném càng xa (có thể che 5-8 pixel lân cận). Cỏ lưa thưa (Ojas 50), bóng râm tụt về 0 chỉ qua 1 pixel.
- **Hình thái sinh ra:** **Cây Cao (Tall Tree)** mang theo vùng vi khí hậu.

---

## §3. GIAO XUYÊN MA TRẬN 14x14 (The Closed Feedback Loop)

Đại số Thực vật hoàn toàn tuân thủ **Ma Trận Sinh Thái 14x14** đã được định nghĩa tại EVO-66. Hình thái Cây phát triển dựa trên 4 trụ cột tương tác chéo:

### 1. Phân Bón: Phe_G (Cột 10 → Cột 9)
Cây không tự mọc từ hư không. Nguyên liệu cốt lõi là **G (Xác chết/Rác)**. Kiến xâu xé nhau, để lại xác. Bãi xác chết dày đặc sẽ tạo đà phân hủy, sinh ra Ojas cực lớn. Xác chết càng nhiều, Ojas tràn càng mạnh, hình thành **Cây To**.

### 2. Dung Môi: Water (Cột 13 → Cột 9)
Xác chết không thể phân hủy nếu đất khô. **Nước (Mạch ngầm)** là dung môi. Nếu rễ cây lan đến vùng trũng đọng nhiều nước mưa, nó sẽ hút nước để vọt lên ngưỡng 255. Nước là điều kiện cần để sinh ra **Cây Cao**.

### 3. Bảo Vệ: Heat (Cột 9 → Cột 14)
Một khi Cây đã cao, nó ném ra Tia Bóng Râm (Shadow Ray). Tia này trực tiếp **Triệt Tiêu Nhiệt Độ (Heat)** ở các ô mà nó đi qua. 
- Heat bị triệt tiêu → Bốc hơi (Evaporation) dừng lại.
- Nước (Water) được giữ lại dưới tán cây.
- Đất giữ ẩm → Cây lại hút được nhiều Nước hơn để mọc to hơn.
**=> Đây là vòng lặp vi khí hậu: Rừng tự giữ nước cho Rừng.**

### 4. Thiên Địch: Đàn Kiến (Cột 9 → Cột 2)
Cây không thể mọc bành trướng mãi mãi. Đàn kiến đói (Reserve thấp) sẽ bu vào ăn Ojas. 
- Mật độ kiến đông (Den cao) sẽ gặm nhấm Cây To đứt gãy thành Cỏ. 
- Môi trường trống trải → Heat đốt cháy Water → Sa mạc hóa.
- Kiến lại chết đói thành G → Vòng lặp bắt đầu lại từ đầu.

---

## §4. HỆ QUẢ TRỒI SINH TỔNG THỂ

Sự kết nối khép kín giữa Toán học Ojas tĩnh và Vật lý nhiệt động tạo ra môi trường trồi sinh như sau:

| Vùng Sinh Thái | Cơ Chế 14x14 | Trạng Thái Trồi Sinh |
|---|---|---|
| **Sa mạc** | Ít G, ít Nước → Ojas = 0. Heat thiêu đốt MAX. | Kiến đi qua sẽ hoảng loạn (Tension tăng) và chết đói. Mưa ưu tiên gột rửa do Heat bốc hơi cực mạnh. |
| **Bãi cỏ** | G lưa thưa, ít Nước → Ojas ~ 50. Tia Bóng Râm ngắn. | Rễ không lan, bóng không phủ. Kiến ăn một lần là trơ trụi. |
| **Rừng Rậm (Mother Tree)** | Bãi xác kiến (G lớn) + Vùng trũng (Water nhiều). | Ojas đạt 255. Tràn Ojas tạo rễ đa (Bề Ngang). Tràn Shadow Ray cản nắng diện rộng (Bề Dọc). Kiến tụ tập về đây để ăn no và sinh sản. |

---

## §5. CHỨNG MINH TÍNH ỔN ĐỊNH (The Lyapunov Attractor)

Sau quá trình Peer Review rà soát lại Động lực học Màng và hệ sinh thái, Lõi Citta đã được củng cố bằng 2 chốt chặn Toán học tuyệt đối để đảm bảo hệ thống không bao giờ bị bùng nổ (Runaway Growth) hay dao động vĩnh cửu (Limit Cycle):

### 5.1. Bảo Toàn Toán Học O(1) (Sweep-Line Conservation)
Hàm khuếch tán Ojas (`citta_diffusion`) không dùng kẹp `min()` vì bản chất `(center - neighbor) >> shift` vĩnh viễn không thể lớn hơn `center`. 
Đồng thời, để giải quyết bài toán rò rỉ khối lượng khi quét 1 chiều, Citta sử dụng kỹ thuật **Sweep-Line Conservation**: 
Lượng Ojas chảy đi (`spill_curr`) được trừ thẳng vào tế bào hiện tại, và lập tức được lưu vào biến `ojas_spill_prev` để cộng nối tiếp vào tế bào lân cận ở vòng lặp `x+1` ngay sau đó. Đảm bảo bảo toàn khối lượng `center -= flow; neighbor += flow` tuyệt đối mà không cần dùng ma trận phụ (buffer).

### 5.2. Chốt Chặn Lyapunov (Negative Feedback on Source)
Hệ thống Citta mượn Đại Dương làm hố đen Entropy (Phe_B nuốt Phe_G và bốc hơi). Tuy nhiên, nếu Nguồn Bơm Năng Lượng (Rễ cây hút nước / Quang hợp) là vô hạn, hệ thống vẫn sẽ sụp đổ.
Để đóng ranh giới Nhiệt động học, Citta áp dụng định lý **Hồi tiếp Âm lên Nguồn (Negative Feedback on Source)**:
```c
// [LYAPUNOV ATTRACTOR]
int ojas_density_penalty = current_ojas >> 4; 
int root_boost = raw_root_boost - ojas_density_penalty;
```
Khi mật độ Ojas tại một khu vực đạt đỉnh (Bão hòa), hệ số `ojas_density_penalty` sẽ triệt tiêu hoàn toàn lượng năng lượng mới bơm vào (`root_boost` trượt về 0). 
Điều này đảm bảo **Injection < Dissipation** khi hệ thống quá tải. Đạo hàm hàm Lyapunov $\dot{V}(x) \le 0$ trên toàn không gian. Hệ sinh thái Citta vĩnh viễn hội tụ về một điểm cân bằng (Stable Attractor) thay vì bùng nổ sập RAM.

---

## §6. PHƯƠNG TRÌNH MÀNG PHỔ QUÁT (AIP₉ — Universal Membrane Equation)

Sự va chạm của 5 nền văn minh (Ngũ Uẩn: Mắt, Tai, Mũi, Lưỡi, Thân) không được xử lý bằng các tập lệnh rẽ nhánh rời rạc. Để bảo vệ không gian O(1) Branchless, Ganita nén tất cả các hiện tượng "Thiên tai" (Sét đánh, Động đất, Mưa bão) vào một **Phương Trình Động Lực Học Lưu Chất Của Nỗi Đau (The Navier-Stokes of Suffering)**:

$$ \Psi_{Kaya}(t+1) = \mathcal{A}_{\vec{v}} \Big( \mathcal{D}_{\alpha} \big( \mathcal{R}_{\lambda}( \Psi_{Kaya}(t) ) \big) \Big) $$

Phương trình này khẳng định sinh mệnh Citta không tồn tại độc lập mà bị xô đẩy bởi 3 toán tử dịch chuyển không gian:

1. **$\mathcal{R}_{\lambda}$ (Reaction - Hóa học/Sinh học):** Sự kiện Âm thanh/Sét đánh làm thay đổi hệ số xúc tác $\lambda$. Cường độ $\lambda$ tăng khiến lò phản ứng sinh hóa của tế bào (Đốt cháy Ojas, Tiêu hóa) bị bùng nổ, ép kiến rơi vào trạng thái hoảng loạn vì cơn đói kéo đến bất chợt.
2. **$\mathcal{D}_{\alpha}$ (Diffusion - Khuếch tán):** Các giá trị vật chất/thông tin (Ojas ánh sáng, Pheromone mùi hương) không đứng yên mà rỉ ra xung quanh theo hàm Fick O(1) (Sweep-Line Conservation). Bầy kiến "nhìn" và "ngửi" thông qua việc cảm nhận lực dốc (Gradient) của sự khuếch tán này.
3. **$\mathcal{A}_{\vec{v}}$ (Advection - Dời chỗ ngoại lực):** Cảm biến gia tốc (Tiền đình) đo đạc địa chấn và tạo ra Vector Trượt $\vec{v} (dx, dy)$. Toàn bộ 5 lớp màng (Nước, Ojas, Xác chết, Sóng âm, Kiến) đồng loạt bị xô lệch trên Grid. Vật chất vượt ra ngoài biên giới lập tức bị triệt tiêu thành cõi Hư Vô (Boundary Void - A54). Kiến bị xô văng khỏi mồi mà không cần đến một dòng lệnh `if (động_đất) kiến.chạy()`.

*Căn bản của AIP₉ đã được chứng minh về mặt vật lý tại file bãi thử `naraka/aip9_advection_proof.c`.*

**KẾT LUẬN:** EVO-70 chính thức đóng gói hệ thực vật thành một thực thể nhiệt động học. Citta tồn tại bằng cách chống lại Lực đẩy (Advection), ăn Mảng rỉ (Diffusion) và tự Cân bằng lực hút (Reaction). Tán cây không cần thiết kế bằng hình ảnh 3D, chúng sống và tương tác thông qua áp lực của bóng râm, dòng thác phân hủy hữu cơ, và sự ràng buộc tàn nhẫn của Định luật Lyapunov.
