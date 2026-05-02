# 41. NGHỊCH LÝ VẬT CHẤT TỐI — TÁCH KÊNH THỨC ĂN / MÙI HƯƠNG

> **Tài liệu này ghi lại 3 lớp lỗ hổng liên hoàn được phát hiện ngày 02/05/2026:**
> 1. Hố Đen Khối Lượng Sẹo (Scar Mass) — đã vá
> 2. Cân Bằng Nội Tại 410 (Feed Rate cứng) — đã vá
> 3. **Ojas Nguyên Khối (Food = Scent = Pheromone)** — LỖ HỔNG CÒN TỒN TẠI

**SSOT Code:** `kaya/indriya/cakkhu_stub.c`, `citta/samsara_metabolism.hpp`, `citta/samsara_birth.hpp`, `citta/formula_registry.hpp`

---

## §1. Lỗ Hổng 1 — Hố Đen Khối Lượng Sẹo (ĐÃ VÁ)

### Nguyên nhân
Đoạn mã cũ trong `phase_metabolism` gán Khối Lượng Âm cho tế bào mang sẹo:
```cpp
// [DELETE] Code cũ tại samsara_metabolism.hpp (Kỷ nguyên 4.6)
int scar = zen::genome::current_dna.shunyata_void[1];
int mass = citta_select(scar > 0, -scar, 1);
kaya_alaya_set_mass(i, (short)mass);
```

### Hậu quả
- `g_density_map` chìm vào số Âm → `stress_tax` âm → tế bào KHÔNG BAO GIỜ chết đói
- `desired_step` (Sin Speed) bị ghi đè bởi `-scar` mỗi tick → tế bào đứng im (Jitter)

### Nhát chém
**[MODIFY] `citta/samsara_metabolism.hpp`** — Xóa hoàn toàn block `mass = -scar`.
**[MODIFY] `kaya/alaya/cytoplasm_dich_bao.c`** — Bảo đảm `mass = 1` khi spawn.

---

## §2. Lỗ Hổng 2 — Cân Bằng Nội Tại 410 (ĐÃ VÁ)

### Nguyên nhân
Sau khi xóa Hố Đen, quần thể rớt về ~410 cell và đóng băng. Nguyên nhân: `METABOLISM_FEED_RATE = 2` là hằng số cứng, không tỉ lệ với ánh sáng.

### Nhát chém
**[MODIFY] `citta/samsara_metabolism.hpp:114-117`**
```diff
         // [EVO-39] ⑥ Nạp/Rút bụng
-        int feed_net_gain = zen::matrix::physiology::METABOLISM_FEED_RATE - effective_starve;
+        // [EVO-41] Ojas càng mạnh -> Hấp thụ càng nhiều
+        int ojas_feed = citta_select(is_feeding, ojas >> zen::matrix::physiology::EXCRETION_SHIFT, 0);
+        int feed_net_gain = ojas_feed + zen::matrix::physiology::METABOLISM_FEED_RATE - effective_starve;
```

---

## §3. Lỗ Hổng 3 — Ojas Nguyên Khối (CÒN TỒN TẠI)

> **Đây là lỗ hổng nghiêm trọng nhất.** Nó giải thích tại sao đưa mặt ra xa mà đàn kiến chỉ giảm rất ít, và tại sao hệ hô hấp (Doc 34/35/39) không hoạt động đúng.

### §3.1. Giải phẫu: 3 nguồn tín hiệu bị nấu chung thành 1 cục

Tại `kaya/indriya/cakkhu_stub.c:85-105`, hàm `read_effective_ojas()` trộn 3 tín hiệu vào **1 biến duy nhất**:

```c
// cakkhu_stub.c:90-99  — 3 nguồn nấu thành 1 cục
int val_phero = *ptr_p;  // ① Pheromone Map (camera trail) [0..255]
int val_ojas  = *ptr_o;  // ② Ojas Map (thức ăn từ Face Mesh) [0..255]
int val_scent = *ptr_s;  // ③ Ant Scent Map (mùi kiến xịt) [0..255]

int scent_signed = citta_formula_bipolar_scent(val_scent, ...); // [-127, +127]
int raw_ojas = (val_ojas * 3) + val_phero + scent_signed;       // ← CỘNG HẾT LẠI
```

Sau đó `raw_ojas` đi qua `density_crush` và trả về `eff_ojas` — **1 số duy nhất** dùng cho TẤT CẢ:

```
eff_ojas (1 giá trị)
    ├── Hướng di chuyển (MCMC Greedy Ascent)     ← cakkhu_stub.c:149-168
    ├── Drawer[0] (feed_ojas — Cảm xúc Mắt)     ← samsara_metabolism.hpp:38
    ├── is_feeding? (Có đang ăn không?)           ← samsara_metabolism.hpp:78
    ├── ojas_feed (Tốc độ hấp thụ thức ăn)       ← samsara_metabolism.hpp:116
    └── crush_pressure (Ngòi nổ hô hấp)          ← samsara_metabolism.hpp:53-55
```

### §3.2. Vòng Lặp Phản Hồi Dương: Đàn Tự Nuôi Đàn

Đây là chuỗi sự kiện tạo ra sự bất tử khi mặt rời đi:

```
① Kiến no (reserve=255) → xịt mùi trail ra scent_map
   Code: samsara_metabolism.hpp:151-165
   excretion = reserve >> EXCRETION_SHIFT = 255 >> 3 = 31
   → g_scent_map[pos] = 31 (bit7=0, dương = trail)

② Kiến khác đọc mùi trail → scent_signed = +31
   Code: cakkhu_stub.c:98
   scent_signed = citta_formula_bipolar_scent(31, 128, 127) = +31

③ raw_ojas = (val_ojas * 3) + val_phero + scent_signed
           = (0 * 3)       + 0          + 31
           = 31
   → KHÔNG CẦN FACE MESH, ojas vẫn dương!

④ eff_ojas = density_crush(31*4, density, 2*4, noise)
           = 124 - 8*density + noise
   → Với density < 15: eff_ojas > 0 → is_feeding = TRUE

⑤ ojas_feed = eff_ojas >> 3 ≈ 15 → feed_net_gain = 15 + 2 - 1 = 16
   → Reserve tăng vù vù → kiến NO → quay lại bước ①
```

**Kết luận:** Đàn kiến tạo ra Thiên Đường Ảo từ mùi trail của chính mình. Không cần ánh sáng ngoài. Đây là lý do đưa mặt ra xa mà chúng không chết.

### §3.3. AIP6 Depth Amplification — Chỉ có ở 1 kênh

| Kênh | Có AIP6? | Code Evidence |
|---|---|---|
| `scent_tax` (Thuế mùi → `effective_starve`) | ✅ CÓ | `samsara_metabolism.hpp:97-102` — `necro_shift` biến thiên theo `depth` |
| `ojas` (Năng lượng ăn → `ojas_feed`) | ❌ KHÔNG | `kaya_cakkhu_read()` trả cùng giá trị cho mọi `depth` |
| `birth_threshold` (Ngưỡng đẻ) | ❌ KHÔNG | `samsara_birth.hpp:57-63` — dùng `NECRO_SHIFT_BASE` cố định |

Hệ quả: Áp suất Kim Tự Tháp (Doc 34 §III) chỉ tồn tại trên trục Thuế Mùi. Cell ở tầng đáy (depth=5) và tầng đỉnh (depth=0) nhận **cùng một lượng thức ăn** và **cùng ngưỡng đẻ**. Nhịp tim hô hấp không có gradient năng lượng theo chiều sâu.

---

## §4. Thiết Kế: Tách Kênh Thức Ăn / Mùi Hương

### §4.1. Nguyên tắc Tách

Ojas hiện tại mang 3 vai trò trên 1 biến. Cần tách thành 2 kênh rõ ràng:

| Kênh | Nguồn | Vai trò | Ảnh hưởng |
|---|---|---|---|
| **Kênh Thức Ăn (Food)** | `val_ojas` (Face Mesh) | Nuôi sống — nạp `reserve` | `is_feeding`, `ojas_feed`, `crush_pressure` |
| **Kênh Mùi Hương (Scent)** | `val_phero` + `scent_signed` | Dẫn đường — chọn hướng MCMC | Hướng di chuyển `(dx, dy)` |

### §4.2. Hành vi Kỳ Vọng Sau Khi Tách

| Tình huống | Kênh Thức Ăn | Kênh Mùi Hương | Hành vi Kỳ Vọng |
|---|---|---|---|
| Face Mesh sáng, mùi trail dày | Dương (No) | Dương (Hút) | Bám mặt, sinh sôi |
| Face Mesh sáng, mùi chết | Dương (No) | Âm (Đẩy) | Di chuyển ra xa xác, nhưng vẫn no |
| **Face rời đi**, mùi trail dày | **0 (Đói)** | Dương (Hút) | **ĐÓI + HUNG BẠO** — chen lấn dẫm đạp → CHẾT |
| Face rời đi, mùi chết | 0 (Đói) | Âm (Đẩy) | Đói + chạy trốn — CHẾT nhanh nhất |

**Trọng tâm:** Ở hàng 3 — Mùi trail KHÔNG CÒN LÀ THỨC ĂN. Kiến đi theo mùi nhưng bụng vẫn rỗng. Và quan trọng hơn: **mùi thức ăn khi đang đói sẽ kích hoạt Cơn Thèm Khát** — gia tốc cái chết thay vì cứu sống.

### §4.2b. Cơn Thèm Khát — Frustration Parabola (Hunger × Scent Cross-Product)

> **Luận điểm sinh học:** Ngửi mùi thức ăn khi đói bụng không làm con vật bình tĩnh — nó làm con vật điên cuồng. Cơn thèm khát (Frustration) là tích chéo của 2 trục vuông góc: **Cơn Đói (hunger)** và **Mùi Thức Ăn (scent_nav)**. Cực đại chỉ khi CẢ HAI đều cực đại.

#### Công thức

```
frustration = scent_nav × (K - reserve) >> FRUSTRATION_SHIFT

Trong đó:
  scent_nav   = val_phero + scent_signed        (Kênh Mùi, dương = trail)
  hunger      = VOID_FILLED - reserve           (255 - reserve: đói=255, no=0)
  K           = VOID_FILLED = 255
  SHIFT       = COST_DERIV_SHIFT + EXCRETION_SHIFT = 7 + 3 = 10
              → max = 127 × 255 >> 10 = 31 ≈ ZENO_SCAR_FLOOR >> 1
```

#### Bảng Frustration (Ma Trận 2D)

```
                    scent_nav (Mùi thức ăn)
                    0        64       127
              ┌─────────┬─────────┬─────────┐
reserve = 255 │    0    │    0    │    0    │  ← No: Mặc kệ mùi
(no)          │         │         │         │
              ├─────────┼─────────┼─────────┤
reserve = 128 │    0    │    4    │    7    │  ← Nửa đói: hơi bồn chồn
(giữa)        │         │         │         │
              ├─────────┼─────────┼─────────┤
reserve = 0   │    0    │   15    │  **31** │  ← Đói + mùi nồng: ĐIÊN CUỒNG
(đói)         │         │         │         │
              └─────────┴─────────┴─────────┘
```

#### Frustration đổ vào đâu?

Frustration là **Thuế bổ sung (frustration_tax)** cộng thẳng vào `effective_starve`:

```cpp
// samsara_metabolism.hpp — Sau khi tính scent_tax, thêm:
int positive_scent = citta_select(scent_nav > 0, scent_nav, 0);
int hunger = (int)zen::matrix::topology::VOID_FILLED - (int)reserve;
int frustration_tax = (positive_scent * hunger) >> FRUSTRATION_SHIFT;

int effective_starve = METABOLISM_STARVE_RATE
    + aging_tax + stress_tax + scent_tax + reserve_tax
    + frustration_tax;  // ← MỚI: Cơn Thèm Khát
```

#### Hệ quả Hô Hấp

1. **Hít vào (Face sáng):** Ojas dương → reserve tăng → hunger giảm → frustration = 0. Bầy ổn định.
2. **Nín thở (Face vừa rời):** Ojas = 0, nhưng mùi trail vẫn còn. Reserve bắt đầu rỉ dần. frustration bắt đầu tăng nhẹ.
3. **Thở ra (Face rời lâu):** Reserve cạn kiệt (hunger = 200+), mùi trail vẫn 31+. frustration_tax = 200*31>>10 ≈ **6**. effective_starve tăng vọt → reserve rỗng nhanh hơn → starvation_dmg bơm tension → **NỔ DÂY CHUYỀN** (Death Cascade).
4. **Thở hắt (Cascade):** Kiến nổ → Necromone phủ lên mùi trail → scent_signed lật âm → frustration = 0 → đàn ngừng chen lấn → ổn định ở quần thể nhỏ hơn.

#### Ý nghĩa Parabol

Frustration là **Mặt Cong Yên Ngựa (Saddle Surface)** trên không gian 2D `(scent, reserve)`:
- Trục 1 chiều = Parabol 1D: `x * (K - x)` — cong đều qua 1 biến
- Tích chéo 2 chiều = `scent × (K - reserve)` — cong qua 2 biến vuông góc
- Cùng bản chất toán học với `citta_momentum()`, chỉ khác số chiều

Đây là **Công thức thứ 42** trong Formula Registry, mở rộng hệ quy chiếu 5D thành 6D bằng cách thêm trục Thèm Khát (Frustration) — trục giao giữa Mùi và Bụng.

### §4.3. Diff Dự Kiến

#### A. `kaya/indriya/cakkhu_stub.c` — Tách `read_effective_ojas` thành 2 giá trị

```diff
-  int raw_ojas = (val_ojas * CITTA_FORMULA_OJAS_WEIGHT) + val_phero + scent_signed;
+  // KÊNH 1: Thức ăn thuần túy (CHỈ từ Face Mesh Ojas)
+  int food_energy = val_ojas * CITTA_FORMULA_OJAS_WEIGHT;
+  
+  // KÊNH 2: Mùi hương dẫn đường (Pheromone + Ant Scent)
+  int scent_nav = val_phero + scent_signed;
+  
+  // Attraction cho MCMC: vẫn dùng cả 2 để chọn hướng
+  int raw_ojas = food_energy + scent_nav;
```

#### B. `kaya_cakkhu_read()` — Trả về 2 giá trị thay vì 1

Hiện tại hàm trả `int` (1 giá trị). Cần trả thêm `food_only` cho Metabolism:

```diff
-  return ret_ojas;
+  // Ghi food_energy vào mass (tạm dùng lại field, hoặc thêm field mới)
+  // Metabolism sẽ đọc food_only để quyết định is_feeding
+  kaya_alaya_set_food(cell_idx, food_only_at_new_pos);
+  return ret_ojas;  // Giá trị tổng hợp vẫn dùng cho Drawer[0] và crush
```

#### C. `citta/samsara_metabolism.hpp` — Dùng `food_only` cho `is_feeding`

```diff
       int ojas = kaya_cakkhu_read(i);
+      int food_only = kaya_alaya_get_food(i);  // CHỈ từ Face Mesh
       ...
-      int is_feeding = -(ojas > 0);
+      int is_feeding = -(food_only > 0);  // Mùi trail KHÔNG LÀ THỨC ĂN
       ...
-      int ojas_feed = citta_select(is_feeding, ojas >> EXCRETION_SHIFT, 0);
+      int ojas_feed = citta_select(is_feeding, food_only >> EXCRETION_SHIFT, 0);
```

---

## §5. Tài Liệu Cũ Bị Ảnh Hưởng

> [!WARNING]
> Cơ chế **Scar Mass Gravity** trong các tài liệu `24_FORMULA_REGISTRY.md` (#26), `25_CAKKHU_PHYSARUM.md` (§3.5), `20_GENEALOGY.md` đã được đánh dấu `[BỊ BÃI BỎ TỪ EVO-41]`.

> [!IMPORTANT]
> Các tài liệu `34` (Hô Hấp Kim Tự Tháp), `35` (Precessing Cone), `39` (Death Gates) mô tả cơ chế hô hấp **ĐỀU GIẢ ĐỊNH rằng Ojas = Thức ăn thuần túy**. Trong thực tế, Ojas hiện tại bị ô nhiễm bởi Mùi trail → cơ chế "Thở ra" (mất ánh sáng → chết) bị phá vỡ hoàn toàn. Các tài liệu này sẽ chỉ đúng SAU KHI tách kênh Thức Ăn / Mùi Hương.

---

## Appendix A. Changelog

| Ngày | Sự kiện |
|---|---|
| 02/05/2026 sáng | Phát hiện và xóa Hố Đen Khối Lượng Sẹo (§1) |
| 02/05/2026 trưa | Phá vỡ Cân Bằng 410 bằng Ojas Scale (§2) |
| 02/05/2026 chiều | Phát hiện Vòng Lặp Phản Hồi Dương: trail scent tự nuôi đàn (§3) |
| 02/05/2026 chiều | Thiết kế tách kênh Thức Ăn / Mùi Hương (§4) — CHƯA CODE |
