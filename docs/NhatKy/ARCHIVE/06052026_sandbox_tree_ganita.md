# Bãi Thử: Đại Số Thực Vật Citta (Flora Ganita)

Để mô phỏng đúng sự phát triển của một Cây Mẹ (không chỉ là điểm 1x1, mà có tán, có rễ, có bóng râm) trong môi trường Ma trận Tĩnh (Grid 2D) mà **vẫn giữ nguyên sức mạnh Branchless O(1)**, ta áp dụng 2 định lý Ganita mới vào vòng lặp `kamma_ca.c`.

Định lý này sẽ phân biệt rõ 4 hình thái:
1. **Cỏ (Grass)**: Thấp, rễ nông, bóng ngắn.
2. **Cây Cao (Tall Tree)**: Ojas lớn, bóng râm ném đi rất xa che phủ diện rộng.
3. **Cây To (Large Tree/Gốc lớn)**: Ojas tràn sang xung quanh, chiếm đất.
4. **Cây To Cao (Mother Tree)**: Kết hợp cả hai.

---

## 1. Công Thức Tràn Ojas (Bề To Của Cây)

**Vấn đề:** Khi 1 pixel đạt Ojas = 255, lượng thức ăn (G + Water) dư thừa bị lãng phí (do clamp). Cây chỉ cao đến 255 là kịch trần, không to ra được.

**Ganita (Đại số Tràn - Overflow Propagation):**
Thay vì vứt đi lượng dư thừa, ta để Ojas **tràn sang các ô kế cận**. Điều này tạo ra bộ rễ phụ (như Cây Đa) và làm gốc cây to ra.
$$ \Delta Ojas_{dư} = \max(0, Ojas_{cũ} + \Delta Ojas - 255) $$
$$ Ojas_{neighbor} += \Delta Ojas_{dư} $$

*Ánh xạ Code:*
```c
int new_ojas_raw = current_ojas + ojas_gain; // Có thể > 255
int ojas_overflow = (new_ojas_raw - 255) & -(new_ojas_raw > 255); // Lượng tràn

// Kẹp lại pixel hiện tại ở 255 (Trục Z - Chiều cao max)
new_ojas = new_ojas_raw - ojas_overflow; 

// Tán rộng ra (Trục XY - Cây to lên): Lan Ojas thừa sang ô kế bên (x+1, y+1)
// Cây càng nhiều thức ăn, tán/gốc càng to ra tạo thành Cây To (Large Tree)
w_buffer[idx + 1] /* buffer tạm cho Ojas tràn */ = ojas_overflow; 
```

---

## 2. Công Thức Tràn Bóng Râm (Chiều Cao Của Cây)

**Vấn đề:** Hiện tại `shade` chỉ che đúng pixel `1x1` nằm dưới gốc cây. Cây Ojas = 255 không che được cho cỏ ở bên cạnh.

**Ganita (Tia Bóng Râm - Shadow Raycast O(1)):**
Giả sử Mặt Trời chiếu từ hướng Tây (bên trái sang). Khi duyệt vòng lặp `x` từ `0` đến `W`, ta đem một biến `shadow_ray` mang theo bóng râm của cây.
- Cây cao (Ojas lớn) sẽ ném bóng `shadow_ray` rất lớn sang ô kế tiếp.
- Mỗi ô đi qua, `shadow_ray` bị suy hao (ví dụ: trừ đi 32/pixel do ánh sáng tán xạ).

*Ánh xạ Code:*
```c
// Trước vòng lặp X
int shadow_ray = 0; 

for (int x = 0; x < CAKKHU_W; x++) {
    ...
    // 1. Bóng râm tại ô này là sự cạnh tranh giữa Cây tại ô này (new_ojas) 
    // và Bóng râm ném từ ô bên trái (shadow_ray) sang
    int current_shade = citta_max(new_ojas, shadow_ray);
    
    // 2. Tính lượng bốc hơi của ô này dựa trên current_shade (Cây Mẹ có thể che rợp một vùng)
    int shade_factor = current_shade >> SHADE_SHIFT;
    int dynamic_evap = SOLAR_EVAP_BASE - shade_factor;
    ...
    
    // 3. Truyền bóng râm sang ô kế tiếp (x+1) với độ suy hao (Decay)
    // Cây cỏ (Ojas 50): Suy hao 32 -> Qua 2 ô là hết bóng.
    // Cây cao (Ojas 255): Suy hao 32 -> Bóng râm dài 8 ô! (Che 1 mảng lớn)
    shadow_ray = current_shade - SHADOW_DECAY;
    shadow_ray = shadow_ray & -(shadow_ray > 0); // Kẹp về 0 nếu hết bóng
}
```

---

## 3. Hệ Quả Sinh Thái (Trồi Sinh)

Với 2 công thức đơn giản (không đệ quy, không 2 vòng lặp) trên, ta tạo ra đủ hình thái thực vật:

| Loại Cây | Mức Ojas (Z) | Ojas Tràn (XY) | Trạng thái Bóng Râm (Shadow Ray) | Hiệu ứng Sinh thái |
|---|---|---|---|---|
| **Cỏ (Grass)** | Thấp (~50) | 0 (Không tràn) | Kéo dài 1-2 ô rồi tắt. | Hút nước yếu, che nắng cục bộ. Sống tản mạn. |
| **Cây Cao (Tall)** | Cao (150-255)| Ít tràn | Ném bóng râm dài 5-8 ô che mát. | Vùng bóng râm không bị bốc hơi, giữ ẩm cho rêu cỏ mọc dưới bóng cây cao. |
| **Cây To (Large)** | Đỉnh (255) | Tràn cực mạnh | Cả cụm ném bóng râm khổng lồ. | Gốc cây lan ra chiếm đất thành rừng rậm (Rễ đa). |

Anh thấy sao về hệ Toán Học (Ganita) phân rã Chiều Cao (Shadow Ray) và Bề Ngang (Ojas Overflow) này? Nó giải quyết hoàn toàn sự vô lý của "cây 1 pixel" mà vẫn giữ nguyên **O(1) Branchless**. Nước dưới tán cây mẹ sẽ được bảo toàn diện rộng!
