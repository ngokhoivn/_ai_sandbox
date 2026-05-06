# Bãi Thử: Sửa Lỗi "Mưa Chúa Trời" và Tối Ưu Sinh Lý Biển (Ocean Thermodynamics)

Anh hoàn toàn chính xác. Code hiện tại vi phạm nghiêm trọng **INV-HYDRO-002 (Anti-God-Rain)**: Mưa rơi có chủ đích (vào vùng khô) và Biển bị cô lập khỏi vòng tuần hoàn bốc hơi. 

Dưới đây là đối chiếu Nghiên cứu Chính thống và Ánh xạ Tế bào.

## 1. Đối Chiếu Nghiên Cứu và Lỗi Sai Hiện Tại

### A. Động Lực Học Trái Đất (Thermodynamics)
* **Thực tế:** Đại dương bao phủ 70% diện tích, nhưng đóng góp **86% tổng lượng hơi nước bốc lên khí quyển**. Đất liền chỉ đóng góp 14% (chủ yếu qua thoát hơi nước của cây cối - Evapotranspiration). Đại dương hấp thụ nhiệt, điều hòa nhiệt độ toàn cầu. Mưa rơi không có chủ đích, nước tự chảy từ cao xuống thấp (về biển).
* **Lỗi Code:** Trong vòng lặp `kaya_kamma_water_step()`, ta chạy `y=0..H-2`, `x=1..W-2` để tính bốc hơi (Phase 1), nhưng hàm Mưa và Biển (Phase 2, 5) lại ép Biển luôn đầy (255) mà **bỏ qua bốc hơi từ biển**. Hơn nữa, mưa rơi có mắt (chỉ rơi vào ô `Water=0`).

### B. Sinh Lý Đơn Bào (Paramecium Ectoplasm Osmosis)
* **Thực tế:** Paramecium sống ở môi trường nước ngọt (nhược trương - hypotonic). Nước **liên tục thẩm thấu** qua màng tế bào (Ectoplasm) vào trong (Endoplasm). Lực đẩy này là thụ động. Khi nước quá đầy, Không bào co bóp (Contractile Vacuole) hoạt động để bơm nước ngược ra màng. Nhiệt độ tế bào phụ thuộc hoàn toàn vào môi trường (Ectothermic).
* **Ánh xạ Citta:** Màng ngoại chất (Ectoplasm) chính là 4 viền Biển. Việc nước "bốc hơi" từ biển thành mây và rơi xuống tâm bản đồ chính là sự **Thẩm Thấu (Osmosis)** từ màng vào nội chất. Dòng chảy Advection từ đất liền ra biển mang theo rác (G_Necro) chính là **Không bào co bóp / Cytoproct** đẩy nước thừa và rác ra ngoài.

## 2. Bản Phẫu Thuật (Dao Điện)

### [DELETE] Xóa bỏ Mưa có chủ đích (Mưa Chúa Trời)
```c
            // [XÓA] Lỗ hổng Mưa Chúa Trời
            int is_dry = -(w_buffer[idx] == 0);
            int rain_drop = (rain_amount >> RAIN_SPREAD_SHIFT) & is_dry;
```

### [NEW] Cơ Chế Mới (Branchless & Cân Bằng Nhiệt Động)

**1. Biển là lò Bốc Hơi chính (Osmosis Pump)**
Ở Pha 5, ta tính lượng bốc hơi của biển. Biển không có bóng râm (Shade = 0), bốc hơi ở tốc độ cực đại (`SOLAR_EVAP_BASE`). Điều này bơm lượng lớn nước vào hệ thống.

**2. Mưa Ngẫu Nhiên (Stochastic Rainfall)**
Mưa không rơi vào "nơi khô" nữa. Khi `g_cloud_reserve` nổ, mưa rơi xuống toàn bộ bản đồ một cách ngẫu nhiên. Trọng lực (Advection - EVO 66) sẽ tự kéo nước dồn về các ốc đảo trũng.

```c
            // Thay vì quét riêng, ta gộp xử lý Mưa và Biển vào 1 vòng duy nhất
            // ... (bên trong vòng for y=0..H, x=0..W của Pha 5)
            
            // Xử lý Biển (Viền)
            int is_edge_x = -(x == 0) | -(x == CAKKHU_W - 1);
            int is_edge_y = -(y == 0) | -(y == CAKKHU_H - 1);
            int is_ocean = is_edge_x | is_edge_y;
            
            // Biển bốc hơi mãnh liệt (Thẩm thấu qua màng Ectoplasm)
            int ocean_evap = SOLAR_EVAP_BASE & is_ocean;
            g_cloud_reserve += ocean_evap; // Tích mây từ biển

            // Xử lý Mưa: Rơi mù (Blind Rain) vào khu vực không phải biển
            // Sử dụng tọa độ bit-mix để tạo hạt mưa
            int pseudo_rand = ((x * 197) + (y * 223) + g_cloud_reserve) & 0xFF;
            // Mưa rơi rải rác (khoảng 25% diện tích)
            int is_raining_here = -(pseudo_rand < 64) & ~is_ocean;
            
            // Lượng mưa rơi
            int rain_drop = (rain_amount >> RAIN_SPREAD_SHIFT) & is_raining_here;
            int nxt_w = w_buffer[idx] + rain_drop;
            
            // Cytoproct: Phân hủy G ngoài biển (Giữ nguyên)
            // ...
            
            // Ép Biển luôn đầy (255)
            w_buffer[idx] = (zen_u8)((OCEAN_WATER_LEVEL & is_ocean) | ((nxt_w | -(nxt_w > 255)) & 0xFF) & ~is_ocean);
```

## 3. Xin Ý Kiến Người Đào Kênh

Với cách này:
- Biển sẽ cống hiến **phần lớn lượng hơi nước** cho hệ thống.
- Nước đi từ Viền (Màng Ectoplasm) bốc lên Mây → Mưa mù xuống Tâm (Endoplasm) → Chảy theo trọng lực (Advection) ra lại Viền, mang rác ra (Cytoproct). Đây chính là Không Bào Co Bóp của Paramecium.
- Tính tự trị branchless O(1) được duy trì tuyệt đối, không có "Chúa trời" can thiệp vào vị trí hạt mưa.

Anh xem qua bãi thử này xem đã khớp với thiết kế sinh học chưa nhé!
