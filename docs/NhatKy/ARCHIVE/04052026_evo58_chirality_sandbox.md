# Lò Bãi Thử EVO-59: Time Chirality & Lưỡi Hái Nhị Phân Cuối Cùng
> **Ngày:** 04/05/2026
> **Mục tiêu:** Áp dụng "Bất đối xứng thời gian" (`~theta`) để thanh trừng biến `sex` khỏi toán học cốt lõi. Chuẩn bị quy tiên Trail/Necro thành 1 Scent duy nhất.

> [!WARNING]
> **Peer Review nội bộ (Opus, 04/05/2026):** 5 lỗ hổng đã phát hiện và vá.
> - L1: Thiếu hàm `courtship_emit` trong kế hoạch xóa
> - L2: Thiếu caller sites (3 file phải sửa theo)
> - L3: Tràn int32 khi XOR toàn bộ 32 bit
> - L4: Nguồn gốc `chirality` chưa xác định
> - L5: §3 (Quy tiên Trail/Necro) phải tách EVO riêng

---

## 1. Bản Chất Toán Học (The Math)

Để lật ngược thời gian (`~theta`) có ý nghĩa, hàm sóng không thể đối xứng (như hình Sin). Nó phải là **Dao động Hồi phục (Relaxation Wave - Van der Pol)**.

Chúng ta sẽ tạo ra một hàm giọt nước bằng Đại số Bitwise đơn giản: **Parabola lệch**.

### [RAW DIFF] `citta/prajna_ganita.hpp` (Đề xuất)
```diff
+ // =========================================================================
+ // TIME CHIRALITY & RELAXATION OSCILLATOR (EVO-59)
+ // =========================================================================
+ 
+ // Hàm Dao động Hồi phục (Hình giọt nước / Bất đối xứng)
+ // Nếu quét xuôi (Chirality=0): Tích tụ siêu chậm, vọt lên cuối cùng (Nam - Phóng tinh)
+ // Nếu quét ngược (Chirality=1): Tích tụ cực nhanh, thoái trào chậm (Nữ - Thai kỳ)
+ //
+ // [L3 FIX] Mask & 0xFF TRƯỚC KHI bình phương để tránh tràn int32.
+ // theta ∈ [0..255], chirality ∈ {0, 1}
+ // Khi chirality=0: phase = theta (xuôi)
+ // Khi chirality=1: phase = theta ^ 0xFF = 255 - theta (ngược)
+ static inline int32_t citta_relaxation_wave(int32_t theta, int32_t chirality) {
+     // [L3 FIX] -chirality tạo mask 0x00000000 hoặc 0xFFFFFFFF
+     // Nhưng ta chỉ lật 8 bit thấp, không lật 32 bit toàn phần
+     int32_t phase = (theta ^ (-chirality)) & 0xFF;
+     
+     // Parabola x^2/255 tạo hình giọt nước (tăng chậm, dốc đứng ở cuối)
+     // phase ∈ [0..255] → phase*phase ∈ [0..65025] → >>8 → [0..254]
+     int32_t val = (phase * phase) >> 8;
+     return val;
+ }
```

---

## 2. Thanh Trừng `m_sex` Trong Sinh Sản

Hiện tại `samsara_birth.hpp` và `formula_registry.hpp` vẫn kiểm tra `my_sex == 1`. Chúng ta sẽ chặt bỏ nó. Giới tính không còn là cờ nhị phân, nó là **độ lệch pha (phase shift)** của Áp suất sinh dục.

> [!IMPORTANT]
> **[L4] Nguồn gốc `chirality`:**
> Hiện tại `sex = gen & 1` (bit thấp nhất của Gen). Chirality sẽ vẫn rút từ chính bit đó: `chirality = gen & 1`.
> Đây KHÔNG phải chỉ là đổi tên biến. Ý nghĩa thay đổi hoàn toàn:
> - **Cũ (sex):** Danh mục cứng quyết định LOGIC RẼ NHÁNH (if sex==1 → phát mùi Nữ)
> - **Mới (chirality):** Hệ số đảo pha đầu vào của MỘT HÀM TOÁN DUY NHẤT (không if-else)
> Bit vật lý giống nhau, nhưng cách nó được tiêu thụ trong đại số khác nhau hoàn toàn.

### [RAW DIFF] `citta/formula_registry.hpp` — Hàm 18 (Courtship Emit)

> [!WARNING]
> **[L1 FIX]** Hàm `courtship_emit` (dòng 300) PHẢI bị xử lý cùng lúc.
> Hiện tại nó dùng `-(sex == 1) & mask_death` để gán cực tính mùi.
> Trong hệ Chirality: mùi Courtship không cần phân biệt Nam/Nữ nữa.
> Tất cả cell đều phát CÙNG MỘT loại mùi — sự khác biệt nằm ở cách BỘ NÃO người ngửi xử lý nó (thông qua chirality).

```diff
- // 18. Courtship Pheromone Emit
- static inline int32_t citta_formula_courtship_emit(int32_t sex,
-                                                    int32_t base_intensity,
-                                                    int32_t mask_death,
-                                                    int32_t mask_inten) {
-   int is_female = -(sex == 1);
-   int polarity = is_female & mask_death; // Nữ = có bit phân cực
-   return polarity | (base_intensity & mask_inten);
- }

+ // 18. [EVO-59] Courtship Pheromone Emit (Chirality — Mù Giới Tính)
+ // Mọi cell phát CÓ CÙNG MỘT loại mùi (Pha 1 Genesis + Cường độ ∝ Reserve).
+ // Sự khác biệt phản ứng Nam/Nữ trồi sinh từ citta_relaxation_wave
+ // bên trong bộ não người nhận, không phải từ mùi phát ra.
+ static inline int32_t citta_formula_courtship_emit(
+     int32_t base_intensity, int32_t phase_genesis_mask, int32_t inten_mask) {
+   return phase_genesis_mask | (base_intensity & inten_mask);
+ }
```

### [RAW DIFF] `citta/formula_registry.hpp` — Hàm 18.5 (Reproductive Pressure)
```diff
- // 18.5 [EVO-57 §FOSSIL] Reproductive Pressure (Áp suất sinh sản)
- // Thay thế hoàn toàn BIRTH_THRESHOLD_MIN/MAX bằng hàm Sin.
- // Đỉnh sinh lý tại Reserve=127. Đói quá (0) hoặc no quá (255) đều làm áp suất rớt về 0.
- static inline int32_t citta_formula_reproductive_pressure(
-     int32_t reserve,
-     int32_t net_scent,
-     int32_t reserve_max, // VOID_FILLED = 255
-     int32_t fertility_shift,
-     int32_t scent_shift) {
-     
-     int base_pressure = citta_half_sin(reserve, reserve_max, fertility_shift);
-     // Scent dương (Trail) -> tăng áp suất, Scent âm (Necro) -> giảm áp suất
-     int scent_mod = net_scent >> scent_shift;
-     int final_pressure = base_pressure + scent_mod;
-     return citta_clamp_left(final_pressure, 0);
- }

+ // 18.5 [EVO-59] Chirality Reproductive Pressure
+ // Sóng bất đối xứng thời gian thay thế Half-Sin đối xứng.
+ // Chirality=0 (Nam): Reserve tăng chậm → áp suất tăng chậm → spike cuối
+ // Chirality=1 (Nữ): Reserve tăng nhanh → áp suất tăng nhanh → thoái trào chậm
+ static inline int32_t citta_formula_reproductive_pressure(
+     int32_t reserve,
+     int32_t chirality,
+     int32_t net_scent,
+     int32_t scent_shift) {
+     
+     int base_pressure = citta_relaxation_wave(reserve, chirality);
+     int scent_mod = net_scent >> scent_shift;
+     return citta_clamp_left(base_pressure + scent_mod, 0);
+ }
```

### [RAW DIFF] `citta/formula_registry.hpp` — Hàm 19 (Birth Gate)
```diff
- // 19. Sexual Birth Gate (Wave 5)
- static inline int32_t
- citta_formula_sexual_birth_gate(int32_t my_sex, int32_t reproductive_pressure,
-                                 int32_t courtship_smell, int32_t local_density,
-                                 int32_t density_shift,
-                                 int32_t mask_death, int32_t mask_inten) {
- 
-   int diffusion_resistance = local_density << density_shift;
-   int effective_pressure = reproductive_pressure - diffusion_resistance;
- 
-   // Áp suất sinh dục thắng được lực cản khuếch tán không gian
-   int is_ready_and_safe = -(effective_pressure > 0);
- 
-   int smell_polarity = courtship_smell & mask_death;
-   int smell_intensity = courtship_smell & mask_inten;
- 
-   int my_polarity = -(my_sex == 1) & mask_death;
-   int diff_polarity = -(smell_polarity != my_polarity); // Mùi của giới đối lập
-   int has_smell = -(smell_intensity > 0);
- 
-   return is_ready_and_safe & diff_polarity & has_smell;
- }

+ // 19. [EVO-59] Chirality Birth Gate
+ // XÓA BỎ my_sex và diff_polarity. Không còn khái niệm "Giới đối lập".
+ // Mùi Courtship giờ đồng nhất (không phân cực). Chỉ cần:
+ //   1. Áp suất sinh sản (đã bị bóp méo bởi Chirality) > Lực cản khuếch tán
+ //   2. Có mùi Courtship trong khu vực (tức có đồng loại gần đó)
+ static inline int32_t citta_formula_chirality_birth_gate(
+     int32_t reproductive_pressure, int32_t local_density,
+     int32_t density_shift, int32_t courtship_smell, int32_t inten_mask) {
+     
+   int diffusion_resistance = local_density << density_shift;
+   int effective_pressure = reproductive_pressure - diffusion_resistance;
+   int is_ready_and_safe = -(effective_pressure > 0);
+   
+   int smell_intensity = courtship_smell & inten_mask;
+   int has_smell = -(smell_intensity > 0);
+   
+   return is_ready_and_safe & has_smell;
+ }
```

---

## 3. Danh Sách Caller Sites Phải Sửa

> [!IMPORTANT]
> **[L2 FIX]** 3 file gọi các hàm trên PHẢI được cập nhật cùng lúc.

| File | Dòng | Hiện tại | Sửa thành |
|------|------|----------|-----------|
| `samsara_birth.hpp` | 39 | `int m_sex = m_gen & 1;` | `int chirality = m_gen & 1;` |
| `samsara_birth.hpp` | 52-56 | `citta_formula_reproductive_pressure(m_reserve, net_scent, VOID_FILLED, FERTILITY_SHIFT, NECRO_SHIFT_BASE)` | `citta_formula_reproductive_pressure(m_reserve, chirality, net_scent, NECRO_SHIFT_BASE)` |
| `samsara_birth.hpp` | 68-72 | `citta_formula_sexual_birth_gate(m_sex, reproductive_pressure, courtship_smell, ...)` | `citta_formula_chirality_birth_gate(reproductive_pressure, local_d, DENSITY_RESISTANCE_SHIFT, courtship_smell, SCENT_INTEN_MASK)` |
| `samsara_metabolism.hpp` | 402 | `int my_sex = my_gen & 1;` | `(xóa dòng — không cần sex để phát mùi nữa)` |
| `samsara_metabolism.hpp` | 407-410 | `citta_formula_courtship_emit(my_sex, SCENT_INTEN_MASK, SCENT_PHASE_MASK, SCENT_INTEN_MASK)` | `citta_formula_courtship_emit(SCENT_INTEN_MASK, SCENT_PHASE_GENESIS_MASK, SCENT_INTEN_MASK)` |

---

## 4. Lộ Trình Kế Tiếp: Quy Tiên Trail/Necro (Singularity Scent)

> [!CAUTION]
> **[L5 FIX]** §3 PHẢI tách thành EVO riêng (EVO-60 hoặc sau). CẤM làm gộp.
> Nếu xóa 5 pha pheromone ngay lập tức, toàn bộ hệ thống trao đổi chất sẽ nổ:
> - `venous_trail` (dòng 249-252) — dùng `SCENT_PHASE_TRAIL_MASK`
> - `capillary_leak` (dòng 256-259) — dùng `SCENT_PHASE_PANIC_MASK`  
> - `death_excretion` (apoptosis) — dùng `SCENT_PHASE_NECRO_MASK`
> - `pheromone_decay` (dòng 16) — dùng `phase_mask`
> - `bipolar_scent` (dòng 152) — toàn bộ gradient 5 pha
> Tổng cộng **5+ hàm cốt lõi** phải viết lại. Đây là phẫu thuật mở ngực, không phải băng bó.

**Lý thuyết Hợp nhất (Singularity Scent) — CHƯA CODE:**
Nếu môi trường chỉ có MỘT MÙI DUY NHẤT (gọi là **Soma**):
- Cá thể Chirality=0 (Nam) quét hàm xuôi → SOMA kích thích hưng phấn
- Cá thể Chirality=1 (Nữ) quét hàm ngược → SOMA kích hoạt bản năng rụt vòi

Chính `chirality` bên trong bộ não con kiến sẽ quyết định SOMA là độc hay là thuốc. Cùng một hạt Pheromone trên mặt đất, thằng Nam ngửi thấy thì lao vào, con Nữ ngửi thấy thì bỏ chạy. **Sự thu hút Nam/Nữ trồi sinh từ việc chúng chạy theo 2 hướng đối nghịch trên cùng một bản đồ mùi!**

Đây là bước đi sẽ chém bay toàn bộ Ma trận 5 Pha phức tạp hiện tại, đưa hệ thống về chuẩn mực "1 Trục Pheromone - 2 Mũi Tên Thời Gian". Nhưng phải chờ EVO-59 ổn định trước.
