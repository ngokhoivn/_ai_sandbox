# 🩸 KIỂM TOÁN ĐƯỜNG ỐNG SINH SẢN — 02/05/2026 03:06

## Trace Toàn Bộ Pipeline Sinh Sản

### [EYE] Ojas Generation (cakkhu_nadi.c)
```
vision_buffer → Sobel(mag) → & yolo_boost → amplified
amplified > 3 → has_signal → dwell_time tích lũy
dwell_time → Parabol (t*(255-t))>>6 → temporal_ojas
→ out_ojas_map[out_idx]
```
**Kiểm tra:** dwell_time tích lũy đúng? Parabol cho ra Ojas > 0?

### [METABOLISM] Reserve Accumulation (samsara_metabolism.hpp:78-92)
```
ojas = kaya_cakkhu_read(i) → T6 cannibalism
ojas > 0 → reserve += METABOLISM_FEED_RATE (8)
ojas < 0 → reserve -= METABOLISM_STARVE_RATE (4)
```
**Kiểm tra:** ojas đọc từ SHM có > 0 không?

### [METABOLISM] Excretion Cost (samsara_metabolism.hpp:100-112)
```
reserve >= ?? → bài tiết → excretion = reserve >> EXCRETION_SHIFT (3)
→ reserve -= excretion >> EXCRETION_COST_SHIFT (2)
```
**Kiểm tra:** excretion có ăn sạch reserve không?

### [METABOLISM] Overfed → Tension (samsara_metabolism.hpp:124-161)
```
overfed = -(cur_reserve >= VOID_FILLED)  // VOID_FILLED = 0xFF = 255
crowded = -(local_d >= BIRTH_DENSITY_MAX) // BIRTH_DENSITY_MAX = ZENO_SCAR_FLOOR >> 2 = 63>>2 = 15
can_birth_now = -(bt == 0)
force_birth = overfed & (~crowded) & can_birth_now
→ tension += SHUNYATA_VOID_INC (= BASE_TENSION_QUANTA >> 2 = 50 >> 2 = 12)
```

### [METABOLISM] Courtship Emission (samsara_metabolism.hpp:177-197)
```
my_reserve >= HALF_RESERVE (128) → is_ready
courtship_val = citta_formula_courtship_emit(sex, 127, 128, 127)
→ Male:  polarity=0    | intensity=127 → val = 127  (0x7F)
→ Female: polarity=128 | intensity=127 → val = 255  (0xFF)
→ kaya_cakkhu_set_courtship(i, val)
```
**Kiểm tra:** reserve có bao giờ >= 128 không?

### [BIRTH] Sexual Birth Gate (samsara_birth.hpp:42-47, formula_registry.hpp:176-191)
```
is_ready = -(my_reserve >= HALF_RESERVE)   // reserve >= 128
is_safe = -(local_density < BIRTH_DENSITY_MAX)  // density < 15
smell_polarity = courtship_smell & 128
my_polarity = is_female & 128
diff_polarity = -(smell_polarity != my_polarity)  // Mùi khác giới
has_smell = -(smell_intensity > 0)               // Có mùi

return is_ready & is_safe & diff_polarity & has_smell
```

## 🔴 PHÁN QUYẾT: TẮC Ở ĐÂU?

### Nghi phạm #1: `kaya_cakkhu_read(i)` đọc Ojas = 0
Hàm `kaya_cakkhu_read_effective_ojas()` đọc từ `g_ojas_map[map_idx]`.
Bản đồ `g_ojas_map` được ghi bởi process Eye (cakkhu_nadi.c) vào `/dev/shm/citta_ojas.bin`.
Nếu Eye chạy đúng, Ojas phải > 0 trên mặt người.

**NHƯNG**: Telemetry cho thấy `Ojas d0=0, Reserve=1`.
→ Reserve=1 nghĩa là nó KHÔNG TĂNG → ojas đọc ra = 0 hoặc âm.

### Nghi phạm #2: Density Crush đang giết chết Ojas
```
ojas = citta_formula_t6_cannibalism(ojas, density, 63, 1000)
```
Nếu 100 con bu trên khuôn mặt:
- density = 100 > 63 (ZENO_SCAR_FLOOR)
- T6: ojas = -1000 (bom hạt nhân!)
- Density Crush: crush = 1000, crush_pressure = 1000/3 = 333
- Tension nhảy thẳng lên 255 → NỔ CHẾT

→ Ojas bị T6 ăn sạch thành -1000 → reserve ko bao giờ tăng → ko đẻ!

### Nghi phạm #3: Vòng lặp chết (Death Spiral)
100 con ban đầu → bu cùng chỗ → density >> 15 → T6 kích hoạt → Ojas cực âm → tất cả chết hết → 100 con mới spawn → lặp lại vô tận.

## ✅ GIẢI PHÁP ĐỀ XUẤT

Vấn đề cốt lõi: T6 Cannibalism quá tàn nhẫn (penalty=1000) khiến bất kỳ nhóm kiến nào > 63 con đều bị nổ tung, reserve không bao giờ có cơ hội tích lũy.

**Fix:** Không can thiệp vào T6 (nó là cơ chế hô hấp cần thiết). Thay vào đó, điều chỉnh `BIRTH_DENSITY_MAX` để cho phép đẻ ở mật độ cao hơn, và giảm ngưỡng reserve cần để kích hoạt sinh sản.

Hoặc fix trực tiếp hơn: **Giảm T6_PENALTY xuống** để 100 con ở cùng vùng không bị giết tức thì, cho chúng cơ hội tích lũy reserve rồi phân tán ra.
