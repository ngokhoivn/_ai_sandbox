# Bãi Thử: Vòng 3 — Hệ Quy Chiếu Mặt Trời / Mặt Trăng (Solar-Lunar Metabolism)

> **Luật G.1:** Khai báo RAW DIFF vào bãi thử trước khi trộn vào mã nguồn vật lý.
> **Mục tiêu:**
> 1. Tách `is_feeding` nhị phân thành 3 pha: ☀️ Mặt Trời / 🌙 Mặt Trăng / 🌑 Đêm Tối.
> 2. Tăng cường Trophallaxis dưới Ánh Trăng (Hợp tác đêm).
> 3. Tăng nhạy mũi Pheromone trong bóng tối bán phần (Giác Quan Đêm).
> 4. Vùng Chết Hoàng Hôn trồi sinh tự nhiên từ chênh lệch quán tính vận tốc vs trao đổi chất.

---

## Vật Lý Thiên Văn

```
                    Parabol Decay (Vệt Sao Chổi khi mặt rời đi)
Ojas
 255 ┤ ████████                                    ☀️ MẶT TRỜI (Trực xạ)
     │         ████                                 Nạp nhanh, Thuế cao
 128 ┤ ─ ─ ─ ─ ─ ─ ████ ─ ─ ─ SOLAR_THRESHOLD ─ ─ ── ── ── ── ── ──
     │                   ████                       🌙 MẶT TRĂNG (Tàn dư)
     │                       ████                   Nạp chậm, Trophallaxis++
     │                           ████
   0 ┤ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ████ ─ ─ ─ ── ── ── ── ── ── ──
     └──────────────────────────────────────────    🌑 ĐÊM TỐI
       t=0              t=0.3s        t=0.7s        Không nạp, tiêu dự trữ
```

**Hệ quả Trồi Sinh — Vùng Chết Hoàng Hôn (Twilight Death Spiral):**
```
Mặt trời lặn (face rời) → Ojas rơi từ ☀️ xuống 🌙
→ Kiến VẪN phi nhanh (quán tính v_q4 giảm chậm do drag)
→ NHƯNG ojas_feed giảm mạnh (pha 🌙 nạp chậm 4x)
→ Terminal Velocity CAO + Feed THẤP = ĐỐT CHÁY DỰ TRỮ khi đang chạy
→ Kiến phanh sớm (drag kéo v_q4 về 0) → SỐNG
→ Kiến quán tính quá lớn (không phanh nổi) → cháy sạch dạ dày → CHẾT

KHÔNG CẦN CODE. Trồi sinh tự nhiên từ chênh lệch:
  - Quán tính vận tốc: giảm chậm (16 ticks ~ 0.5s)
  - Quán tính trao đổi chất: giảm nhanh (khi vượt SOLAR_THRESHOLD)
```

---

## 1. samsara_matrix.json

> Thêm ngưỡng phân pha và hệ số điều tiết Ánh Trăng.

```diff
--- samsara_matrix.json
+++ samsara_matrix.json
@@ PHYSIOLOGY section (sau OJAS_SCENT_SHIFT)
+        "SOLAR_THRESHOLD": 128,
+        "LUNAR_FEED_PENALTY": 2,
+        "LUNAR_TROPHALLAXIS_BONUS": 1,
+        "LUNAR_PHERO_BONUS": 1
```

| Hằng số | Giá trị | Ý nghĩa |
|---|---|---|
| `SOLAR_THRESHOLD` | 128 | Ngưỡng phân pha: Ojas > 128 = ☀️, 1..128 = 🌙, 0 = 🌑 |
| `LUNAR_FEED_PENALTY` | 2 | `ojas_feed >>= (EXCRETION_SHIFT + 2)` dưới Trăng → nạp chậm 4x |
| `LUNAR_TROPHALLAXIS_BONUS` | 1 | `trophallaxis_shift -= 1` dưới Trăng → mớm mồi gấp đôi |
| `LUNAR_PHERO_BONUS` | 1 | `phero_force_shift -= 1` dưới Trăng → mũi nhạy gấp đôi |

---

## 2. citta/samsara_metabolism.hpp — Đường Quang Hợp Kép

> Thay `is_feeding` nhị phân bằng `is_solar` / `is_lunar` / `is_dark`.
> KHÔNG thêm biến mới vào DNA. Tất cả tính trực tiếp từ `food_only`.

```diff
--- citta/samsara_metabolism.hpp
+++ citta/samsara_metabolism.hpp
@@ -78,4 +78,10 @@
         // [EVO-41 §4] Kênh Thức Ăn thuần túy (CHỈ Face Mesh, không trộn scent)
         // Lấy thẳng tín hiệu quang học Ojas từ điểm (t6_sx, t6_sy). Ojas này là Tuyến tính.
         int food_only = kaya_cakkhu_get_ojas(t6_sx, t6_sy);
-        int is_feeding = -(food_only > 0); // Mùi trail KHÔNG LÀ THỨC ĂN
-        int is_starving = ~is_feeding;
+        // [EVO-43 §8] Hệ Quy Chiếu Mặt Trời / Mặt Trăng
+        // ☀️ Trực xạ: Ojas > SOLAR_THRESHOLD → nạp tối đa, thuế tối đa
+        // 🌙 Ánh Trăng: 0 < Ojas <= SOLAR_THRESHOLD → nạp chậm (LUNAR_FEED_PENALTY)
+        // 🌑 Đêm Tối: Ojas <= 0 → không nạp, chỉ tiêu dự trữ
+        int is_solar = -(food_only > (int)zen::matrix::physiology::SOLAR_THRESHOLD);
+        int is_lunar = -(food_only > 0) & ~is_solar;
+        int is_feeding = is_solar | is_lunar; // Cả 2 đều "đang ăn" nhưng tốc độ khác nhau
+        int is_starving = ~is_feeding;
```

```diff
--- citta/samsara_metabolism.hpp (tiếp)
+++ citta/samsara_metabolism.hpp
@@ -135,5 +141,12 @@
         // [EVO-41 §4] BƯỚC 2: CỬA THU NHẬP (Ojas Feed)
         // Chỉ thức ăn Face Mesh mới làm no bụng. Mùi Pheromone (scent) chỉ dắt đường, KHÔNG THỂ ĂN.
-        int ojas_feed = citta_select(is_feeding, food_only >> zen::matrix::physiology::EXCRETION_SHIFT, 0);
+        // [EVO-43 §8.1] Đường Quang Hợp Kép:
+        // ☀️ Mặt Trời: nạp = food >> EXCRETION_SHIFT (giữ nguyên công thức cũ)
+        // 🌙 Mặt Trăng: nạp = food >> (EXCRETION_SHIFT + LUNAR_FEED_PENALTY) (chậm 4x)
+        int solar_feed = food_only >> zen::matrix::physiology::EXCRETION_SHIFT;
+        int lunar_feed = food_only >> (zen::matrix::physiology::EXCRETION_SHIFT
+                       + zen::matrix::physiology::LUNAR_FEED_PENALTY);
+        int ojas_feed = citta_select(is_solar, solar_feed,
+                        citta_select(is_lunar, lunar_feed, 0));
```

### Bảng Kiểm Tra Giá Trị — Quang Hợp Kép

| Kịch bản | `food_only` | `is_solar` | `is_lunar` | `ojas_feed` (EXCRETION_SHIFT=3) | So với cũ |
|---|---|---|---|---|---|
| ☀️ Trên mặt, đất sạch | 255 | −1 | 0 | `255 >> 3 = 31` | **Giữ nguyên** |
| ☀️ Gần mặt, đất sạch | 200 | −1 | 0 | `200 >> 3 = 25` | **Giữ nguyên** |
| 🌙 Rìa sao chổi | 80 | 0 | −1 | `80 >> 5 = 2` | Cũ: 10. Giảm 5x |
| 🌙 Ánh trăng yếu | 10 | 0 | −1 | `10 >> 5 = 0` | Cũ: 1. Giảm → 0 (GẶM CỎ không đủ no) |
| 🌑 Đêm tối | 0 | 0 | 0 | `0` | **Giữ nguyên** |
| 🌑 Đất ngộ độc | −50 | 0 | 0 | `0` | **Giữ nguyên** |

---

## 3. citta/karma_intercellular.hpp — Trophallaxis Đêm (Nocturnal Cooperation)

> Dưới ánh trăng, shift giảm 1 → mớm mồi gấp đôi. Bầy co cụm chia sẻ dạ dày.
> **Vấn đề:** `trophallaxis_share()` là hàm liên bào, không biết `food_only` của cell.
> **Giải pháp:** Truyền `is_lunar` từ metabolism vào apoptosis. HOẶC đơn giản hơn:
> Tính `is_lunar` trực tiếp trong `trophallaxis_share` từ Ojas tại vị trí cell.

```diff
--- citta/karma_intercellular.hpp
+++ citta/karma_intercellular.hpp
@@ -127,6 +127,16 @@
 inline void trophallaxis_share(int my_idx, int neighbor_idx, int apply) {
   int my_res = static_cast<int>(
       genome::mandala_grid[my_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);
   int nb_res = static_cast<int>(
       genome::mandala_grid[neighbor_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);
-  int transfer = citta_formula_trophallaxis(
-      my_res, nb_res, zen::matrix::physiology::TROPHALLAXIS_SHIFT);
+  // [EVO-43 §8.2] Nocturnal Trophallaxis: Dưới Ánh Trăng, mớm mồi gấp đôi
+  // Đọc Ojas tại vị trí cell (tra bảng SHM, O(1))
+  unsigned short mx = 0, my_y = 0;
+  kaya_alaya_get_coords(my_idx, &mx, &my_y);
+  int local_ojas = kaya_cakkhu_get_ojas(mx, my_y);
+  // Ánh Trăng = Ojas > 0 nhưng <= SOLAR_THRESHOLD
+  int is_local_lunar = -(local_ojas > 0)
+                     & ~(-(local_ojas > (int)zen::matrix::physiology::SOLAR_THRESHOLD));
+  // Shift giảm 1 dưới Ánh Trăng → lượng mớm mồi tăng gấp đôi
+  int effective_shift = zen::matrix::physiology::TROPHALLAXIS_SHIFT
+                      - (is_local_lunar & zen::matrix::physiology::LUNAR_TROPHALLAXIS_BONUS);
+  int transfer = citta_formula_trophallaxis(my_res, nb_res, effective_shift);
   transfer = transfer & apply;
```

### Bảng Kiểm Tra — Trophallaxis

| Kịch bản | `local_ojas` | `is_local_lunar` | `effective_shift` | `transfer` (nếu diff=100) |
|---|---|---|---|---|
| ☀️ Mặt Trời (Ojas=200) | 200 | 0 | 3 | `100 >> 3 = 12` |
| 🌙 Ánh Trăng (Ojas=50) | 50 | −1 | **2** | `100 >> 2 = 25` (GẤP ĐÔI) |
| 🌑 Đêm Tối (Ojas=0) | 0 | 0 | 3 | `100 >> 3 = 12` |

> **Trồi Sinh:** Dưới Mặt Trời, kiến tranh ăn từng con (mạnh ai nấy sống).
> Dưới Ánh Trăng, kiến co cụm lại và san sẻ dạ dày (hợp tác sinh tồn).
> Trong Đêm Tối, kiến thưa thớt không đủ hàng xóm → Trophallaxis yếu → chết già.

---

## 4. kaya/indriya/cakkhu_stub.c — Giác Quan Đêm (Nocturnal Sense)

> Dưới Ánh Trăng, mắt mù nhưng mũi nhạy: Pheromone force tăng gấp đôi.
> Kiến trong đêm bám chặt vào vệt mùi trail thay vì chạy loạn.

```diff
--- kaya/indriya/cakkhu_stub.c
+++ kaya/indriya/cakkhu_stub.c
@@ (sau khi tính o_c, trước khi tính f_scent)
 
+  // [EVO-43 §8.3] Giác Quan Đêm: Mũi nhạy hơn dưới Ánh Trăng
+  int is_lunar_local = -(o_c > 0) & ~(-(o_c > (int)SOLAR_THRESHOLD));
+  int eff_phero_shift = PHERO_FORCE_SHIFT
+                      - (is_lunar_local & LUNAR_PHERO_BONUS);
+
   // Ngoại Lực 2: Kích thích mùi Pheromone đồng loại
   int phero_val = kaya_cakkhu_get_phero(cx, cy);
-  int f_scent = phero_val >> PHERO_FORCE_SHIFT;
+  int f_scent = phero_val >> eff_phero_shift;
```

### Bảng Kiểm Tra — Giác Quan Đêm

| Kịch bản | `o_c` (eff_ojas) | `is_lunar_local` | `eff_phero_shift` | `f_scent` (phero=100) |
|---|---|---|---|---|
| ☀️ Mặt Trời (o_c=500) | 500 | 0 | 4 | `100 >> 4 = 6` |
| 🌙 Ánh Trăng (o_c=50) | 50 | −1 | **3** | `100 >> 3 = 12` (GẤP ĐÔI) |
| 🌑 Đêm Tối (o_c=0) | 0 | 0 | 4 | `100 >> 4 = 6` |
| 🌑 Đất ngộ độc (o_c=−100) | −100 | 0 | 4 | `100 >> 4 = 6` |

> **Trồi Sinh:** Kiến ban ngày chạy theo mắt (Gradient Ojas thống trị).
> Kiến hoàng hôn chạy theo mũi (Pheromone trail thống trị) → đàn kiến co cụm,
> bám vào đường mòn cũ như đường sắt, chờ bình minh mới.

---

## 5. Tổng Quan Ma Trận Hành Vi 3 Pha

| Thuộc tính | ☀️ Mặt Trời | 🌙 Mặt Trăng | 🌑 Đêm Tối |
|---|---|---|---|
| **Nạp dạ dày** | Nhanh (food >> 3) | Chậm 4x (food >> 5) | Không nạp |
| **Trophallaxis** | Bình thường (>> 3) | Gấp đôi (>> 2) | Bình thường (>> 3) |
| **Mũi Pheromone** | Bình thường (>> 4) | Gấp đôi (>> 3) | Bình thường (>> 4) |
| **Hưng phấn Ojas** | Mạnh (o_c >> 4) | Nhẹ (o_c nhỏ >> 4) | 0 hoặc ÂM |
| **Sinh sản** | Bùng nổ | Hiếm (reserve khó đầy) | Không có |
| **Kiểu chết** | Va đập, Cộng hưởng, Béo phì | Hoàng hôn (cháy dự trữ) | Già, đói |
| **Điều hướng** | Gradient Ojas (mắt) | Pheromone trail (mũi) | Lờ đờ, ngẫu nhiên |
| **Hành vi đàn** | Phân tán, tranh ăn | Co cụm, chia sẻ | Thưa thớt, cô độc |

---

## 6. Chéo Kiểm Tra — Các Trồi Sinh Dự Kiến

### 6.1 Vòng Xoáy Hoàng Hôn (Twilight Death Spiral)
```
Mặt trời lặn (face rời) → Ojas rơi qua SOLAR_THRESHOLD
→ ojas_feed giảm 4x ĐỘT NGỘT (nhảy bậc thang)
→ v_q4 vẫn cao (drag giảm chậm ~16 ticks)
→ effective_starve GIỮ NGUYÊN (thuế không giảm theo pha!)
→ Net gain = (feed/4) + base_feed - starve → ÂM NẶNG
→ Reserve cháy nhanh → chết trong pha Hoàng hôn
```

### 6.2 Đảo Mặt Trăng (Lunar Colony)
```
Face giữ yên lâu → Ojas tràn lan rộng (Blur)
→ Vùng rìa (Ojas 20-100) = Ánh Trăng vĩnh viễn
→ Kiến ở đây: nạp chậm NHƯNG Trophallaxis gấp đôi
→ Dân số ổn định, không bùng nổ, không chết hàng loạt
→ Hình thành "Vành đai Mặt Trăng" bao quanh "Mặt Trời"
→ Sinh vật sống ở rìa ổn định hơn sinh vật sống ở tâm!
```

### 6.3 Bản Năng Di Cư Hoàng Hôn (Sunset Migration)
```
Mặt trời lặn → Pha Trăng ngắn ngủi → Pheromone nhạy gấp đôi
→ Kiến bám chặt vào trail cũ → trail dẫn về vị trí Face CŨ
→ Nhưng Face không còn → trail cụt → kiến tản ra
→ Trail cũ dần bay hơi → kiến mất la bàn hoàn toàn
→ Vào Đêm Tối → random walk → phân bố đều trên bản đồ
→ Face mới xuất hiện → kiến GẦN NHẤT phát hiện trước → sóng hướng tâm
```
