# SANDBOX PROPOSAL: BHUMI TERRAIN (ĐẠI ĐỊA KHÔNG GIAN)

> **Mục tiêu:** Đưa khái niệm "Không Gian Đo Đếm Được" (Địa hình, Sông, Biển, Viền) vào Lò Phản Ứng PDEs (EVO-74) thông qua một màng vật lý tĩnh (`citta_bhumi.bin`).

## 1. Vấn đề hiện tại
Trong EVO-74, Citta chạy PDEs trên một lưới chân không phẳng lỳ. Toàn bộ Lục Địa, Biển Sâu, Đĩa Petri chỉ là lý thuyết trên giấy. Do không có lực cản môi trường (Permittivity), sóng âm và nhiệt lan tỏa vô hạn và đều đặn, làm mất đi tính "Sinh thái" của không gian.

## 2. Giải pháp (Branchless Terrain Modulation)
Chúng ta sẽ tạo ra một lớp màng thứ 6: **Bhumi (Đại Địa)**.
- `0`: Biển Sâu (Hút nhiệt, Hút âm triệt để)
- `1`: Lục Địa (Giữ nhiệt, Dội âm)
- `2`: Sông Suối (Truyền dẫn trung bình)
- `3`: Viền Đĩa Petri (Hố đen cách ly tuyệt đối)

Màng này được khởi tạo 1 lần duy nhất bởi `bardo_daemon.py` lúc Boot, sau đó `kamma_ca.c` sẽ đọc để điều chế hệ số Tiêu Tán (Decay) bằng Toán học Kẹp Bit tĩnh (O(1)).

---

## 3. RAW DIFF (Bản Nháp Code C++)

### File: `kaya/kaya_mmap_bridge.h`
```diff
  extern unsigned char *g_membrane_map;
  extern unsigned char *g_rupa_map;
  extern int g_mmap_retry_counter;
  extern unsigned char *g_telemetry_map;
  extern unsigned char *g_water_map;  // [EVO-66] Kênh W: Mạch Nước Ngầm
+ extern unsigned char *g_bhumi_map;  // [EVO-74+] Màng Đại Địa (Terrain)
```

### File: `kaya/kamma/kamma_ca.c`
```diff
  void kaya_kamma_ca_step() {
      long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
      long valid_w = -(((long)g_water_map != -1) & ((long)g_water_map != 0));
+     long valid_bhumi = -(((long)g_bhumi_map != -1) & ((long)g_bhumi_map != 0));
      
      static zen_u32 rgba_buffer[CAKKHU_W * CAKKHU_H];
      static zen_u8 w_buffer[CAKKHU_W * CAKKHU_H];
+     static zen_u8 bhumi_buffer[CAKKHU_W * CAKKHU_H]; // Fallback toàn Biển sâu
      
      zen_u32* rgba_mem = (zen_u32*)(((long)g_membrane_map & valid_mem) | ((long)rgba_buffer & ~valid_mem));
      zen_u8* w_mem = (zen_u8*)(((long)g_water_map & valid_w) | ((long)w_buffer & ~valid_w));
+     zen_u8* bhumi_mem = (zen_u8*)(((long)g_bhumi_map & valid_bhumi) | ((long)bhumi_buffer & ~valid_bhumi));

      for (int y = 0; y < CAKKHU_H; y++) {
          for (int x = 0; x < CAKKHU_W; x++) {
              int idx = y * CAKKHU_W + x;
              zen_u32 center = rgba_mem[idx];
              
              int r_c = center & 0xFF;         // Heat
              int g_c = (center >> 8) & 0xFF;  // Morphology
              int b_c = (center >> 16) & 0xFF; // Acoustic
              int a_c = (center >> 24) & 0xFF; // Radio
              int w_c = w_mem[idx];            // Power

+             // [GA-002] Đọc Hình Thái Không Gian (Bhumi)
+             int terrain = bhumi_mem[idx];
+             int is_sea   = -(terrain == 0); // Biển: Hút nhiệt/âm tàn bạo
+             int is_land  = -(terrain == 1); // Đất: Phản xạ, giữ nhiệt
+             int is_river = -(terrain == 2); // Sông: Trôi nhiệt
+             int is_wall  = -(terrain == 3); // Viền: Cách ly tuyệt đối
+             
+             // Hệ số Tiêu tán Địa hình (Terrain Decay Coefficients) - O(1) Branchless
+             int t_heat_decay = (is_sea & 50) | (is_land & 1) | (is_river & 5) | (is_wall & 100);
+             int t_acou_damp  = (is_sea & 20) | (is_land & 2) | (is_river & 5) | (is_wall & 100);

              int r_sum = (up & 0xFF) + (down & 0xFF) + (left & 0xFF) + (right & 0xFF);
              int b_sum = ((up >> 16) & 0xFF) + ((down >> 16) & 0xFF) + ((left >> 16) & 0xFF) + ((right >> 16) & 0xFF);

              // 1. Kênh R (Truyền Nhiệt)
              int laplacian_r = r_sum - (r_c << 2);
-             int new_r = r_c + (laplacian_r >> 2) - HEAT_DECAY;
+             int new_r = r_c + (laplacian_r >> 2) - t_heat_decay;
              new_r = (new_r | -(new_r > 255)) & 0xFF;
              new_r = new_r & -(new_r > 0);

              // 2. Kênh B (Sóng Âm)
-             int new_b = (b_sum >> 2) - ACOUSTIC_DAMP;
+             int new_b = (b_sum >> 2) - t_acou_damp;
              new_b = (new_b | -(new_b > 255)) & 0xFF;
              new_b = new_b & -(new_b > 0);
```

### File: `maya/bardo_daemon.py`
```diff
+     # [EVO-74+] Khởi tạo Bản Đồ Địa Hình (Bhumi Map)
+     bhumi_path = '/dev/shm/citta_bhumi.bin'
+     with open(bhumi_path, 'wb') as f:
+         # 0: Biển, 1: Lục Địa, 2: Sông, 3: Viền Đĩa Petri
+         b_data = np.zeros((MAP_H, MAP_W), dtype=np.uint8) 
+         
+         # Viền Đĩa Petri (Vách cách ly)
+         b_data[0,:] = 3; b_data[-1,:] = 3
+         b_data[:,0] = 3; b_data[:,-1] = 3
+         
+         # Lục Địa (Khối mảng ở giữa)
+         b_data[3:11, 3:11] = 1
+         
+         # Sông Suối (Đường cắt ngang)
+         b_data[6:8, :] = 2
+         
+         f.write(b_data.tobytes())
```

> **Lưu ý Thẩm định:** Anh vui lòng xem xét bản nháp này. Không gian sẽ trở nên đo đếm được. Biển sẽ dập tắt mọi sóng âm, còn Viền Đĩa sẽ hút cạn mọi rò rỉ nhiệt. Nếu anh đồng ý, hãy phản hồi chữ **"Merge"** để em chọc dao mổ vào Lõi C++!
