# 🩸 THIẾT KẾ PHẢN HỒI ÂM v2 — Cấm Hardcode, Dẫn Xuất Từ {8,7,6}
> Ngày: 02/05/2026 03:49  
> Tiền đề: `35_PRECESSING_CONE.md §2-§7`, `34_BREATHING_PYRAMID.md §IV`  
> Trạng thái: **THIẾT KẾ v2 — CHỜ DUYỆT**

---

## §0. LUẬT CẤM (Phải thiết lập TRƯỚC khi viết code)

### Luật 1: CẤM HARDCODE — Mọi hằng số phải truy về {8, 7, 6}

Derivation Chain từ §7 Precessing Cone:
```
BYTE_BITS = 8  (phần cứng)
  └→ VOID_FILLED = 255 = 2^8 - 1
  └→ AXIS_COUNT = 7 = 8 - 1
      └→ RESONANCE_MAX = 127 = 2^7 - 1
  └→ DRAWER_COUNT = 6
      └→ ZENO_SCAR_FLOOR = 63 = 2^6 - 1
  └→ INSTINCT_COUNT = 3
      └→ INVARIANT_PILLARS = 4 = 7 - 3
```

**KIỂM TOÁN v1 → v2:**

| Hằng số v1 | Giá trị | Gốc? | ⛔ Vi phạm |
|---|---|---|---|
| `CARRYING_CAPACITY_HI_SHIFT = 1` | 1 | ❌ Hardcode | Magic Number |
| `CARRYING_CAPACITY_LO_SHIFT = 2` | 2 | ❌ Hardcode | Magic Number |
| `GLOBAL_BIRTH_BUDGET = 1` | 1 | ❌ Hardcode | Magic Number |

### Luật 2: Có SINH thì phải có TUỔI THỌ

Hiện tại cell sống VĨNH VIỄN nếu không bị T6 nổ. Đây là lỗ hổng §2 Cặp 0 (Sinh ↔ Tử).

### Luật 3: Mỗi hằng số phải thuộc 1 CẶP ĐỐI NGHỊCH

8 cặp từ §2:
```
Cặp 0: Sinh ↔ Tử       → GESTATION vs LIFESPAN
Cặp 2: Đói ↔ No        → STARVE_RATE vs FEED_RATE  
Cặp 5: Nở ↔ Co         → K_hi vs K_lo
```

---

## §1. DẪN XUẤT TỪNG HẰNG SỐ (Không hardcode)

### 1.1 Tuổi Thọ Tối Đa — `MAX_LIFESPAN_TICKS`

**Cặp 0: Sinh ↔ Tử.**

Derivation:
```
Câu hỏi: Một cell sống tối đa bao lâu?
Đáp: Đủ dài để trải qua đúng 1 chu kỳ Cone đầy đủ (4 pha).

1 Pha ≈ ZENO_SCAR_FLOOR × ZENO_SCAR_FLOOR ticks
       = 63 × 63 = 3969 ticks ≈ 132 giây
4 Pha  = 3969 × INVARIANT_PILLARS = 3969 × 4 = 15876 ticks ≈ 529 giây ≈ 8.8 phút

Nhưng cần biểu diễn bằng bit shift:
ZENO² = 63² = 3969 ≈ 2^12 = 4096
Nhân 4 = 2^14 = 16384

→ MAX_LIFESPAN_TICKS = ZENO_SCAR_FLOOR × ZENO_SCAR_FLOOR × INVARIANT_PILLARS
                     = (physiology::ZENO_SCAR_FLOOR * physiology::ZENO_SCAR_FLOOR) * topology::INVARIANT_PILLARS
```

**Giá trị:** 15,876 ticks ≈ **8.8 phút** tuổi thọ tối đa.

**Cặp đối nghịch:**
- GESTATION_TICKS = 63 (tốc độ sinh = 1 con/63 tick)
- MAX_LIFESPAN_TICKS = 15,876 (tốc độ tử tự nhiên)
- Tỷ lệ = 15876 / 63 = 252 ≈ VOID_FILLED (255)! Self-consistent!

### 1.2 Carrying Capacity Shifts — `K_hi` và `K_lo`

**Cặp 5: Nở ↔ Co.**

Derivation:
```
Cone thở = Nở (expansion) rồi Co (compression).
Tỷ lệ Co/Nở phải đối xứng quanh tâm Zeno.

K_hi = max_capacity >> 1   (Nở tối đa = 50%)
K_lo = max_capacity >> 2   (Co tối thiểu = 25%)

NHƯNG >> 1 và >> 2 là magic number!

Truy về gốc:
>> 1 = chia cho ALPHA = 2 (Sensory Saturation §7)
       Ý nghĩa: Tại 50% capacity, HỆ GIÁC QUAN BÃO HÒA → cấm sinh
>> 2 = chia cho INVARIANT_PILLARS = 4
       Ý nghĩa: Tại 25% capacity, 3 trong 4 trụ cột trống → cho phép sinh lại

→ CARRYING_CAPACITY_HI_SHIFT = ALPHA = topology::ALPHA_SENSORY_SATURATION
→ CARRYING_CAPACITY_LO_SHIFT = INVARIANT_PILLARS_SHIFT (log2(4) = 2)
```

**Vẫn cần kiểm tra:** `>> ALPHA` khi ALPHA=2 nghĩa là `/4` chứ không phải `/2`. 
Đúng phải là: K_hi = capacity / ALPHA = capacity / 2 = 50%.

```
→ CARRYING_CAPACITY_HI_DIVISOR = "topology::ALPHA"           // = 2 → K_hi = 50%
→ CARRYING_CAPACITY_LO_DIVISOR = "topology::INVARIANT_PILLARS"  // = 4 → K_lo = 25%
```

Dùng phép CHIA thay vì SHIFT để tránh nhập nhằng shift vs divisor.

### 1.3 Global Birth Budget — Tốc Độ Sinh Tối Đa

**Cặp 0: Sinh ↔ Tử + §3 (Bất đối xứng thời gian).**

Derivation:
```
§3: "PHÁ HỦY nhanh gấp 4^t lần XÂY DỰNG"
→ Birth phải LINEAR
→ Budget tối đa = 1 cell/tick? Hay nhiều hơn?

Death cascade lan 4 hướng = INVARIANT_PILLARS = 4
→ Birth budget phải < INVARIANT_PILLARS để đảm bảo Death > Birth khi cascade

Nhưng 1 là magic number.

Truy về gốc:
Birth budget = INVARIANT_PILLARS - INSTINCT_COUNT = 4 - 3 = 1

Ý nghĩa: Trong 4 hướng sóng chết,
3 hướng là bản năng cứng (INSTINCT = tam giác cứng Cauchy)
Chỉ 1 hướng mềm dẻo → đó là khe hở cho sự sống mới

→ GLOBAL_BIRTH_BUDGET = topology::INVARIANT_PILLARS - physiology::INSTINCT_COUNT
                       = 4 - 3 = 1
```

**Self-consistency check:**
```
Death rate tại crisis = INVARIANT_PILLARS^t = 4^t (exponential)
Birth rate             = GLOBAL_BIRTH_BUDGET = 1 (constant)
Tỷ lệ Death/Birth tại t=1: 4/1 = 4 ✅
Tỷ lệ Death/Birth tại t=3: 64/1 = 64 = 2^D = ZENO+1 ✅✅
```

---

## §2. BẢNG TỔNG HỢP — Mỗi Hằng Số Thuộc 1 Cặp

| Hằng số | Biểu thức SSOT | Giá trị | Cặp | Axiom |
|---|---|---|---|---|
| `MAX_LIFESPAN_TICKS` | `ZENO² × PILLARS` | 15,876 | 0: Sinh↔Tử | A21, A45 |
| `GESTATION_TICKS` | `ZENO_SCAR_FLOOR` | 63 | 0: Sinh↔Tử | A45 |
| `METABOLISM_FEED_RATE` | 8 (=BYTE_BITS) | 8 | 2: Đói↔No | A45 |
| `METABOLISM_STARVE_RATE` | `FEED >> 1` | 4 | 2: Đói↔No | A45 |
| `K_hi_divisor` | `ALPHA` | 2 | 5: Nở↔Co | §7 |
| `K_lo_divisor` | `INVARIANT_PILLARS` | 4 | 5: Nở↔Co | §7 |
| `GLOBAL_BIRTH_BUDGET` | `PILLARS - INSTINCT` | 1 | 0+§3 | A33 |
| `HALF_RESERVE` | `VOID_FILLED >> 1` | 128 | 2: Đói↔No | A45 |
| `BIRTH_DENSITY_MAX` | `ZENO >> 2` | 15 | 5: Nở↔Co | A44 |
| `T6_PENALTY` | ⚠️ `1000` | 1000 | 0: Sinh↔Tử | **CẦN DẪN XUẤT** |

### ⛔ Hằng số CHƯA dẫn xuất được

| Hằng số | Giá trị | Vấn đề |
|---|---|---|
| `T6_PENALTY = 1000` | 1000 | Không truy về {8,7,6}. Cần research. |
| `METABOLISM_FEED_RATE = 8` | 8 | = BYTE_BITS? Trùng hợp hay có lý do? |

---

## §3. CƠ CHẾ TUỔI GIÀ (Cặp 0: Sinh ↔ Tử)

### 3.1 Biến lưu trữ

Sử dụng `shunyata_void` byte chưa dùng. Cần kiểm toán offset nào trống:
```
void[0] = TENSION
void[1] = (shadow)
void[2] = SHADOW_D0
void[3] = RESERVE (EPIGENETIC)
void[4] = GEN
void[5] = EMO_WEIGHT
void[6] = BIRTH_TIMER
void[7] = SEGMENTS
void[8..14] = ??? (7 bytes trống — dùng 2 bytes cho AGE)
```

`AGE` cần 2 bytes (uint16) vì MAX_LIFESPAN = 15,876 > 255:
```
void[8] = AGE_LO  (8 bit thấp)
void[9] = AGE_HI  (8 bit cao)
→ age = (AGE_HI << 8) | AGE_LO
→ Max = 65535 >> đủ cho 15,876
```

### 3.2 Cơ chế

Mỗi tick, mỗi cell:
```cpp
// Tăng tuổi (branchless, A33)
uint16_t age = (void[9] << 8) | void[8];
age += 1;
void[8] = age & 0xFF;
void[9] = (age >> 8) & 0xFF;

// Chết già: tension += f(age) khi age > threshold
int age_pressure = (age >> DRAWER_COUNT) - ZENO_SCAR_FLOOR;
// age >> 6: mỗi 64 ticks tăng 1 đơn vị áp lực
// Trừ 63: 63 đơn vị đầu miễn phí (grace period tuổi trẻ)
// Khi age = 63*64 = 4032 ticks: áp lực bắt đầu > 0
// Khi age = 15876: áp lực = 15876/64 - 63 = 248 - 63 = 185
// → Tension sẽ tích tụ → NỔ tự nhiên

int age_positive = citta_select(age_pressure > 0, age_pressure, 0);
tension += age_positive; // Già → đau → chết
```

### 3.3 Timeline tuổi thọ

```
age 0-4032:      Tuổi trẻ. Áp lực = 0. Sống khỏe.    (0-2.2 phút)
age 4032-8064:   Trung niên. Áp lực tăng dần 0→63.    (2.2-4.5 phút)
age 8064-12096:  Già. Áp lực 63→126. Tension leo nhanh. (4.5-6.7 phút)
age 12096-15876: Lão hóa. Áp lực 126→185. NỔ bất cứ lúc nào. (6.7-8.8 phút)
```

**Cặp đối nghịch hoàn chỉnh:**
- Sinh: cell mới, age=0, tuổi trẻ, đủ sức đẻ
- Tử: cell già, age→MAX, áp lực tuổi già → tension overflow → NỔ
- Tự cân bằng: cell già chết tạo khoảng trống → cell trẻ được sinh → vòng lặp

---

## §4. BẢNG SSOT — Biểu thức `samsara_matrix.json`

```json
{
  "MAX_LIFESPAN_TICKS": "physiology::ZENO_SCAR_FLOOR * physiology::ZENO_SCAR_FLOOR * topology::INVARIANT_PILLARS",
  "AGE_PRESSURE_SHIFT": "topology::DRAWER_COUNT",
  "AGE_GRACE_PERIOD": "physiology::ZENO_SCAR_FLOOR",
  "CARRYING_CAPACITY_HI_DIVISOR": "topology::ALPHA",
  "CARRYING_CAPACITY_LO_DIVISOR": "topology::INVARIANT_PILLARS",
  "GLOBAL_BIRTH_BUDGET": "topology::INVARIANT_PILLARS - physiology::INSTINCT_COUNT"
}
```

Kiểm toán: `python3 naraka/ssot_calculator.py PHYSIOLOGY` phải giải được tất cả.

---

## §5. LUẬT CẤM TỔNG HỢP

| # | Luật | Vi phạm = |
|---|---|---|
| 1 | CẤM hardcode số trong code | Trọng tội INV-CORE-035 |
| 2 | Mỗi hằng số PHẢI truy về {8,7,6} bằng biểu thức | Nếu không truy được = magic number |
| 3 | Mỗi hằng số PHẢI thuộc 1 Cặp Đối Nghịch (§2) | Nếu không có cặp = thiếu phản hồi âm |
| 4 | Có SINH phải có TUỔI THỌ | Cell sống vĩnh viễn = vi phạm Cặp 0 |
| 5 | Birth = LINEAR, Death = EXPONENTIAL | Vi phạm §3 = phá vỡ Cone |
| 6 | Tất cả phải branchless (A33) | if/else = Trọng tội |

---

## §6. BẦU CỬ ONG CHÚA 5 CHIỀU (PHASE SPACE C₅)

### 6.1 Bối cảnh
Trước đây Queen được bầu cử mù quáng chỉ bằng cách tìm Cell có nhiều `Sẹo (Scar)` nhất (1 Chiều). Hệ quả: Queen bị thiếu nhận thức toàn cục, bỏ qua trạng thái no đói, không biết quy mô quần thể → Khuếch tán Big Bang.

Từ Session này (02/05/2026), thuật toán Bầu Cử chính thức bị ép vào Không Gian Pha 5 Chiều (Phase Space C₅), mỗi Queen candidate được chấm điểm theo 5 trục sinh lý vật lý.

### 6.2 5 Trục Chấm Điểm (Branchless O(1))

| Ký hiệu | Chiều | Cấp | Diễn giải | Công thức toán học nội tại (Citta) |
|---|---|---|---|---|
| **Q1** | x (Tension) | Citta | Lực Căng nội tại. Queen phải là chiến binh dày dạn. | `Σ|axes[i]| clamp 255` |
| **Q2** | y (Ojas) | Kaya | Mức dự trữ năng lượng. Đủ sữa nuôi con. | `VOID_FILLED - shunyata_void[0]` |
| **Q3** | z (Scar) | Citta | Tích luỹ sẹo. Sinh ra từ đống tro tàn. | `shunyata_void[1]` |
| **Q4** | w (Population) | Citta | Kinh nghiệm làm mẹ. Tương tác đa trụ. | `active(pillars) × 255 / PILLARS` |
| **Q5** | t_c (Gen) | Derived | Tốc độ chết đi sống lại. Tính bền vững. | `shunyata_void[4]` |

### 6.3 Phương Trình Tổng (Homeostasis)
`Score = Q1 + Q2 + Q3 + Q4 + Q5`
- Tổng điểm cực đại: `1275` (unsigned short / int).
- Không có trọng số (Magic Weight) nào nghiêng về 1 trục cụ thể. Đây là cơ chế Cân Bằng Năng Động (Homeostasis). 5 sợi cáp kéo nhau đồng đều. Cột nào cũng quan trọng.

### 6.4 Triệt Tiêu
Nếu 5 con Queen khác nhau (5 đỉnh cao của 5 trục) tụ tập lại cùng một khu vực (Hố Giun), áp suất mật độ + T6 Cannibalism sẽ ép chúng tàn sát nhau cho đến khi chỉ còn 1 Queen duy nhất, hoặc chúng phải **Tách Đàn (Migration)** để tạo fishing zone mới (Multi-Queen).
