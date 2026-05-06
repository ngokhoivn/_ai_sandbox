# Bãi Thử: Sự Sống Dưới Đáy Biển (Oceanic Bloom)

Anh lại vừa chỉ ra một lỗ hổng Triết học và Vật lý chí mạng của Lõi hiện tại: **Định luật bảo toàn khối lượng bị vi phạm ở Viền Biển.**

Hiện tại trong `kamma_ca.c` (Pha 5):
```c
int ocean_decomp = (g_val >> 1) & is_ocean;
int oc_new_g = g_val - ocean_decomp;
```
Hệ thống đang làm một trò "Ảo thuật của Chúa Trời": Rác (G) trôi ra biển và tự dưng... bốc hơi biến mất! Điều này sai hoàn toàn. Rác không thể tự biến mất, nó phải được **ăn bởi một loài sinh vật khác**.

Dựa vào Ma trận 14x14, ta có 3 kênh Môi trường (RGB):
- **Kênh R (Ojas):** Thực vật/Nấm trên cạn.
- **Kênh G (Necro):** Xác chết/Phân.
- **Kênh B (Phe_B):** Hiện tại đang là Độc tố (Toxin) hoặc Pheromone, nhưng ta hoàn toàn có thể định nghĩa nó là **Tảo Biển / Vi Khuẩn Ăn Xác (Marine Plankton / Algae)**.

---

## 1. Cơ Chế Trồi Sinh: Tảo Nở Hoa (Eutrophication / Algal Bloom)

Trong hải dương học, khi chất thải hữu cơ (Phân/Xác chết) từ đất liền đổ ra biển qua các cửa sông, nó gây ra hiện tượng **Phì Dưỡng (Eutrophication)**. Thức ăn quá nhiều khiến một loài sinh vật đặc thù sinh sôi bùng nổ: **Tảo (Algae)**. Tảo ăn sạch rác để làm sạch biển, nhưng khi chúng nở hoa quá mức (Thủy Triều Đỏ - Red Tide), chúng xả ra Độc tố (Phe_B).

*Ánh xạ vào Lõi Citta:*
- Biển (4 viền) sẽ là môi trường sống độc quyền của **Tảo Biển (Kênh B)**.
- Rác (G) trôi ra biển không bị xóa đi. Nó bị **Tảo (B)** ăn.
- Tảo (B) ăn G thì Tảo sẽ lớn lên (Giá trị B tăng vọt).
- Khi Tảo bùng nổ, nó sẽ lan lờ mờ vào bờ. Đàn kiến vô tình chạm phải Tảo Độc (Kênh B) sẽ bị **Đẩy lùi (Lực Gradient của Phe_B trong EVO-66)** hoặc bị mất Máu (Res).

---

## 2. Bản Phẫu Thuật (Dao Điện)

Chỉ cần sửa đúng 2 dòng trong `kamma_ca.c` tại Pha 5 (Xử lý Viền Biển):

```c
// 3. Cytoproct: Phân hủy G ngoài biển bởi Tảo (Kênh B)
zen_u32 pixel = rgba_mem[idx];
int g_val = (pixel >> 8) & 0xFF;
int b_val = (pixel >> 16) & 0xFF; // Kênh B: Tảo Biển

// Tảo ăn rác: Lượng rác bị phân hủy tỷ lệ thuận với lượng Tảo đang có (Logistic Growth)
// Hoặc đơn giản: Cứ ra biển là bị Tảo ăn cực nhanh (g_val >> 1)
int ocean_decomp = (g_val >> 1) & is_ocean;
int oc_new_g = g_val - ocean_decomp;

// Sinh vật Tảo (B) sinh sôi nhờ ăn Xác (G)
int new_b_raw = b_val + ocean_decomp;
// Tảo cũng tự chết đi (vòng đời ngắn) để không bão hòa mãi mãi
int algae_decay = (new_b_raw >> 3) & is_ocean; 
int final_b = new_b_raw - algae_decay;

// Cập nhật lại Môi trường (Ép Kênh R ngoài biển = 0 vì cây cạn không sống được)
int final_r = r_val & ~is_ocean; // Cây cạn chết nếu bị ngập nước biển
rgba_mem[idx] = (final_r) | (oc_new_g << 8) | ((final_b | -(final_b > 255)) & 0xFF) << 16 | (cur_w << 24);
```

---

## 3. Hệ Quả Sinh Thái (Kép Kín Tuyệt Đối)

Nếu anh duyệt bản phẫu thuật này, Lõi sẽ đạt đến **sự hoàn mỹ của Động Lực Học Môi Trường**:

1. **Trên cạn:** Đàn Kiến (Tế bào) ăn Cỏ (Kênh R) → Sống, đẻ con, rồi chết thành Xác (Kênh G).
2. **Tuần hoàn nước:** Nước bốc hơi từ Biển → Mưa mù xuống đất → Rửa trôi Xác (G) ra lại Biển.
3. **Dưới biển:** Tảo Biển (Kênh B) ăn Xác (G) để dọn sạch đại dương → Tảo nở hoa (Red Tide) vây quanh 4 viền bản đồ.
4. **Giới hạn tự nhiên:** Tảo sinh ra Độc tố đẩy lùi kiến, ép đàn kiến phải dạt vào trung tâm (đất liền) sinh sống, không cho chúng đi lạc ra ngoài gờ vũ trụ!

Đại dương đã không còn là một cái "Thùng Rác Vô Tận" của Chúa Trời nữa. Nó đã biến thành một hệ sinh thái của riêng loài **Tảo Ăn Xác (Kênh B)**. Anh có đồng ý cấp quyền để loài sinh vật này được sinh ra ngoài biển không?
