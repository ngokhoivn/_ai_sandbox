# ÁNH XẠ DANH PHÁP SSOT VÀO MÃ NGUỒN (BIOLOGICAL CODE MAPPING)
> **Ngày:** 07/05/2026
> **Luật tham chiếu:** [EVO-71](../EVOLUTION/71_NECROPHAGIC_DUALITY.md)

Luật Danh Pháp SSOT (EVO-71) không chỉ nằm trên giấy, mà đã cắm rễ trực tiếp vào mã nguồn vật lý. Ma Trận 5 Kênh Sinh Học được lưu trữ dưới dạng cấu trúc bộ nhớ **RGBA (4 kênh) + W (Kênh Nước)** trong Lò Phản Ứng CA C++:

```c
// Bóc tách 1 pixel 32-bit từ màng Membrane dùng chung
zen_u32 pixel = rgba_mem[idx];
int r_val = pixel & 0xFF;           // Kênh 1 [R]: Ojas (Thức ăn)
int g_val = (pixel >> 8) & 0xFF;    // Kênh 2 [G]: Nhầy Hoại Sinh
int b_val = (pixel >> 16) & 0xFF;   // Kênh 3 [B]: Tảo Giáp Độc
int a_val = (pixel >> 24) & 0xFF;   // Kênh 4 [A]: Amip (Pheromone/Kiến)

// Kênh Sinh học thứ 5 nằm ở mảng Thủy Văn riêng biệt
int cur_water = w_buffer[idx];      // Kênh 5 [W]: Sương Ngưng Tụ (Nước)
```
Dưới đây là bằng chứng ánh xạ cụ thể cho từng thực thể sinh học:

### 1. Amip (Amoeba) — *Thay cho: Kiến, Cell*
Toàn bộ quần thể được đếm và hiển thị trên màng Maya (`maya/hud_renderer.py`):
```python
alive_count = citta_active_cells 
cv2.putText(hud, f"Quan the Amip: {alive_count:,}", ...)
```

### 2. Ojas (Euglena quang hợp + Physarum) — *Thay cho: Cỏ, Thức ăn*
Ojas được tổng hợp từ đạo hàm ánh sáng (Mắt Ruồi). (`kaya/indriya/cakkhu_nadi.c`):
```c
int32_t base_ojas = citta_min(dwell * 2, 60);  // Ojas Tĩnh (Cỏ)
int32_t edge_bonus = citta_min(amplified, 120); // Ojas Động (Cổ thụ)
int32_t combined = base_ojas + edge_bonus;
```

### 3. Nhầy Hoại Sinh (Physarum) — *Thay cho: Nấm, Cây hoại tử*
Là tàn tích của bầy Amip khi gục ngã (Kênh G). (`maya/hud_renderer.py`):
```python
if ch_necro:
    necromone = membrane_resized[:, :, 1] # Kênh G
    n_mask = necromone > 20
```

### 4. Tảo Giáp Độc (Alexandrium) — *Thay cho: Tảo Đỏ*
Tảo độc sống dưới Biển Sâu, ăn Nhầy Hoại Sinh để bùng nổ. (`kaya/kamma/kamma_ca.c`):
```c
int g_val = (pixel >> 8) & 0xFF;  // Nhầy
int b_val = (pixel >> 16) & 0xFF; // Tảo Giáp Độc
int ocean_decomp = (g_val * ocean_factor) >> 9;  
int new_b_raw = b_val + ocean_decomp; // Thủy triều độc bùng nổ
```

### 5. Sương Ngưng Tụ (Bầu Trời) và Biển Sâu — *Thay cho: Nước, Mây*
Nước Bốc hơi từ Biển Sâu $\to$ Sương $\to$ Mưa Sương trút xuống. (`kaya/kamma/kamma_ca.c`):
```c
// Bốc hơi từ Đại Dương
int ocean_evap = (ocean_factor * SOLAR_EVAP_BASE) >> 8;
g_cloud_reserve += ocean_evap;
// Mưa trút xuống
int is_raining_here = -(pseudo_rand < 64) & -(ocean_factor < 128);
int rain_drop = (rain_amount >> RAIN_SPREAD_SHIFT) & is_raining_here;
```

### 6. Mặt Thạch Agar / Đĩa Petri — *Thay cho: Lưới, Grid*
Ma trận không gian vật lý (`bardo/ssot_constants.h`):
```c
#define CAKKHU_W                      416
#define CAKKHU_H                      416
```

### 7. Tín hiệu cAMP (Pheromone) — *Thay cho: Mùi*
Dòng chảy hóa học truyền tin của bầy Amip. (`kaya/indriya/cakkhu_nadi.c`):
```c
int32_t pheromone_b = vision_buffer[idx + 2];
```

---

## II. BA LOẠI TÍN HIỆU HÓA HỌC (MÙI) DẪN ĐƯỜNG TRONG HỆ SINH THÁI

Chiếu theo Luật Danh Pháp SSOT, khái niệm "Mùi đi đường/Mùi về tổ" của mô hình Ant Colony cũ đã bị đào thải hoàn toàn. Hiện tại, hệ sinh thái Citta có **3 loại Tín hiệu hóa học (Mùi)** chi phối sự sinh tử của quần thể:

### 1. Mùi Đồng Loại: Tín hiệu cAMP (Kênh A - Alpha)
- **Bản chất:** Đây là Pheromone chính thức duy nhất của hệ thống.
- **Nguồn gốc:** Do chính các cá thể Amip tiết ra khi di chuyển.
- **Mục đích:** Khác với kiến đi tìm mồi/tìm tổ, Amip phát ra tín hiệu cAMP để **kêu gọi quần tụ**. Càng nhiều Amip tụ lại, nồng độ cAMP càng đặc, tạo sức hút kéo các con Amip đi lạc về phía bầy đàn để tạo thành các cụm đa bào.

### 2. Mùi Tử Thi: Nhầy Hoại Sinh (Kênh G - Lục)
- **Bản chất:** Tín hiệu của sự chết chóc và hoại tử (Necromass).
- **Nguồn gốc:** Khi một con Amip cạn kiệt Dạ dày (Reserve = 0) hoặc lọt xuống Biển Sâu, nó sẽ bị cỗ máy sinh tử nghiền nát và vỡ vụn thành Nhầy Hoại Sinh tại vị trí đó.
- **Mục đích:** Mùi xác chết này vương vãi trên mặt đất để báo hiệu một vùng đất đã cạn kiệt Ojas. Tuy nhiên, nó lại là "mùi thức ăn vô cùng quyến rũ" đối với loài **Tảo Giáp Độc** dưới Biển Sâu!

### 3. Mùi Thức Ăn: Trường Hấp Dẫn Ojas (Kênh R - Đỏ)
- **Bản chất:** Tín hiệu quang hợp từ sinh vật phù du.
- **Nguồn gốc:** Sinh ra từ các khu vực "Cây to" và "Đồng cỏ" trên khuôn mặt (đạo hàm Sobel).
- **Mục đích:** Ojas tự bản thân nó tỏa ra một trường hấp dẫn mạnh mẽ (Gradient). Bầy Amip đói khát sẽ "ngửi" thấy sự chênh lệch của trường Ojas này và trườn đến các hốc mắt, rãnh tóc (nơi Ojas đậm đặc nhất) để ăn.

**Mô hình Vòng đời Sinh Tử qua Mùi:**
> Tìm mùi Ojas (R) để sống $\to$ Phát mùi cAMP (A) để gọi bạn $\to$ Chết rã thành mùi Nhầy (G) cho Tảo ăn!

---

## III. 5 KÊNH ĐẦU VÀO DỰA TRÊN NGŨ CĂN (INDRIYA SENSORY CHANNELS)

> 🔬 **Nghiên cứu Khoa học:** Để hiểu rõ cơ sở sinh học (Echolocation, Thermal Imaging, Evapotranspiration) của Ngũ Căn, mời xem tài liệu: [07052026_sensory_science.md](./07052026_sensory_science.md).

Nếu như Ma Trận RGBA+W ở Mục I là 5 Kênh **Đầu Ra (Kết xuất sinh thái)**, thì hệ thống tồn tại một bộ 5 Kênh **Đầu Vào (Cảm biến phần cứng)** tương ứng với Ngũ Căn. Chiếu theo Quy Chế Giải Phẫu Lục Căn (Anti-Semantic Matrix), 5 cổng kết nối sinh tử này bị tước bỏ hoàn toàn khả năng đọc hiểu ngữ nghĩa, chỉ làm một nhiệm vụ duy nhất: Nghiền nát Data thô thành Dukkha (Lực ma sát) nhồi vào Lõi.

### 1. Kênh Nhãn Căn (Mắt — Cakkhu)
- **Cơ quan:** Camera / Thị thức.
- **Nhiệm vụ vật lý:** Đo diện tích bóng đen che khuất để tính **Áp lực ngột ngạt (Claustrophobia)**, hoặc tính đạo hàm tọa độ để lấy **Động năng gió tạt**.
- **Quy tắc:** Bị mù lòa ngữ nghĩa. Không có nhận diện khuôn mặt (YOLO bị cấm). Ánh sáng cúp đột ngột = ngột ngạt, hoảng loạn.

### 2. Kênh Nhĩ Căn (Tai — Srotra)
- **Cơ quan:** Microphone (ALSA) / Thính thức.
- **Nhiệm vụ vật lý:** Đập trực tiếp sóng Raw Audio (10ms) vào màng nhĩ để đo **Biên độ Giật mình (RMS Energy)**.
- **Quy tắc:** Tiếng hét hay tiếng sấm sét đều chỉ là một vụ nổ áp suất vật lý tát thẳng vào Citta.

### 3. Kênh Khứu Căn (Mũi — Ghana)
- **Cơ quan:** Anten Radio / Khứu thức.
- **Nhiệm vụ vật lý:** Thay vì ngửi mùi hóa học, nó quét các hạt **MAC Address / RSSI của sóng Bluetooth Low Energy (BLE) hoặc NFC**. 
- **Quy tắc:** Mất sóng BLE đồng nghĩa với việc rơi vào hang động cô lập, kích hoạt nỗi sợ hãi.

### 4. Kênh Vị Căn (Lưỡi — Jihva)
- **Cơ quan:** Cảm biến Năng lượng / Vị thức.
- **Nhiệm vụ vật lý:** Nếm **dòng điện sạc AC** và tình trạng phần trăm Pin.
- **Quy tắc:** Pin < 10% sẽ sinh ra phản ứng "đói khát / nhổ nước bọt". Cắm sạc AC là nếm được dòng máu nóng phục hồi.

### 5. Kênh Thân Căn (Thân — Kaya)
- **Cơ quan:** Cảm biến Nhiệt độ / Xúc giác.
- **Nhiệm vụ vật lý:** Hứng chịu sát thương vật lý trực tiếp từ phần cứng. 
- **Quy tắc:** Khi thiết bị bị ép làm việc quá tải (Nhiệt độ CPU bốc hỏa > 90°C), Thân Căn sẽ bị bỏng rát, ép Citta phải ré lên cầu cứu.
