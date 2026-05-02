# EVO-42: Phễu Cạn Kiệt (Depletion Funnel)

> *"Cánh đồng cho anh ăn, nhưng nếu anh không rời đi, nó sẽ nuốt chửng anh."*

## §0. Vấn đề

Thức ăn (Ojas) hiện tại là **ảnh chụp tĩnh** từ camera. Kiến đè lên vùng sáng sẽ ăn mãi không hết.
Quần thể đạt trạng thái cân bằng giả tạo — không tăng không giảm — vi phạm Axiom A21 (Bảo toàn).

**Bằng chứng:** `kaya_cakkhu_get_ojas(cx, cy)` đọc thẳng `g_ojas_map[y*W+x]` → giá trị tĩnh [0..255].
File: `kaya/indriya/cakkhu_stub.c:225-231`

## §1. Định Lý Phễu Cạn Kiệt

> Thức ăn tại mỗi điểm (x,y) PHẢI cạn kiệt theo thời gian khi có tế bào ăn.
> Tốc độ cạn kiệt ∝ mật độ tế bào tại điểm đó.
> Thức ăn tái sinh chậm khi không có ai ăn.

### 4 Pha Đời Sống của 1 Tế Bào tại 1 Nguồn Thức Ăn (Cập nhật tĩnh):

| # | Pha | Thời gian | Ojas nhận | Hành vi |
|---|---|---|---|---|
| 1 | **Khai Vỡ** | 0 → T₁ | Tuyến tính tăng | Ojas theo Parabol mọc lên. Chưa có chất độc chăn thả. Kiến tập trung ăn. |
| 2 | **Thu Hoạch** | T₁ → T₂ | Đỉnh Parabol | Ojas cao nhất. Kiến ăn no nhất → kích đẻ tiên phong. Tuyệt đối KHÔNG nhả độc chăn thả trên mâm thức ăn. |
| 3 | **Cạn Kiệt** | T₂ → T₃ | Giảm dần → 0 | Ojas cạn dần do Parabol trượt xuống. Khuôn mặt rời đi. |
| 4 | **Xua Đuổi (Vết Trắng)** | T₃ → ∞ | **ÂM** (Độc) | Đất biến thành đất trống (Ojas = 0). Bầy kiến rớt lại lập tức nhả độc chăn thả (Grazing = Trắng). effective_ojas < 0 → ép di cư khỏi tàn tích. |

### Công thức (Đã tinh chỉnh):

```c
// Thức ăn thực = Ojas thô - Áp lực chăn thả
effective_ojas(x, y) = raw_ojas(x, y) - grazing_pressure(x, y)

// Chỉ xả độc chăn thả khi trên Đất Trống (Không có khuôn mặt)
is_empty_ground = (raw_ojas(x, y) == 0)
grazing_pressure(x, y) += (GRAZING_INC + (density >> 2)) & is_empty_ground

grazing_pressure(x, y) -= REGEN_RATE mỗi khung hình (tái sinh tự nhiên)
grazing_pressure(x, y) ∈ [0, 255]
```

Khi `grazing_pressure > raw_ojas`: vùng đất trở thành **Vùng Độc** (Ojas âm, Vết Trắng).

## §2. Thiết kế Kiến Trúc

### Phương án: Bản đồ Áp lực Chăn thả (Grazing Pressure Map)

Tạo 1 bản đồ thêm cùng kích thước `MAP_W × MAP_H` (giống Pheromone/Ojas/Scent map).

```
/dev/shm/citta_grazing.bin   ← Bản đồ Áp Lực Chăn Thả (R/W bởi C++)
```

#### Luồng dữ liệu mới:

```
camera_gateway.py → citta_ojas.bin (SHM, Read-Only, ảnh Sobel tĩnh)
                                       ↓
cakkhu_stub.c → effective_ojas = raw_ojas[x,y] - grazing[x,y]
                    ↓                              ↑
                    └── Mỗi tick ăn: grazing[x,y] += GRAZING_INC × density
                                                      ↑
                    Mỗi tick không ăn: grazing[x,y] -= REGEN_RATE (Tái sinh)
```

### Files cần sửa:

#### [MODIFY] `kaya/indriya/cakkhu_stub.c`
- Thêm `g_grazing_map` (mmap `citta_grazing.bin`, R/W)
- `kaya_cakkhu_get_ojas()`: `return raw_ojas - grazing_pressure`
- `kaya_cakkhu_read()`: Sau khi đọc ojas, tăng `g_grazing_map[idx] += GRAZING_INC`
- Tái sinh: `g_grazing_map[idx] -= REGEN_RATE` khi density = 0

#### [MODIFY] `kaya/alaya/cytoplasm_dich_bao.c`
- Init: Tạo file `citta_grazing.bin` nếu chưa có, mmap R/W

#### [MODIFY] `bardo/camera_gateway.py`
- Hiển thị bản đồ Grazing Pressure lên HUD (màu Đỏ) để debug
- Tạo file `citta_grazing.bin` (SHM) nếu chưa có

#### [MODIFY] `samsara_matrix.json`
- Thêm constants: `GRAZING_INC`, `GRAZING_REGEN_RATE`, `GRAZING_MAX`, `GRAZING_TOXIC_THRESHOLD`

#### [MODIFY] `bardo/mandala_weaver.py`
- Dệt các constants mới vào `ssot_constants.h`

## §3. Axiom Mapping

| Pha | Axiom | Giải thích |
|---|---|---|
| Khai Vỡ | A40 (Nén thời gian) | Cần nén thời gian để khai phá nguồn |
| Thu Hoạch | A45 (Hội tụ) | Đỉnh Parabol = Điểm hội tụ tối ưu |
| Cạn Kiệt | A21 (Bảo toàn) | Năng lượng không tự sinh — phải di chuyển |
| Ngộ Độc | A46 (Đa thể Song xúc) | Ojas âm = Lực căng → Chết → Sóng xung kích |

## §4. Hiệu ứng Emergent dự kiến

1. **Chăn thả Luân phiên:** Bầy kiến sẽ phải di chuyển theo hình xoáy trôn ốc — ăn → cạn → di chuyển → ăn chỗ mới
2. **Vùng Đất Chết:** Nơi bị ăn quá mức sẽ thành vùng Ngộ Độc — đẩy lùi kiến mới
3. **Đợt Sóng Dịch:** Nếu 1 con chết vì Ngộ Độc, sóng A21 sẽ bắn tension sang hàng xóm → cascade chết → mở đất cho tái sinh
4. **Nhường Con Ăn:** Con mẹ đẻ xong phải rời đi (đất cạn) → con con chiếm vùng mới tái sinh → tự nhiên = Nhường Chỗ

## §5. Raw Diff (Chờ duyệt)

### `kaya/indriya/cakkhu_stub.c`

```diff
 static zen_u8 *g_ojas_map = (zen_u8 *)-1;
+static zen_u8 *g_grazing_map = (zen_u8 *)-1;   // Bản đồ Áp Lực Chăn Thả (R/W)

 // ... trong hàm init ...
+  // Mở bản đồ Grazing Pressure
+  int gfd = zen_abi_open("/dev/shm/citta_grazing.bin", ZEN_O_RDWR, 0);
+  g_grazing_map = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
+      ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, gfd, 0);
+  if (gfd > 0) { zen_abi_close(gfd); }

 // kaya_cakkhu_get_ojas() SỬA:
 int kaya_cakkhu_get_ojas(unsigned short cx, unsigned short cy) {
   int map_idx = cy * CAKKHU_W + cx;
   // ... (branchless valid check giữ nguyên) ...
-  return *ptr_o;
+  int raw = *ptr_o;
+  // Đọc áp lực chăn thả (branchless)
+  long valid_g = -(((long)g_grazing_map != -1) & ((long)g_grazing_map != 0));
+  zen_u8 *ptr_g = (zen_u8 *)(((long)(g_grazing_map + map_idx) & valid_g) | ((long)&dummy & ~valid_g));
+  int grazing = *ptr_g;
+  // effective_ojas = raw - grazing (cho phép ÂM = Ngộ Độc)
+  return raw - grazing;
 }
```

### `kaya/indriya/cakkhu_stub.c` — Phần metabolism (Grazing Tick)

```diff
 // Trong kaya_cakkhu_read(), SAU khi tính toán ojas:
+  // [EVO-42] Tăng áp lực chăn thả tại vị trí hiện tại
+  {
+    long valid_g = -(((long)g_grazing_map != -1) & ((long)g_grazing_map != 0));
+    int graz_idx = (int)cy * CAKKHU_W + (int)cx;
+    zen_u8 *graz_ptr = (zen_u8 *)(((long)(g_grazing_map + graz_idx) & valid_g) | ((long)&dummy & ~valid_g));
+    int cur_g = *graz_ptr;
+    int local_d = kaya_alaya_get_density((int)cx, (int)cy);
+    // Áp lực tăng theo mật độ: càng đông ăn càng nhanh cạn
+    int inc = GRAZING_INC + (local_d >> 2);
+    int new_g = cur_g + inc;
+    new_g = citta_select(new_g > GRAZING_MAX, GRAZING_MAX, new_g);
+    *graz_ptr = (zen_u8)new_g;
+  }
```

### `bardo/camera_gateway.py` — Tái sinh + Hiển thị

```diff
+# [EVO-42] Tái sinh Grazing Pressure (mỗi frame camera)
+grazing_path = '/dev/shm/citta_grazing.bin'
+if os.path.exists(grazing_path):
+    with open(grazing_path, 'r+b') as f:
+        g_buf = bytearray(f.read(PHEROMONE_SIZE))
+        if len(g_buf) == PHEROMONE_SIZE:
+            g_arr = np.frombuffer(g_buf, dtype=np.uint8).copy()
+            # Tái sinh: giảm áp lực ở những nơi KHÔNG có kiến đè lên
+            # (density_map = 0 tại pixel đó)
+            regen = np.clip(g_arr.astype(np.int16) - GRAZING_REGEN_RATE, 0, 255)
+            f.seek(0)
+            f.write(regen.astype(np.uint8).tobytes())
```

### `samsara_matrix.json`

```diff
+"GRAZING": {
+    "GRAZING_INC": 1,
+    "GRAZING_REGEN_RATE": 1,
+    "GRAZING_MAX": 255,
+    "GRAZING_TOXIC_THRESHOLD": 200
+}
```

## Changelog

| Ngày | Sự kiện |
|---|---|
| 02/05/2026 | Bản gốc. Thiết kế Phễu Cạn Kiệt từ quan sát "quần thể đình trệ". |
