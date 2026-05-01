# 02/05/2026 — SANDBOX: Ojas Parabol (Thay thế Đạo Hàm)

## I. CHẨN ĐOÁN BỆNH

### Triệu chứng
100 con kiến đứng yên = chết đói. Đứng trên nguồn thức ăn mà reserve = 0.

### Nguyên nhân gốc
Hàm `citta_extract_pheromone_map_native()` tại `cakkhu_nadi.c:136` tính Ojas bằng **Đạo hàm bậc 2 (surprise)**:

```c
// Dòng 152-162: LOGIC HIỆN TẠI
int32_t surprise = mag - expected;  // Đạo hàm bậc 2
int32_t abs_surprise = citta_abs(surprise);
int32_t temporal_ojas = (amplified * abs_surprise) >> 8;  // CHỈ > 0 KHI CÓ CHUYỂN ĐỘNG
```

**Hệ quả:** Khi camera đứng yên (hoặc người đứng yên trước camera):
- `mag` ổn định → `expected` đuổi kịp `mag` → `surprise = 0` → `temporal_ojas = 0`
- Ojas bốc hơi 4%/frame (`decayed_ojas = ojas * 245 >> 8`) mà không được nạp lại
- Sau ~50 frame (~1.6 giây) → Ojas map trắng toàn bộ → kiến chết đói

---

## II. MÔ HÌNH MỚI: PARABOL THỜI GIAN ĐỨNG YÊN

### Ý tưởng
Thay vì đo **tốc độ thay đổi** (đạo hàm), đo **thời gian ổn định** (tích phân).
Mỗi pixel trên bản đồ có một bộ đếm "thời gian tĩnh" (`dwell_time`).
Ojas sinh ra theo hàm Parabol ngược: **thấp khi mới đến → đỉnh khi giữ lâu → giảm khi quá lâu**.

### Đồ thị Parabol

```
Ojas
 255 ┤                ╭────╮
     │              ╭─╯    ╰─╮
     │            ╭─╯        ╰─╮         ← ĐỈNH: kích đẻ
     │          ╭─╯            ╰─╮
     │        ╭─╯                ╰─╮
     │      ╭─╯                    ╰─╮   ← Suy giảm (cạn nguồn)
     │    ╭─╯                        ╰─╮
   0 ┤──╯                              ╰──────
     └──┬──┬──────┬──────────┬──────────┬────→ dwell_time
        0  T1     T_PEAK     T2        T_DEATH
      Mới    Tích lũy    Đỉnh      Cạn kiệt

  T1 = 8 frame (~0.26s)     — Giai đoạn khởi động (chưa cho ăn)
  T_PEAK = 64 frame (~2.1s) — Đỉnh parabol (no nhất, kích đẻ)
  T2 = 192 frame (~6.4s)    — Bắt đầu suy thoái
  T_DEATH = 255             — Cạn kiệt hoàn toàn (buộc di cư)
```

### Công thức Toán (Branchless Integer)

```
Parabol: ojas(t) = 4 * t * (T_DEATH - t) / T_DEATH
       ≈ (t * (255 - t)) >> 6    (shift=6 → max ≈ 255 tại t=127)
```

Đây chính là **sin parabola `4x(1-x)`** — cùng công thức `citta_formula_movement_speed` (formula #10) nhưng áp dụng cho thời gian thay vì reserve.

### Cơ chế Reset
- Khi pixel thay đổi quá ngưỡng (`|mag_new - mag_old| > THRESHOLD`): reset `dwell_time = 0`
- Kiến vừa đến vùng mới → Ojas thấp (phải chờ ổn định)
- Kiến đứng yên trên nguồn → Ojas tăng dần → đỉnh → kích đẻ
- Kiến đứng quá lâu → Ojas giảm → buộc di cư

---

## III. THIẾT KẾ KỸ THUẬT

### A. BSS Mới: `s_dwell_time[416*416]`

```c
// cakkhu_nadi.c — BSS tĩnh (KHÔNG malloc)
static uint8_t s_dwell_time[CAKKHU_W * CAKKHU_H];   // Bộ đếm thời gian tĩnh [0..255]
static uint8_t s_stable_mag[CAKKHU_W * CAKKHU_H];    // Giá trị magnitude ổn định (EMA chậm)
```

**Kích thước:** 416×416×2 = 346,112 bytes ≈ 338KB trong BSS. Chấp nhận được (Mắt có 9KB code + arena riêng).

### B. Hàm mới: `citta_formula_ojas_parabol`

```c
// formula_registry.hpp — Hàm Parabol Thời Gian Tĩnh
// t = dwell_time [0..255], shift = 6
// Trả về: ojas [0..255] theo hình parabol ngược
static inline int32_t citta_formula_ojas_parabol(int32_t t, int32_t t_max, int32_t shift) {
    return (t * (t_max - t)) >> shift;  // max ≈ 255 tại t = t_max/2
}
```

### C. Sửa `citta_extract_pheromone_map_native()` tại `cakkhu_nadi.c:136`

```diff
 void citta_extract_pheromone_map_native(...) {
     for (int y = 1; y < h - 1; y++) {
         for (int x = 1; x < w - 1; x++) {
             int idx = (y * w + x) * 3;
             int32_t dx = citta_abs(vision_buffer[idx+1+3] - vision_buffer[idx+1-3]);
             int32_t dy = citta_abs(vision_buffer[idx+1+w*3] - vision_buffer[idx+1-w*3]);
             int32_t mag = (dx + dy) / 2;
             
             int32_t yolo_boost = vision_buffer[idx]; 
             int32_t amplified = mag + (mag & yolo_boost);
             
-            // [HABITUATION] Đạo hàm bậc 1: Surprise = mag - expected
             int out_idx = y * w + x;
-            int32_t expected = (int32_t)s_expected_mag[out_idx];
-            int32_t surprise = mag - expected;
-            s_expected_mag[out_idx] = (uint8_t)citta_clamp(
-                expected + ((25 * surprise) >> 8), 0, 255
-            );
-            int32_t abs_surprise = citta_abs(surprise);
-            int32_t temporal_ojas = (amplified * abs_surprise) >> 8;
+            // [PARABOL] Tích phân thời gian tĩnh thay vì đạo hàm
+            int32_t stable = (int32_t)s_stable_mag[out_idx];
+            int32_t diff_from_stable = citta_abs(mag - stable);
+            
+            // Ngưỡng ổn định: nếu biến đổi < 8 → coi là "đứng yên"
+            int32_t is_stable = -(diff_from_stable < 8);
+            
+            // Cập nhật EMA chậm cho baseline (alpha = 12/256 ≈ 5%)
+            s_stable_mag[out_idx] = (uint8_t)citta_clamp(
+                stable + ((12 * (mag - stable)) >> 8), 0, 255
+            );
+            
+            // Đếm thời gian tĩnh: tăng nếu stable, reset về 0 nếu thay đổi
+            int32_t cur_dwell = (int32_t)s_dwell_time[out_idx];
+            int32_t inc_dwell = citta_select(cur_dwell < 255, cur_dwell + 1, 255);
+            s_dwell_time[out_idx] = (uint8_t)(inc_dwell & is_stable);
+            // Ghi chú: khi is_stable = 0 (biến đổi), & ~0 = 0 → reset dwell = 0
+            //          khi is_stable = -1 (0xFFFFFFFF), & -1 = giữ nguyên
+            
+            // Ojas = Parabol(dwell_time) × cường_độ_nguồn
+            int32_t dwell = (int32_t)s_dwell_time[out_idx];
+            int32_t base_ojas = (dwell * (255 - dwell)) >> 6;  // Parabol [0..255]
+            
+            // Nhân với cường độ amplified (có mặt người = mạnh hơn)
+            // Chia cho 256 để giữ trong [0..255]
+            int32_t has_signal = -(amplified > 3);  // Ngưỡng noise floor
+            int32_t temporal_ojas = (base_ojas & has_signal);
             
             int32_t pheromone_b = vision_buffer[idx+2];
             
-            int32_t decayed_ojas = ((int32_t)out_ojas_map[out_idx] * 245) >> 8;
-            int32_t decayed_phero = ((int32_t)out_phero_map[out_idx] * 245) >> 8;
-            
-            out_ojas_map[out_idx] = (uint8_t)citta_clamp(decayed_ojas + temporal_ojas, 0, 255);
+            // Ojas KHÔNG bốc hơi — nó được tính trực tiếp từ parabol mỗi frame
+            out_ojas_map[out_idx] = (uint8_t)citta_clamp(temporal_ojas, 0, 255);
+            
+            int32_t decayed_phero = ((int32_t)out_phero_map[out_idx] * 245) >> 8;
             out_phero_map[out_idx] = (uint8_t)citta_clamp(decayed_phero + pheromone_b, 0, 255);
         }
     }
 }
```

### D. Cơ chế Kích Đẻ Emergen

Khi Ojas cao liên tục (dwell_time ≈ T_PEAK = 127):
1. Cell ăn Ojas tại vị trí → `reserve` tăng nhanh (metabolism.hpp:77-92)
2. `reserve >= 255` → `overfed` flag bật (metabolism.hpp:133)
3. `overfed & !crowded & timer==0` → bơm tension ép đẻ (metabolism.hpp:137-147)
4. `tension >= 255` → Apoptosis → Birth cascade

**→ Parabol tự động kích đẻ** khi nguồn ổn định đủ lâu.
**→ Parabol tự động ép di cư** khi nguồn cạn kiệt (dwell > T_PEAK).

---

## IV. FILE CẦN SỬA

| # | File | Hành động |
|---|---|---|
| 1 | `kaya/indriya/cakkhu_nadi.c` | Thay thế `citta_extract_pheromone_map_native()` |
| 2 | `citta/formula_registry.hpp` | Thêm `citta_formula_ojas_parabol()` (optional, có thể inline) |

**KHÔNG CẦN SỬA:**
- `samsara_metabolism.hpp` — Logic reserve/crush vẫn đúng
- `cakkhu_stub.c` — `read_effective_ojas()` vẫn đọc từ ojas_map bình thường
- `camera_gateway.py` — Không thay đổi giao thức
- `ssot_constants.h` — Không cần constant mới (dùng 255 làm T_MAX, 6 làm shift)

---

## V. KIỂM CHỨNG

### Gate Naraka
```bash
./AGNI.sh  # Phải pass 100% Purity
```

### Mô phỏng
```bash
rm -f /dev/shm/*.bin && rm -f state/.f0_eeprom.bin
python3 bardo/camera_gateway.py sim
```

### Kỳ vọng
1. Kiến đứng yên trước camera → sau ~2s reserve tăng → sau ~4s kích đẻ
2. Camera di chuyển → Ojas reset → kiến đuổi theo → đứng lại → tích lũy mới
3. Camera giữ quá lâu (>6s) → Ojas giảm → kiến buộc di cư tìm nguồn mới

---

## VI. RỦI RO

| Rủi ro | Mức | Giải pháp |
|---|---|---|
| BSS phình 338KB | Thấp | Mắt đã có arena riêng, tổng vẫn < 1MB |
| `s_dwell_time` tràn | Không | uint8_t clamp 255 tự nhiên |
| Vùng tĩnh hoàn toàn (tường, nền) cũng sinh Ojas | Trung bình | Guard `has_signal = -(amplified > 3)`: chỉ sinh Ojas nếu có viền/cạnh nào đó |
| Parabol quá nhọn → đỉnh quá ngắn | Thấp | Shift=6 → đỉnh rộng ~60 frame ≈ 2s |
