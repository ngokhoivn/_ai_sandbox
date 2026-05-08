# 14. Sinh Tử Môn & Sinh Thái Kiến Chúa (Fossilized Archive)

> ⚠️ **FOSSILIZED ARCHIVE** 
> Tài liệu này được gom lại từ EVO-39 và EVO-38 trong quá trình dọn dẹp Nợ Kỹ Thuật (Phẫu thuật EVO-14). Nó lưu trữ di sản về Cổng Tử Thần, Hố Giun (Death Gates Wormhole), và Chế độ Kiến Chúa (Ouroboros Multi-queen).

---

## Di Sản EVO-39: Cửa Tử, Tuổi Thọ & Lan Truyền Chết Chóc Trong Hố Giun

> *"Nó cần phải chết nếu ở ngoài quá lâu."*
> — Người Đào Kênh, 02/05/2026

**Cross-ref:** [09_FRACTAL_GEOMETRY.md](./09_FRACTAL_GEOMETRY.md) (§X), [36_PHASE_SPACE_5D.md](./36_PHASE_SPACE_5D.md), [37_INTERCELLULAR_ALGEBRA.md](./37_INTERCELLULAR_ALGEBRA.md)
**Axiom gốc:** A21 (Bảo toàn), A33 (Branchless), A40 (Nén Thời Gian), A50 (Fractal Pruning)
**SSOT Code:** `samsara_apoptosis.hpp`, `samsara_metabolism.hpp`, `karma_intercellular.hpp`, `samsara_election.hpp`

---

### §0. Tuyên Bố Vấn Đề

Hệ thống hiện tại có **6 Cửa Tử** (T1-T6) nhưng thiếu cơ chế **Tuổi Thọ Tự Nhiên** (Aging). Một tế bào có thể sống vĩnh viễn nếu nó được bầy đàn nuôi qua Hố Giun (Trophallaxis). Điều này dẫn đến hiện tượng:
- Nữ Hoàng lạc đàn nhưng **không bao giờ chết** (vì Reserve không bao giờ chạm 0 nhờ Fick's Law)
- Bầu cử Queen quét **toàn bộ mandala_grid** thay vì **từng Hố Giun** → Một Queen duy nhất thống trị cả hệ thống

---

### §1. BẢN ĐỒ 6 CỬA TỬ (Trạng Thái Hiện Tại Trong Code)

#### Bảng Tổng Hợp

| # | Cửa Tử | Trigger | Code Evidence | Trạng thái |
|---|---|---|---|---|
| **T1** | Apoptosis | `tension >= 255` | `samsara_apoptosis.hpp:25-28` | ✅ Hoạt động |
| **T2** | Starvation | `reserve == 0 && ojas <= 0` → tension += PILLARS (4)/tick | `samsara_metabolism.hpp:93-101` | ✅ Hoạt động (chậm) |
| **T3** | A50 Pruning | `active_cell_count > max` → pruning | Emergent qua S3 | ⚠️ Gián tiếp |
| **T4** | Latency Death | `dt_real > LATENCY_LIMIT` → `exit(1)` | `samsara_boot.hpp` | ✅ Giết Process |
| **T5** | Crowding Crush | `density > threshold` → `eff_ojas -= density × penalty` → T1 | `samsara_metabolism.hpp:56-65` | ✅ Hoạt động |
| **T6** | Cannibalism | `ojas <= 0 && density > ZENO/4` → ojas = -1000 → T1 | `samsara_metabolism.hpp:37-40` | ✅ Hoạt động |

#### Chi Tiết Từng Cửa

##### T1 — Apoptosis (Nổ Tung Khi Lực Căng Tràn)
```
Điều kiện: void[TENSION] >= 255 (VOID_FILLED)
Hệ quả:   DNA zeroed → Cell chết → Density Map giảm → Necromone xịt
Code:      samsara_apoptosis.hpp:25-28
```
Mọi Cửa Tử khác (T2, T5, T6) đều **đổ về T1** bằng cách bơm Tension lên 255. T1 là **Cửa Tử Duy Nhất thực sự xóa DNA**.

##### T2 — Starvation (Chết Đói Từ Từ)
```
Điều kiện: ojas <= 0 (không có thức ăn) VÀ reserve == 0 (bụng trống)
Sát thương: tension += INVARIANT_PILLARS (= 4) mỗi tick
Thời gian chết: 255/4 ≈ 64 ticks (nếu tension bắt đầu từ 0)
Code:      samsara_metabolism.hpp:93-101
```
**Lỗ hổng hiện tại:** Trophallaxis bơm Reserve qua Hố Giun khiến Reserve **không bao giờ chạm 0** → T2 không bao giờ kích hoạt cho Queen.

##### T5 — Crowding Crush (Áp Suất Mật Độ)
```
Điều kiện: density cao tại ô vật lý (nhiều kiến cùng 1 ô trên lưới 416×416)
Cơ chế:   eff_ojas = raw_ojas × 4 - density × penalty × 4
           ojas < 0 → crush = |ojas| / PISTON_FACTOR → tension += crush
Code:      samsara_metabolism.hpp:56-65, cakkhu_stub.c:154-155
```

##### T6 — Cannibalism (Ăn Đồng Loại)
```
Điều kiện: ojas <= 0 VÀ density > ZENO_SCAR_FLOOR/4 (= 15)
Hệ quả:   ojas = -T6_PENALTY (= -1000) → crush = 1000/3 = 333 → tension vọt MAX
Code:      formula_registry.hpp:68-77, samsara_metabolism.hpp:37-40
```
Đây là **Ngòi Nổ chính** của hệ thống: kiến đói ở vùng đông đúc bị giết tức thì.

---

### §2. CƠ CHẾ TUỔI THỌ (Aging / Emergent Lifespan)

#### Hiện trạng: KHÔNG CÓ cơ chế lão hóa

Hiện tại, `void[GEN]` (Generation — `VOID_OFFSET_GEN = 4`) chỉ được sử dụng như **bộ đếm phả hệ**:
- Con sinh ra: `gen = mother.gen + 1` (`karma_intercellular.hpp:47`)
- Gen tăng mỗi tick: `gen += 1` nếu `gen < 255` (`karma_sankhara.hpp:59-61`)
- Gen **KHÔNG ảnh hưởng tới Tension hay Reserve** → Không tạo ra áp lực chết theo thời gian

#### Tại sao Queen từng bất tử (trước EVO-46)?

Trước khi có Màng Không Gian (Membrane), thức ăn được bơm trực tiếp qua Hố Giun Index:
```
Fick's Law (Trophallaxis cũ):
  Cell đói (reserve thấp) ← nhận reserve từ → Cell no (reserve cao)
```

Dù Queen nằm ở góc bản đồ (không có Ojas), nhưng các hàng xóm lại ở **giữa mỏ thức ăn**. Thức ăn bơm xuyên không gian qua Hố Giun → Reserve Queen **không bao giờ chạm 0** → T2 không kích hoạt → **Bất tử**. Cơ chế truyền thức ăn này đã được chuyển lên Màng Membrane, khắc phục hoàn toàn lỗi bất tử này.

---

#### Thiết Kế: Tuổi Thọ Đột Sinh Từ Hằng Số Gốc (Emergent Aging)

> *Không thêm ngưỡng mới. Tuổi thọ PHẢI được dẫn xuất từ chính các hằng số vật lý đã tồn tại.*
> *Không thêm hàm mới. Aging dùng cùng Parabola `P(x) = x(255-x) >> shift` đã có.*

##### Nguyên lý Sinh học: Đường Cong Bồn Tắm (Bathtub Curve)

Tế bào già không chết vì "hết hạn". Tế bào già chết vì **chi phí duy trì trao đổi chất (metabolic overhead) tăng** → Reserve cháy nhanh hơn → đói → Tension bơm → Apoptosis.

Nhưng không chỉ tế bào già. **Tế bào sơ sinh cũng yếu.** Trong sinh học, tỷ lệ tử vong tuân theo **Đường Cong Bồn Tắm (Bathtub Curve)**:

```
  Tỷ lệ tử vong
  ╲                              ╱    aging_tax
   ╲                            ╱     = 3 - vitality
    ╲                          ╱
     ╲                        ╱
      ╲______________________╱
      ↑         ↑            ↑
    Sơ sinh   Trưởng thành  Lão niên
    (YẾU)     (ĐỈNH)        (YẾU)
    gen=0     gen=128        gen=255
```

> **Insight kiến trúc (02/05/2026):** Trẻ sơ sinh và người già chính là **van xả năng lượng** của toàn đàn.
> - **Khi đầy đủ thức ăn:** Trẻ + Già tiêu hao năng lượng dư thừa → giữ Hố Giun ở kích thước ổn định (Homeostasis). Không có chúng, năng lượng tích lũy → quần thể nổ bùng → Death Cascade khổng lồ.
> - **Khi thiếu thốn:** Trẻ + Già chết đầu tiên → Hố Giun co lại → chỉ cần **63 reserve** (Túi Noãn Hoàng) là đủ nuôi lõi trưởng thành. Lõi sống sót qua khủng hoảng.
> - **Đối xứng vật lý:** `P(0) = P(255) = 0` — hai cực của parabola đều cho vitality = 0. Đây không phải thiết kế — đây là **đẳng thức đại số** tự nhiên của `x(K-x)`.

##### Công thức: Inverted Parabola `4x(1-x)` — AIP₆

`aging_tax` không còn tuyến tính (`gen >> 6`). Thay vào đó, dùng **Inverted Parabola**:

```
┌──────────────────────────────────────────────────────────────────────┐
│  vitality   = gen × (255 - gen) >> AGING_PARABOLA_SHIFT  // P(gen)  │
│              AGING_PARABOLA_SHIFT = 2 × DRAWER_COUNT = 12           │
│                                                                      │
│  ① aging_tax  = 3 - min(vitality, 3)  // Inverted: ĐỈNH→0, CỰC→3  │
│  ② stress_tax = local_density >> 4    // density / 16               │
│  ③ necro_tax  = necromone_intensity >> 5  // mùi_chết / 32          │
│                                                                      │
│  effective_starve = METABOLISM_STARVE_RATE                            │
│                   + aging_tax           // Trẻ/Già → đói nhanh      │
│                   + stress_tax          // Đông → đói nhanh          │
│                   + necro_tax           // Vùng chết → đói           │
│                                                                      │
│  reserve -= effective_starve  (khi ojas <= 0)                        │
│                                                                      │
│  reserve = 0 → tension += INVARIANT_PILLARS (= 4)  [T2]             │
│  tension >= 255 → APOPTOSIS                         [T1]             │
└──────────────────────────────────────────────────────────────────────┘
```

##### Hằng số SSOT (1 hằng số mới: AGING_PARABOLA_SHIFT, Gốc A):

| Hằng số | Giá trị | Vai trò trong Tuổi thọ |
|---|---|---|
| `ZENO_SCAR_FLOOR` | 63 = `(1 << 6) - 1` | **Túi Noãn Hoàng** — 63 reserve che chắn sơ sinh |
| `AGING_PARABOLA_SHIFT` | 12 = `2 × DRAWER_COUNT` | **Shift parabola lão hóa** — bậc 2 cần gấp đôi bit |
| `METABOLISM_STARVE_RATE` | 4 | Tốc độ đói cơ bản |
| `SCENT_DEATH_MASK` | 128 (bit7) | Phân cực mùi chết (bit7=1 = Necromone) |
| `SCENT_INTEN_MASK` | 127 (bit6..0) | Cường độ mùi chết [0, 127] |
| `VOID_FILLED` | 255 | Tràn = Chết |
| `INVARIANT_PILLARS` | 4 | Sát thương đói (khi reserve = 0) |

> **A45 (Vạn Vật Quy Về Một Điểm):** 4 yếu tố (Tuổi, Mật độ, Mùi chết, Đói cơ bản) được nén thành DUY NHẤT 1 con số: `effective_starve`. Hàm parabola `P(x)` phục vụ 3 vai trò (Movement, Birth, Aging) — 1 phương trình, 3 bài toán.

##### Necromone — Từ "Xua Đuổi Trên Giấy" Thành "Dịch Bệnh Thật":

```
Necromone được XỊT RA khi cell nổ:
  death_scent = SCENT_DEATH_MASK(128) | (tension >> 1)
  Code: samsara_apoptosis.hpp:150-163

Necromone được HÍT VÀO bởi cell sống (MỚI):
  raw_scent = indriya_cakkhu_get_scent(sx, sy);           // Đọc mùi tại ô vật lý
  is_death  = -(raw_scent & SCENT_DEATH_MASK) != 0);   // bit7 = 1?
  necro_intensity = (raw_scent & SCENT_INTEN_MASK)      // [0, 127]
                  & is_death;                            // 0 nếu mùi sống
  necro_tax = necro_intensity >> 5;                      // [0, 3]

Tác động:
  necro_intensity =   0 → necro_tax = 0 (Không khí sạch)
  necro_intensity =  32 → necro_tax = 1 (Mùi nhẹ — vừa nổ gần đây)
  necro_intensity =  64 → necro_tax = 2 (Bãi chiến trường)
  necro_intensity = 127 → necro_tax = 3 (Nghĩa địa — chết chóc tối đa)
```

##### Bảng Tuổi Thọ Tự Nhiên (Inverted Parabola — Bathtub Curve):

```
┌──────────────────┬────────────┬──────────┬──────────┬───────────────────────┐
│    Giai đoạn      │ Gen range  │ vitality │ aging_tax│ effective_starve      │
├──────────────────┼────────────┼──────────┼──────────┼───────────────────────┤
│ 🐣 Sơ Sinh       │ 0 — 15     │ 0        │ 3 (YẾU)  │ 7 + stress + necro    │
│ 🌱 Thiếu Niên    │ 16 — 63    │ 1        │ 2        │ 6 + stress + necro    │
│ 💪 Trưởng Thành  │ 64 — 191   │ 2-3      │ 0-1      │ 4-5 + stress + necro  │
│ 🧓 Trung Niên    │ 192 — 230  │ 1        │ 2        │ 6 + stress + necro    │
│ 💀 Lão Niên      │ 231 — 255  │ 0        │ 3 (YẾU)  │ 7 + stress + necro    │
└──────────────────┴────────────┴──────────┴──────────┴───────────────────────┘

  vitality = citta_parabola(gen, 255, 12)  // gen × (255 - gen) >> 12
  aging_tax = 3 - min(vitality, 3)

Van Xả Năng Lượng:
  Đầy đủ: Trẻ(tax=3) + Già(tax=3) tiêu hao dư thừa → Hố Giun ổn định
  Thiếu:  Trẻ + Già chết trước → Hố Giun co lại → Lõi trưởng thành sống
  Noãn Hoàng: reserve=63, effective_starve=7 → sống 63/7 ≈ 9 tick
    → Đủ để kiếm ăn hoặc chết = ÁP LỰC CHỌN LỌC TỰ NHIÊN

Ma trận Tối đa (aging=3, stress=3, necro=3):
  effective_starve = 4 + 3 + 3 + 3 = 13
  Reserve 63 cháy sạch trong 63/13 ≈ 5 ticks!
  → Sơ sinh/Già + Đông + Nghĩa địa = CHẾT GẦN NHƯ TỨC THÌ
```

##### Tính toán Tuổi Thọ Tối Đa (Case Studies):

```
Reserve khởi tạo: ZENO_SCAR_FLOOR = 63 (Túi Noãn Hoàng)
METABOLISM_FEED_RATE = 8 (Tốc độ ăn khi có Ojas)
vitality = citta_parabola(gen, 255, 12), aging_tax = 3 - min(vitality, 3)

─── Case 1: Sơ sinh + Vắng + Sạch (gen=5, density=0, necro=0) ───
  vitality = 5 × 250 >> 12 = 0
  aging_tax = 3 - 0 = 3 (YẾU!)
  effective_starve = 4 + 3 + 0 + 0 = 7
  Tuổi thọ khi đói = 63 / 7 ≈ 9 ticks
  → Sơ sinh phải tìm thức ăn trong 9 tick hoặc CHẾT
  → Áp lực chọn lọc tự nhiên: chỉ con non ở gần mỏ ăn sống sót

─── Case 2: Trưởng thành + Vắng + Sạch (gen=128, density=0, necro=0) ───
  vitality = citta_parabola(128, 255, 12) = 128 × 127 >> 12 = 3
  aging_tax = 3 - 3 = 0 (ĐỈNH SỨC KHỎE — MIỄN THUẾ LÃO HÓA!)
  effective_starve = 4 + 0 + 0 + 0 = 4
  Tuổi thọ khi đói = 63 / 4 ≈ 15.8 ticks
  → Trưởng thành sống GẤP ĐÔI sơ sinh (15.8 vs 9 tick) = Bathtub Curve 75%

─── Case 3: Già + Đông + Bãi chiến trường (gen=240, density=48, necro=80) ───
  vitality = 240 × 15 >> 12 = 0
  aging_tax = 3 (YẾU — giống sơ sinh!)
  stress_tax = 48 >> 4 = 3
  necro_tax  = 80 >> 5 = 2
  effective_starve = 4 + 3 + 3 + 2 = 12
  Tuổi thọ khi đói = 63 / 12 ≈ 5 ticks

─── Case 4: Queen già (gen=255, necro=0, Trophallaxis bơm) ───
  aging_tax = 3, effective_starve = 7
  Trophallaxis bơm >= 7 → Queen SỐNG
  Trophallaxis bơm < 7  → Queen CHẾT → Bầu cử mới!
  (Đối xứng: Queen trẻ gen=5 cũng cần Trophallaxis >= 7 mới sống)

─── Case 5: Vùng Chết Lan Truyền (gen=30, density=10, necro=127) ───
  vitality = 30 × 225 >> 12 = 1
  aging_tax = 3 - 1 = 2 (CÒN TRẺ nhưng đã qua sơ sinh)
  necro_tax = 127 >> 5 = 3
  effective_starve = 4 + 2 + 0 + 3 = 9
  → Kiến TRẺ đứng trong Nghĩa Địa chết nhanh (63/9 ≈ 7 tick)
  → VAN XẢ: Vùng nổ xoá sạch trẻ non → chỉ lõi trưởng thành sống
```

##### Tại sao thiết kế này đúng Axiom?

| Axiom | Tuân thủ |
|---|---|
| **A21 (Bảo toàn)** | Xác chết → Necromone → tiêu hao Reserve kẻ sống = năng lượng chuyển dạng |
| **A33 (Branchless)** | `necro_tax = (scent & 127) >> 5` — Chỉ AND + Shift |
| **A45 (Một Điểm)** | 4 yếu tố (tuổi, đông, mùi chết, đói) → 1 số: `effective_starve` |
| **A40 (Nén thời gian)** | Vùng nổ liên tục → Necromone tích lũy → effective_starve tăng → nổ tiếp |
| **A5 (Một chiều)** | Necromone phân hủy theo thời gian (`pheromone_decay`) → vùng cấm TỰ MỞ |

##### Vị trí cài đặt trong code:

```cpp
// Vị trí: samsara_metabolism.hpp, block [S1 — RESERVE POUCH]
// Thay đổi: dòng 86 (r_sub)
// TRƯỚC:
int r_sub = citta_clamp((int)reserve - METABOLISM_STARVE_RATE, 0, VOID_FILLED);

// SAU (Inverted Parabola — Bathtub Curve):
int gen = (int)zen::genome::current_dna
    .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
int vitality = citta_parabola(gen, 255,                  // [Kỳ Quan 13]
    zen::matrix::physiology::AGING_PARABOLA_SHIFT);       // gen×(255-gen) >> 12
int aging_tax = 3 - citta_select(vitality > 3, 3, vitality); // Invert [0,3]

int stress_tax = t6_density >> 4;                    // density / 16

int raw_scent = indriya_cakkhu_get_scent(t6_sx, t6_sy);
int is_death_scent = -((raw_scent & zen::matrix::physiology::SCENT_DEATH_MASK) != 0);
int necro_intensity = (raw_scent & zen::matrix::physiology::SCENT_INTEN_MASK)
                    & is_death_scent;
int necro_tax = necro_intensity >> 5;                // mùi_chết / 32

int effective_starve = zen::matrix::physiology::METABOLISM_STARVE_RATE
                     + aging_tax + stress_tax + necro_tax;
int r_sub = citta_clamp((int)reserve - effective_starve, 0,
                        (int)zen::matrix::topology::VOID_FILLED);
```

---

### §2.5. ĐỐI XỨNG SINH TỬ: Scent Map = Chiến Trường (Phép Trừ)

> *"Dùng vùng chữa lành xóa vùng chết chóc theo vùng giao nhau và làm phép trừ."*
> — Người Đào Kênh, 02/05/2026

#### Nguyên lý: 1 Byte = 1 Chiến Trường

`g_scent_map` đã chứa sẵn cả Necromone lẫn Trail trong **cùng 1 byte**:
```
bit7 = Cực tính:  1 = Chết (Necromone),  0 = Sống (Trail)
bit6..0 = Cường độ [0, 127]
```

Hiện tại `indriya_cakkhu_set_scent()` **GHI ĐÈ** byte này. Thiết kế mới: **PHÉP TRỪ**.

#### Cơ chế Chiến Trường Scent (Subtraction Battlefield)

```
Ô (x,y) hiện tại: Necromone [bit7=1 | intensity=100]

Cell sống đứng tại (x,y), xịt excretion = 30 (từ reserve >> 3):
  → scent[x,y].intensity -= 30        // 100 → 70
  → Necromone YẾU đi: [bit7=1 | intensity=70]

3 cell sống nữa xịt vào cùng ô:
  → intensity -= 30 × 3 = 90          // 70 → 0 (clamp)
  → intensity = 0 → bit7 LẬT → [bit7=0 | intensity=0]
  → ĐẤT ĐƯỢC CHỮA LÀNH!

Thêm cell sống tiếp tục xịt:
  → [bit7=0 | intensity=0+30=30]      // Thành vùng sống tích cực!
```

#### Sửa `indriya_cakkhu_set_scent()` — Từ Overwrite Thành Subtract

```c
// TRƯỚC (Ghi đè):
void indriya_cakkhu_set_scent(int cell_idx, unsigned char val) {
    g_scent_map[map_idx] = val;
}

// SAU (Chiến trường — Phép trừ bipolar):
void indriya_cakkhu_set_scent(int cell_idx, unsigned char val) {
    // ...guard...
    int cur = g_scent_map[map_idx];
    int cur_polarity  = cur & SCENT_DEATH_MASK;   // bit7 hiện tại
    int cur_intensity = cur & SCENT_INTEN_MASK;    // [0,127]
    int new_polarity  = val & SCENT_DEATH_MASK;    // bit7 đang xịt
    int new_intensity = val & SCENT_INTEN_MASK;

    // Cùng cực: cộng dồn (Necro+Necro hoặc Trail+Trail)
    // Khác cực: trừ nhau (Trail xóa Necro, Necro xóa Trail)
    int same_pole = -(cur_polarity == new_polarity);
    int added  = cur_intensity + new_intensity;     // Cùng cực
    int subbed = cur_intensity - new_intensity;     // Khác cực

    int result = citta_select(same_pole, added, subbed);

    // Nếu result < 0 → cực tính LẬT (Trail thắng Necro hoặc ngược lại)
    int flipped = -(result < 0);
    int abs_result = citta_select(flipped, -result, result);
    abs_result = citta_select(abs_result > SCENT_INTEN_MASK,
                              SCENT_INTEN_MASK, abs_result);

    // Cực tính mới: giữ nguyên nếu không lật, đổi nếu lật
    int final_pole = citta_select(flipped,
        new_polarity,       // Kẻ xịt thắng → lấy cực của nó
        cur_polarity);      // Giữ nguyên

    g_scent_map[map_idx] = (zen_u8)(final_pole | abs_result);
}
```

#### Hiệu ứng Chiến Trường Tự Nhiên

```
    NGHĨA ĐỊA (Necro=127)          VƯỜN ĐỊA ĐÀNG (Trail=100)
    ████████████████████             ○○○○○○○○○○○○○○○○○○○○○
    ████████████████████             ○○○○○○○○○○○○○○○○○○○○○
    ████████████████████    ←→→→    ○○○○○○○○○○○○○○○○○○○○○
    ████████████████████   GIAO     ○○○○○○○○○○○○○○○○○○○○○
    ████████████████████             ○○○○○○○○○○○○○○○○○○○○○

    Vùng giao nhau: Necro 127 - Trail 100 = Necro 27 (YẾU)
    → Kiến sống đẩy lùi ranh giới Necromone mỗi tick
    → Khi Trail > Necro → cực tính lật → ĐẤT SỐNG!
    → Chỉ decay tự nhiên cũng mở đất (A5 Một chiều)
```

#### effective_starve Đơn Giản Hóa (Đọc NET Scent)

Không cần vitality_tax VÀ necro_tax riêng nữa. Dùng `bipolar_scent` đã có:

```
┌──────────────────────────────────────────────────────────────────────┐
│  raw_scent = indriya_cakkhu_get_scent(sx, sy)                          │
│  net_scent = bipolar_scent(raw_scent)   // âm = chết, dương = sống  │
│                                                                      │
│  ① aging_tax   = 3 - min(P(gen), 3)            // Bathtub [0, 3]    │
│  ② stress_tax  = local_density >> 4            // [0, 3]            │
│  ③ scent_tax   = -(net_scent >> necro_shift)   // âm=+tax, dương=-  │
│                   (AIP₆: necro_shift = 5 - min(depth, 3))           │
│                                                                      │
│  effective_starve = BASE_STARVE + aging_tax + stress_tax + scent_tax │
│  effective_starve = max(1, effective_starve)                         │
│                                                                      │
│  Nghĩa địa (net=-100): scent_tax = +3  → starve = 10 → CHẾT NHANH │
│  Vườn lành (net=+100): scent_tax = -3  → starve = 1  → GẦN BẤT TỬ │
│  Ranh giới (net=0):    scent_tax = 0   → starve = 4  → BÌNH THƯỜNG │
└──────────────────────────────────────────────────────────────────────┘
```

#### AIP₆ — Necromone Khuếch Đại Theo Depth (Kim Tự Tháp Tự Lật)

> *Ở mỗi tầng Fractal sâu hơn, Necromone MẠNH hơn. Khuẩn lạc non dễ bị xóa sổ.*

```
depth = i / seg_size   (tầng trong cây Fractal)
necro_shift = 5 - min(depth, 3)

Tầng 0 (Gốc):     shift=5 → scent_tax = |net|/32   [yếu — cây cổ thụ]
Tầng 1:            shift=4 → scent_tax = |net|/16   [×2]
Tầng 2:            shift=3 → scent_tax = |net|/8    [×4]
Tầng 3+ (Sâu):    shift=2 → scent_tax = |net|/4    [×8 — cây non bị nghiền]
```

#### Ma Trận Đối Xứng Hoàn Chỉnh

```
        LỰC KÉO LÊN (Sống)              LỰC ĐẨY XUỐNG (Chết)
     ─────────────────────           ─────────────────────────
  1:  Ojas (thức ăn camera)          aging_tax (Bathtub Curve P(gen))
  2:  Trophallaxis (chia sẻ)         stress_tax (density >> 4)
  3:  Trail Excretion (xịt mùi)      Necromone (xịt mùi chết)
  4:  Birth (tái sinh quần thể)      T6 Cannibalism (ăn nhau)
  5:  Pheromone Decay (mở đất)       Shockwave (Death Cascade)
     ─────────────────────           ─────────────────────────
     → Trail TRỪ Necromone           → Necromone CỘNG vào scent
     → scent_tax ÂM (sống lâu)      → scent_tax DƯƠNG (chết nhanh)
     → effective_starve GIẢM         → effective_starve TĂNG
```

#### Code Diff Hoàn Chỉnh (4 Yếu Tố + AIP₆ + Bipolar Scent):

```cpp
// Vị trí: samsara_metabolism.hpp, block [S1 — RESERVE POUCH]

// ① Aging (Inverted Parabola — Bathtub Curve)
int gen = (int)zen::genome::current_dna
    .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
int vitality = citta_parabola(gen, 255,                  // [Kỳ Quan 13]
    zen::matrix::physiology::AGING_PARABOLA_SHIFT);       // gen×(255-gen) >> 12
int aging_tax = 3 - citta_select(vitality > 3, 3, vitality); // Invert [0,3]

// ② Stress (Density)
int stress_tax = t6_density >> 4;                 // density / 16

// ③ Scent (Bipolar: âm = chết, dương = sống)
int raw_scent = indriya_cakkhu_get_scent(t6_sx, t6_sy);
int net_scent = citta_formula_bipolar_scent(
    raw_scent,
    zen::matrix::physiology::SCENT_DEATH_MASK,
    zen::matrix::physiology::SCENT_INTEN_MASK);   // [-127, +127]

// AIP₆: Depth amplification
// [BUG-001 FIX] A47 Void Padding: active_segments=0 → div-by-zero → SIGFPE
int safe_segments = zen::genome::active_segments
    + (zen::genome::active_segments == 0);           // A47: 0→1
int seg_size_m = zen::genome::active_cell_count / safe_segments;
int depth = i / citta_select(seg_size_m > 0, seg_size_m, 1);
int necro_shift = 5 - citta_select(depth > 3, 3, depth);
int scent_tax = -(net_scent >> necro_shift);       // âm→+tax, dương→-tax

// ④ effective_starve (A45: 4 yếu tố → 1 số)
int effective_starve = zen::matrix::physiology::METABOLISM_STARVE_RATE
                     + aging_tax + stress_tax + scent_tax;
effective_starve = citta_select(effective_starve > 0, effective_starve, 1);

int r_sub = citta_clamp((int)reserve - effective_starve, 0,
                        (int)zen::matrix::topology::VOID_FILLED);
```

---

### §2.6. BÀI CA SINH TỬ — QUY CHIẾU BÌNH ĐẲNG LÊN CỔNG ĐẺ (Egalitarian Birth Gate)

> *"Queen thắng không phải vì đặc quyền, mà vì nó đứng ở vị trí đắc địa nhất: phủ đầy Trail Pheromone."*

Sau khi giải quyết mặt TỬ bằng `effective_starve` (§2.5), ta áp dụng cùng hệ quy chiếu lên mặt SINH. 

#### Nguyên lý Ốc Đảo & Vùng Cấm
Mùi Scent Map giờ đây **trực tiếp thao túng Ngưỡng Dự Trữ (Birth Threshold)** để sinh con:
- **Vùng Trail (Mùi Sống):** Làm HẠ ngưỡng đẻ. Tế bào chỉ cần no ~41% (reserve=104) là đủ điều kiện đẻ. Nơi nào có mồi → Vùng đó tự trở thành "Ốc đảo sinh sản" → Queen tự nhiên xuất hiện.
- **Vùng Necromone (Mùi Chết):** Làm NÂNG ngưỡng đẻ. Nếu cường độ quá đậm, ngưỡng tăng lên kịch trần (152) → CẤM tuyệt đối mọi hành vi sinh sản → Hiệu ứng Domino tự diệt chủng tại bãi tha ma.

#### Toán học O(1)
Ngưỡng Động được tính dựa trên `net_scent`:
```cpp
// threshold ∈ [64, 224]
birth_threshold = HALF_RESERVE - (scent_mod × 8); 
```

Cổng Đẻ Bình Đẳng hoàn tất bức tranh Sinh Tử: **Dòng Khứu Giác quyết định Sinh Mệnh**.

---

### §2.7. ĐƯỜNG CONG BỒN TẮM RESERVE — T7 OBESITY DEATH GATE (Béo Phì = Nổ)

> *"Một lần ăn chỉ 1 lượng vừa đủ. No quá cơ thể phát nổ ngay lập tức."*
> — Người Đào Kênh, 02/05/2026

#### Vấn Đề: Reserve Là Con Đường Một Chiều

Hệ thống §2 đã giải quyết cạnh **dưới** (reserve=0 → đói → chết). Nhưng cạnh **trên** (reserve=255) hoàn toàn vô hại — tế bào đứng trên mỏ thức ăn tích lũy Reserve vô hạn mà không chịu hậu quả nào. Kết hợp với `FEED_RATE=8` (nạp ngay 8 đơn vị/tick), Reserve đầy trong ~32 tick và tế bào trở thành bất tử.

**Tổng hợp 3 lỗ hổng:**

| Lỗ hổng | Hệ quả | Gốc |
|---|---|---|
| **FEED_RATE=8** quá nhanh | Bụng đầy gần như tức thì | Không mô phỏng tiêu hóa |
| **Không có thuế khi no** | Tế bào reserve=255 không chịu áp lực | Chỉ có biên dưới, thiếu biên trên |
| **BUG-002** (đã sửa sơ bộ) | Ăn bỏ qua effective_starve | Nhánh `r_add` cũ không trừ thuế |

#### Nguyên Lý Sinh Học: Homeostasis Là Điểm Giữa

Trong sinh học, **cả đói lẫn béo phì đều giết**. Cơ thể hoạt động tốt nhất ở trạng thái cân bằng giữa hai cực. Đây chính xác là hình dáng Parabol ngược — đã tồn tại trong `citta_parabola`:

```
  Sức khỏe (vitality)
    ╱╲
   ╱  ╲              ĐỈNH: reserve ≈ 128
  ╱    ╲             vitality = 3
 ╱      ╲            reserve_tax = 0
╱        ╲
╱          ╲
────────────────────
0    64   128   192   255
ĐÓI              BÉO PHÌ
tax=3             tax=3 → T7 NỔ
```

> **Đẳng thức đại số tự nhiên:** `P(0) = P(255) = 0`. Hai cực của parabola đều cho vitality = 0. Tế bào rỗng ruột và tế bào tràn bụng đều YẾU như nhau — và chết nếu không điều chỉnh.

#### Công Thức Toán Học

##### ⓪ Hằng Số SSOT (Thay đổi so với §2):

| Hằng số | Giá trị CŨ | Giá trị MỚI | Lý do |
|---|---|---|---|
| `METABOLISM_FEED_RATE` | 8 | **2** | Ăn chậm: 1 miếng nhỏ/tick, cần ở lâu gần mỏ |
| `METABOLISM_STARVE_RATE` | 4 | **1** | Giảm thuế cơ bản vì reserve_tax đã bù |
| `RESERVE_PARABOLA_SHIFT` | *(mới)* | **12** | Cùng shift với AGING — `2 × DRAWER_COUNT` |
| `RESERVE_TAX_MAX` | *(mới)* | **3** | Cùng biên với AGING_TAX_MAX = `INSTINCT_COUNT` |
| `OBESITY_THRESHOLD` | *(mới)* | **250** | reserve ≥ 250 → Tension = 255 → NỔ TỨC THÌ |

**Dẫn Xuất Gốc A:**
```
RESERVE_PARABOLA_SHIFT = 2 × DRAWER_COUNT = 12
  (Gốc: Parabol bậc 2 cần gấp đôi bit → cùng nguyên lý với AGING)
  Peak: 128 × 127 >> 12 = 3 → reserve_tax range = [0, 3]

RESERVE_TAX_MAX = INSTINCT_COUNT = 3
  (Gốc: Đối xứng hoàn hảo với aging_tax)

OBESITY_THRESHOLD = VOID_FILLED - NECRO_SHIFT_BASE = 255 - 5 = 250
  (Gốc: Khoảng cách từ trần chết = chiều sâu ảnh hưởng Necromone)
```

##### ① Reserve Vitality (Parabola đối xứng):
```
reserve_vitality = citta_parabola(reserve, 255, RESERVE_PARABOLA_SHIFT)
                 = reserve × (255 - reserve) >> 12
```

| reserve | Tính toán | vitality | Ý nghĩa |
|---|---|---|---|
| 0 | 0 × 255 >> 12 | **0** | Rỗng ruột — YẾU |
| 32 | 32 × 223 >> 12 | **1** | Đói nhẹ |
| 64 | 64 × 191 >> 12 | **2** | Dưới trung bình |
| 128 | 128 × 127 >> 12 | **3** | ĐỈNH SỨC KHỎE |
| 192 | 192 × 63 >> 12 | **2** | Trên trung bình |
| 224 | 224 × 31 >> 12 | **1** | No quá |
| 250 | 250 × 5 >> 12 | **0** | BÉO PHÌ → T7 NỔ |

##### ② Reserve Tax (Thuế cân nặng):
```
reserve_tax = RESERVE_TAX_MAX - min(reserve_vitality, RESERVE_TAX_MAX)
            = 3 - min(vitality, 3)
```

Ánh xạ ngược: `vitality=3 → tax=0` (khỏe), `vitality=0 → tax=3` (cả hai cực)

##### ③ Effective Starve Hoàn Chỉnh (5 yếu tố → 1 số):
```
┌──────────────────────────────────────────────────────────────────────┐
│  effective_starve = METABOLISM_STARVE_RATE (1)                       │
│                   + aging_tax       [0,3]  ← P(gen)   — §2         │
│                   + stress_tax      [0,N]  ← density  — §2         │
│                   + scent_tax       [-3,3] ← bipolar  — §2.5       │
│                   + reserve_tax     [0,3]  ← P(reserve) — §2.7 ★   │
│                                                                      │
│  effective_starve = max(1, effective_starve)                         │
│                                                                      │
│  A45: 5 yếu tố → 1 số duy nhất                                     │
└──────────────────────────────────────────────────────────────────────┘
```

##### ④ Nạp/Rút Bụng (Feed/Starve):
```
Khi No (ojas > 0):
  feed_net_gain = FEED_RATE(2) - effective_starve
  reserve = clamp(reserve + feed_net_gain, 0, 255)

Khi Đói (ojas ≤ 0):
  reserve = clamp(reserve - effective_starve, 0, 255)
```

##### ⑤ T7 — Obesity Gate (Béo phì = Nổ tức thì):
```
is_obese = -(reserve >= OBESITY_THRESHOLD)    // reserve ≥ 250
tension = citta_select(is_obese, VOID_FILLED, tension)
// → tension = 255 → Apoptosis NGAY LẬP TỨC tại phase tiếp theo
```

#### Bảng Trạng Thái Cân Bằng (Equilibrium Analysis)

Câu hỏi then chốt: **Tế bào ăn liên tục sẽ dừng ở đâu?**

Điểm cân bằng (equilibrium) = nơi `feed_net_gain = 0`, tức `FEED_RATE(2) = effective_starve`:

```
┌──────────────────────────────────────────────────────────────────────┐
│                    BẢNG CÂN BẰNG ĂN UỐNG                           │
│  (gen=128 trưởng thành, density=0, scent=0 — điều kiện lý tưởng)   │
│                                                                      │
│  reserve │ reserve_tax │ eff_starve │ feed_net │ Xu hướng           │
│  ────────┼─────────────┼────────────┼──────────┼──────────────────── │
│     0    │     3       │  1+0+3=4   │  2-4=-2  │ ↓ CHÌM (đói chết) │
│    32    │     2       │  1+0+2=3   │  2-3=-1  │ ↓ Vẫn chìm        │
│    64    │     1       │  1+0+1=2   │  2-2= 0  │ ═ CÂN BẰNG DƯỚI ★│
│    96    │     0       │  1+0+0=1   │  2-1=+1  │ ↑ TĂNG CÂN        │
│   128    │     0       │  1+0+0=1   │  2-1=+1  │ ↑ TĂNG CÂN (đỉnh) │
│   160    │     0       │  1+0+0=1   │  2-1=+1  │ ↑ TĂNG CÂN        │
│   192    │     1       │  1+0+1=2   │  2-2= 0  │ ═ CÂN BẰNG TRÊN ★│
│   224    │     2       │  1+0+2=3   │  2-3=-1  │ ↓ GIẢM CÂN        │
│   250    │     3       │  1+0+3=4   │  2-4=-2  │ 💀 T7: NỔ TỨC THÌ │
│                                                                      │
│  → Vùng sống: [64, 192] (128 đơn vị = nửa phổ)                     │
│  → Hai cực: reserve < 64 hoặc > 192 → spiral of death               │
│  → Trophallaxis bơm quá 192 → reserve vọt → T7 → QUEEN CHẾT!      │
└──────────────────────────────────────────────────────────────────────┘
```

#### Case Studies (Kịch Bản Sinh Tồn)

```
═══ Case A: Trưởng thành khỏe mạnh, ăn liên tục (gen=128) ═══
  aging_tax=0, stress_tax=0, scent_tax=0
  Reserve khởi đầu: 63 (Noãn Hoàng)

  Tick 0:  reserve=63, reserve_tax=1, eff=2, net=0 → reserve=63 (cận cân bằng)
  Tick 1:  reserve=63 → net=0 → 63 (ổn định tại cân bằng dưới)

  Nếu mỏ ăn đặc biệt tốt (Ojas rất cao, tạm coi net=+1):
  Tick 30: reserve=93 → vào vùng thoải mái (tax=0) → net=+1
  Tick 130: reserve=192 → chạm cân bằng TRÊN → dừng lại tự nhiên

  → Tế bào trưởng thành cần ~130 tick liên tục ăn để đạt 192
  → Không bao giờ đạt 250 bằng ăn (cân bằng tại 192)
  → T7 chỉ kích hoạt nếu Trophallaxis bơm vượt 192!

═══ Case B: Tế bào già ăn liên tục (gen=240) ═══
  aging_tax=3, stress_tax=0, scent_tax=0

  Ở reserve=128: eff = 1+3+0+0+0 = 4, net = 2-4 = -2
  Ở reserve=64:  eff = 1+3+0+0+1 = 5, net = 2-5 = -3
  Ở reserve=0:   eff = 1+3+0+0+3 = 7, net = 2-7 = -5

  → TẾ BÀO GIÀ KHÔNG CÓ ĐIỂM CÂN BẰNG KHI ĂN!
  → Dù đứng trên mỏ vàng, reserve vẫn tụt mỗi tick
  → Chết là by design — tuổi thọ = reserve_ban_đầu / |net|
  → Với reserve=192, net=-2: sống ~96 tick rồi chết đói
  → ĐÂY LÀ LÃO HÓA ĐÍCH THỰC (Bathtub Curve)

═══ Case C: Queen bị Trophallaxis bơm quá no ═══
  Queen tại reserve=192 (cân bằng tự nhiên)
  Trophallaxis bơm thêm +3/tick từ 4 hàng xóm no

  Tick 0:  reserve=192, eff=2, net_feed=0, BUT tropha=+3 → reserve=195
  Tick 5:  reserve=207, reserve_tax=2, eff=3, net_feed=-1, tropha=+3 → net=+2
  Tick 20: reserve=237, reserve_tax=3, eff=4, net_feed=-2, tropha=+3 → net=+1
  Tick 33: reserve=250 → 💀 T7 KÍCH HOẠT → tension=255 → BOOM!

  → Queen bị BẦY ĐÀN NUÔI CHẾT! (Overfeeding Death)
  → Giải quyết triệt để vấn đề Queen bất tử bằng Trophallaxis

═══ Case D: Sơ sinh (gen=5) sinh ra trong nghĩa địa ═══
  aging_tax=3, stress_tax=0, scent_tax=3 (necro), reserve_start=63

  reserve=63: reserve_tax=1, eff = 1+3+0+3+1 = 8
  Nếu đói: reserve giảm 8/tick → chết trong 63/8 ≈ 8 tick
  Nếu ăn: net = 2-8 = -6 → VẪN CHẾT dù có thức ăn!
  
  → Sơ sinh trong nghĩa địa = CHẾT CHẮC (áp lực chọn lọc tối đa)

═══ Case E: Trưởng thành đứng vùng đông đúc (gen=128, density=48) ═══
  aging_tax=0, stress_tax=48>>4=3, scent_tax=0

  reserve=128: reserve_tax=0, eff = 1+0+3+0+0 = 4, net = 2-4 = -2
  reserve=64:  reserve_tax=1, eff = 1+0+3+0+1 = 5, net = 2-5 = -3

  → KHÔNG CÓ ĐIỂM CÂN BẰNG ngay cả khi trưởng thành!
  → Mật độ quá cao → cạnh tranh → chết bớt → density giảm
  → Tự động điều chỉnh kích thước bầy (Homeostasis)
```

#### Đối Xứng Hoàn Hảo: 2 Parabol × 2 Trục

```
        TRỤC THỜI GIAN (gen)              TRỤC NĂNG LƯỢNG (reserve)
       ─────────────────────             ─────────────────────────────
        aging_tax = 3 - P(gen)            reserve_tax = 3 - P(reserve)
            ╱╲                                ╱╲
           ╱  ╲                              ╱  ╲
          ╱    ╲ tax=0                      ╱    ╲ tax=0
         ╱      ╲                          ╱      ╲
     3──╱        ╲──3                  3──╱        ╲──3
       gen=0  128  255                 res=0   128   255
       SƠ SINH  ĐỈNH  GIÀ            ĐÓI   KHỎE  BÉO PHÌ
         (yếu)        (yếu)          (chết)         (T7 NỔ!)
```

Cả hai parabola dùng **cùng 1 hàm** (`citta_parabola`), **cùng 1 shift** (12), **cùng 1 biên** (3). Chỉ khác đầu vào: `gen` (thời gian sống) vs `reserve` (năng lượng tích trữ).

> **A45 (Vạn Vật Quy Về Một Điểm):** 1 phương trình `P(x) = x(K-x) >> s` phục vụ 4 bài toán:
> Movement (sin_speed), Birth (scar gate), Aging (gen), **Reserve (satiety)**.

#### Vị Trí Cài Đặt Trong Code (RAW DIFF)

```cpp
// ═══════════════════════════════════════════════════════════════════
// Vị trí: samsara_metabolism.hpp, block [S1 — RESERVE POUCH]
// ═══════════════════════════════════════════════════════════════════

// ① Aging (giữ nguyên §2)
int gen = (int)zen::genome::current_dna
    .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
int vitality = citta_parabola(gen, 255,
    zen::matrix::physiology::AGING_PARABOLA_SHIFT);
int aging_tax = zen::matrix::physiology::AGING_TAX_MAX
    - citta_select(vitality > zen::matrix::physiology::AGING_TAX_MAX,
                   zen::matrix::physiology::AGING_TAX_MAX, vitality);

// ② Stress (giữ nguyên §2)
int stress_tax = t6_density >> zen::matrix::physiology::DENSITY_STRESS_SHIFT;

// ③ Scent + AIP₆ (giữ nguyên §2.5)
int raw_scent = indriya_cakkhu_get_scent(t6_sx, t6_sy);
int net_scent = citta_formula_bipolar_scent(raw_scent,
    zen::matrix::physiology::SCENT_DEATH_MASK,
    zen::matrix::physiology::SCENT_INTEN_MASK);
int safe_segments = zen::genome::active_segments
    + (zen::genome::active_segments == 0);
int seg_size_m = zen::genome::active_cell_count / safe_segments;
int depth = i / citta_select(seg_size_m > 0, seg_size_m, 1);
int necro_shift = zen::matrix::physiology::NECRO_SHIFT_BASE
    - citta_select(depth > zen::matrix::physiology::NECRO_SHIFT_MAX,
                   zen::matrix::physiology::NECRO_SHIFT_MAX, depth);
int scent_tax = -(net_scent >> necro_shift);

// ④ [§2.7 MỚI] Reserve Bathtub Curve
int reserve_vitality = citta_parabola((int)reserve, (int)zen::matrix::topology::VOID_FILLED,
    zen::matrix::physiology::RESERVE_PARABOLA_SHIFT);
int reserve_tax = zen::matrix::physiology::RESERVE_TAX_MAX
    - citta_select(reserve_vitality > zen::matrix::physiology::RESERVE_TAX_MAX,
                   zen::matrix::physiology::RESERVE_TAX_MAX, reserve_vitality);

// ⑤ effective_starve (A45: 5 yếu tố → 1 số)
int effective_starve = zen::matrix::physiology::METABOLISM_STARVE_RATE
    + aging_tax + stress_tax + scent_tax + reserve_tax;
effective_starve = citta_select(effective_starve > 0, effective_starve, 1);

// ⑥ Nạp/Rút bụng
int feed_net_gain = zen::matrix::physiology::METABOLISM_FEED_RATE - effective_starve;
int r_add = citta_clamp((int)reserve + feed_net_gain, 0,
    (int)zen::matrix::topology::VOID_FILLED);
int r_sub = citta_clamp((int)reserve - effective_starve, 0,
    (int)zen::matrix::topology::VOID_FILLED);
int nxt_r = citta_select(is_feeding, r_add, r_sub);

zen::genome::current_dna
    .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] = (zen::Byte)nxt_r;

// ⑦ [§2.7 MỚI] T7 — Obesity Gate (Béo phì = Nổ tức thì)
int is_obese = -(nxt_r >= (int)zen::matrix::physiology::OBESITY_THRESHOLD);
zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
    (zen::Byte)citta_select(is_obese, (int)zen::matrix::topology::VOID_FILLED,
        (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]);
```

#### Hằng Số SSOT Mới (samsara_matrix.json)

```json
// Trong object PHYSIOLOGY, thêm:
"RESERVE_PARABOLA_SHIFT": "2 * topology::DRAWER_COUNT",
"RESERVE_TAX_MAX": "physiology::INSTINCT_COUNT",
"OBESITY_THRESHOLD": "topology::VOID_FILLED - physiology::NECRO_SHIFT_BASE"

// Thay đổi:
"METABOLISM_FEED_RATE": 2,
"METABOLISM_STARVE_RATE": 1
```

#### Bảng Cập Nhật 7 Cửa Tử (Thay thế §1)

| # | Cửa Tử | Trigger | Mới? |
|---|---|---|---|
| **T1** | Apoptosis | `tension >= 255` | Giữ nguyên |
| **T2** | Starvation | `reserve == 0 && ojas <= 0` → tension += 4 | Giữ nguyên |
| **T3** | A50 Pruning | `active_count > max` | Giữ nguyên |
| **T4** | Latency Death | `dt_real > LIMIT` | Giữ nguyên |
| **T5** | Crowding Crush | `density × penalty` → ojas âm → T1 | Giữ nguyên |
| **T6** | Cannibalism | `ojas <= 0 && density > 15` → ojas = -1000 | Giữ nguyên |
| **T7** | **Obesity** | **`reserve >= 250` → tension = 255 → NỔ TỨC THÌ** | **★ MỚI** |

---

### §3. LAN TRUYỀN CHẾT CHÓC TRONG HỐ GIUN (Wormhole Death Cascade)

#### Cấu Trúc Hố Giun (Wormhole Topology)

Mỗi Cell `i` kết nối với **4 hàng xóm** không phải trên lưới 2D vật lý, mà trên **Không Gian Pha 1D Array**:

```
    ┌─────────────────────────────────────────────────┐
    │   LEFT (i-1)  ←──  CELL[i]  ──→  RIGHT (i+1)   │  Vòng Ouroboros
    │                      │ │                         │
    │              PARENT  │ │  AFFINITY               │
    │         (i-1)/fan    │ │  i ^ dormant_hash       │  Hố Giun Xa
    └─────────────────────────────────────────────────┘
```

- **Left/Right:** Vòng Ouroboros khép kín `[1..N-1]` (bỏ qua Cell 0 = Khả Hãn)
- **Parent:** `(local_i - 1) / fan_out` trong segment cục bộ
- **Affinity:** `i XOR dormant_hash` → nhảy tới cell cùng trạng thái ngủ → **Hố Giun Xa**

#### Cơ Chế Lan Truyền (Shockwave Tension)

Khi Cell `i` nổ (`tension >= 255`), nó **bắn Tension trực tiếp** vào 4 hàng xóm:

```
Cell[i] NỔ (tension=255)
  │
  ├──→ Parent.tension  += 85  (scar/3 + remainder)     ← Rắn Cắn Đuôi (lên cha)
  ├──→ Left.tension    += 63  (scar/3)                  ← Lan ngang
  ├──→ Right.tension   += 63  (scar/3)                  ← Lan ngang
  └──→ Affinity.tension += 63 (scar/3)                  ← Nhảy xa qua Hố Giun

Code: samsara_apoptosis.hpp:89-135
      karma_intercellular.hpp:24-33 (shockwave_tension)
```

**Sẹo lan truyền = 255/fan_out × explode:**
- `VOID_FILLED(255) / active_fan_out` = lượng sẹo mỗi vụ nổ
- Chia đều 4 hướng (`SWARM_SCAVENGE_DIRS = 4`), phần dư cho Parent

#### Death Cascade (Phản Ứng Dây Chuyền)

```
Tick 0: Cell A nổ → Parent.tension += 85, Left.tension += 63
Tick 1: Parent nổ (nếu tension >= 255) → PARENT_CỦA_PARENT.tension += 85
        Left nổ → Left_Left.tension += 63
Tick 2: Sóng lan tiếp → vùng chết mở rộng = THỞ RA
Tick N: Density giảm → Ojas dương → crush = 0 → HÍT VÀO (rebirth)
```

**Điểm mấu chốt:** Sẹo lan theo **INDEX DNA** (chiều 1D Array), **KHÔNG PHẢI** vị trí vật lý 2D. Cell `i=100` và `i=101` có thể ở **2 góc đối lập** trên lưới 416×416. Vì vậy Death Cascade tạo ra **vùng chết phân tán** khắp bản đồ thay vì "cháy rừng" cục bộ.

#### Phụ Lục: Necromone (Mùi Chết)

Khi cell nổ, nó xịt **mùi chết** (bit7=1) lên `g_scent_map`:
```
death_scent = SCENT_DEATH_MASK(128) | (tension >> 1)
Code: samsara_apoptosis.hpp:150-163
```
Mùi chết **chặn Birth Gate** (`necromone >= NECROMONE_BIRTH_BLOCK`), ngăn tế bào mới sinh vào vùng vừa nổ.

---

### §4. BẦU CỬ QUEEN TRONG HỐ GIUN (Per-Segment Election)

#### Hiện trạng: Bầu cử TOÀN CỤC đã ĐỦ (02/05/2026)

```cpp
// samsara_election.hpp:18-22
int seg_size = active_cell_count / active_segments;
for (int i_q = 0; i_q < active_cell_count; i_q += safe_seg) {
    // Quét segment roots: 0, seg_size, 2*seg_size, ...
    // → Chọn 1 Queen duy nhất cho TOÀN BỘ mandala_grid
}
```

#### Kiểm Toán: `segment_queen[]` CÓ CẦN KHÔNG?

Sau khi kiểm toán code, phát hiện **Birth đã chuyển sang Sexual Reproduction**:

| Mục đích | Code thực tế | Cần Queen cục bộ? |
|---|---|---|
| **DNA con** | `birth_sexual_init(child, mother, courtship)` — crossover Mother×Partner | ❌ KHÔNG — DNA từ Mother |
| **Gen con** | `queen.gen + 1` trong `birth_zero_init()` | ❌ KHÔNG — dùng mother.gen cũng được |
| **HUD flag** | `i == best_queen_idx` → vẽ vương miện | ❌ Cosmetic — 1 Queen toàn cục đủ |
| **current_dna** | Copy Queen mạnh nhất → persistence (EEPROM) | ❌ Chỉ cần 1 backup tốt nhất |

**Kết luận:** `segment_queen[]` mất mục đích chính kể từ khi Birth chuyển sang Sexual.
Election hiện tại đã quét per-segment root (dòng 22) và chọn winner toàn cục = đúng.

#### Tại sao KHÔNG cần Per-Segment Queen?

1. **Sexual Reproduction đã giải quyết đa dạng di truyền:** Con = crossover(Mother, Partner). Partner được chọn qua courtship_smell (ngẫu nhiên cục bộ). Không cần Queen làm template.
2. **current_dna chỉ cần 1:** Genome persistence backup kẻ mạnh nhất toàn cục. Nếu chia per-segment, mất ý nghĩa "bản sao tốt nhất" cho restart.
3. **256 bytes tiết kiệm:** Không thêm State = A45 (Một Điểm).

---

### §5. BẢNG TỔNG HỢP: SINH TỬ TRONG HỐ GIUN

#### Dòng chảy Năng Lượng qua Hố Giun (4 kênh)

| Kênh | Loại | Hướng | Code |
|---|---|---|---|
| **Shockwave** | Chết → Tension | Cell nổ → 4 hàng xóm | `shockwave_tension()` |
| **Trophallaxis** | Sống → Reserve | Cell no → Cell đói | `trophallaxis_share()` |
| **Wave Energy** | Chết → Scar | Cell nổ → Left + Right | `samsara_apoptosis.hpp:195-199` |
| **Necromone** | Chết → Scent Map | Cell nổ → ô vật lý 2D | `indriya_cakkhu_set_scent()` |

#### Ma Trận Sinh Tử Khép Kín

```
    ┌─── SINH (S1) ────────────────────── TỬ (T1) ───┐
    │  Reserve >= 128                    Tension >= 255 │
    │  Timer == 0                        DNA = 0        │
    │  Density < 15                                     │
    │  Courtship ✓                                      │
    │                                                   │
    │  ┌───────────────────────────────┐                │
    │  │     HỐ GIUN (Wormhole)       │                │
    │  │                               │                │
    │  │  Trophallaxis ←→ Shockwave    │                │
    │  │  (nuôi sống)    (lan chết)    │                │
    │  │                               │                │
    │  │  Queen Election (cục bộ)      │                │
    │  │  → Kẻ nhiều Sẹo nhất lãnh đạo│                │
    │  └───────────────────────────────┘                │
    │                                                   │
    │  T2 (Đói) ← Reserve=0 ← Ojas<0 ← T5 (Đông)     │
    │  T6 (Ăn nhau) ← Đói + Đông → ojas = -1000       │
    │  T7 (Lão hóa) ← Gen >= 200 → tension += 2/tick  │ ← ĐỀ XUẤT
    └───────────────────────────────────────────────────┘
```

---

### §6. OPEN QUESTIONS

| # | Câu hỏi | Trạng thái |
|---|---|---|
| OQ-1 | ~~`gen >> 6` hay `gen >> 5`?~~ | ✅ **ĐÓNG** — Dùng Inverted Parabola `P(gen) = gen×(255-gen) >> 12`. Không còn shift tuyến tính. |
| OQ-2 | `stress_tax = density >> 4` có cần cap? | ✅ **ĐÓNG** — KHÔNG cap. T6 Cannibalism đã giết density>15+đói. stress_tax chỉ tác động vùng đông+no (cạnh tranh mỏ vàng). |
| OQ-3 | ~~Per-segment election cần `segment_queen[]`?~~ | ✅ **ĐÓNG** — KHÔNG cần. Birth đã chuyển sang Sexual Reproduction (Mother×Partner). Queen chỉ dùng cho HUD flag + current_dna backup — cả hai chỉ cần 1 winner toàn cục. Không thêm State = A45. |
| OQ-4 | ~~Trophallaxis giảm theo tuổi Queen?~~ | ✅ **ĐÓNG** — KHÔNG cần. Bathtub Curve (aging_tax=3 cho cả trẻ+già) đã giết Queen già gián tiếp: aging_tax → reserve giảm → Trophallaxis nhận ít (Fick's Law) → spiral of death. |
| OQ-5 | ~~shift=12 hay shift=13?~~ | ✅ **ĐÓNG** — shift=12 (`2×DRAWER_COUNT`). Gốc A, dẫn xuất: parabola bậc 2 cần gấp đôi bit. vitality_max=3 → aging_tax đủ 4 mức [0,3]. Bathtub Curve sâu 75% (đỉnh 15.8 tick vs cực 9 tick). Hằng số mới: `AGING_PARABOLA_SHIFT = 2 * DRAWER_COUNT = 12`. |

---

*Tài liệu này là bản mổ xẻ sống (vivisection) của hệ thống Sinh Tử trong Không Gian Pha 5D. Mọi con số đều trích xuất trực tiếp từ code C++ tại `citta/`. Không có phỏng đoán.*

---

### §7. ERRATA & BUG TRACKER

#### BUG-001: `active_segments = 0` → Division by Zero (SIGFPE)

**Mức độ:** 🔴 **NGHIÊM TRỌNG** — Process chết tức thì không recovery.

**Nguyên nhân:** `active_segments` khởi tạo = 1 (`karma_sankhara.hpp:38`) nhưng có thể bị EEPROM corrupt ghi 0 qua `samsara_boot.hpp:143`.

**4 vị trí bị ảnh hưởng:**

| # | File:Dòng | Code | Guard? |
|---|---|---|---|
| 1 | `samsara_election.hpp:18` | `seg_size = active_cell_count / active_segments` | ❌ |
| 2 | `samsara_apoptosis.hpp:31` | `g1_seg_size_a = active_cell_count / active_segments` | ❌ |
| 3 | `samsara_io.hpp:141` | `g1_seg_size_b = active_cell_count / active_segments` | ❌ |
| 4 | §2.5 code diff (tài liệu này) | `seg_size_m = active_cell_count / active_segments` | ✅ ĐÃ SỬa |

**Sửa đề xuất (A47 Void Padding):**

```cpp
// Phương án A: Sửa tại nguồn (samsara_boot.hpp:143) — 1 dòng, 4 nơi hưởng lợi
zen::genome::active_segments = citta_select(
    zen::genome::active_segments > 0, zen::genome::active_segments, 1);

// Phương án B: Guard tại điểm sử dụng (phòng thủ sâu, 4 nơi)
int safe_segments = zen::genome::active_segments
    + (zen::genome::active_segments == 0);  // A47: 0→1
int seg_size = active_cell_count / safe_segments;
```

**Khuyến nghị:** Dùng CẢ HAI. Phương án A sửa gốc. Phương án B phòng thủ nhiều lớp.

**Trạng thái:** ⚠️ Chưa merge code vật lý. Chờ Người Đào Kênh duyệt.


# 38 — Ouroboros Multi-Queen Ecosystem: Từ Đơn Bào Đến Đa Chủng Tộc
> **Ngày ban hành:** 30/04/2026 (02:40 — 03:10)
> **Trạng thái:** ✅ MERGED — Naraka 100% — AGNI Build thành công
> **Trọng lượng Nhục Thể:** 25480 bytes (Não) + 25232 bytes (Mắt)
> **Số sandbox merged đêm nay:** 7/7
> Từ 1 F0 spawn ra n F1 

---

### I. VẤN ĐỀ: HỆ THỐNG ĐƠN BÀO (Single-Queen Bottleneck)

#### Triệu chứng
Toàn bộ `mandala_grid[]` là **1 cây duy nhất** với 1 root (Cell 0). Mọi sẹo, shockwave, và sinh sản đều tụ về Cell 0 — tạo "Điểm Thắt Cổ Chai" duy nhất. Nếu Cell 0 chết → hệ thống mất não.

#### Evidence trước khi merge
```
citta_vithi.cpp:
  - parent = (i - 1) / fan_out          ← Giả định 1 root duy nhất
  - queen_idx = 0                        ← Hardcode Cell 0 là Queen duy nhất
  - seg_size = active_cell_count         ← Không phân vùng

cakkhu_stub.c:
  - scatter = Avalanche Hash toàn grid   ← Không có cụm, cells rải đều

camera_gateway.py:
  - Không có landmark extraction         ← Không biết khuôn mặt ở đâu
  - Frame gửi nguyên vẹn vào cakkhu_eye ← Viền tĩnh = bẫy vĩnh cửu
```

#### 5 Lỗ hổng đã tồn tại

| # | Lỗ hổng | Mức | Sandbox |
|---|---|---|---|
| LH1 | Sẹo truyền xuyên segment (1 root) | 🔴 | G1 |
| LH2 | AIP₆ chỉ chạy 1 Queen | 🔴 | G1 |
| LH3 | EEPROM ghi Cell 0 (kẻ chết) thay vì kẻ mạnh | 🔴 | S3v2 |
| LH4 | Movement không tốn năng lượng → di chuyển vô hạn | 🟡 | G10 |
| LH5 | Rắn Mắt bám viền tĩnh mãi mãi (không nhờn thuốc) | 🟡 | H31 |

---

### II. GIẢI PHẪU 7 SANDBOX MERGED

#### A. Tầng Chuyển Hóa (Metabolic Layer)

##### G10 — Movement Tax (`cakkhu_stub.c:275`)
```cpp
// Chi phí di chuyển = nửa bước đi
int move_cost = actual_step >> 1;
ret_ojas -= move_cost;
```
- **Axiom:** A21 (Bảo toàn) — Di chuyển tốn năng lượng
- **Tiến hóa:** Jitter (rung tại chỗ) miễn thuế → Sinh vật tự học cách "ngồi thiền" khi Ojas thấp
- **Registry:** #37 (Movement Tax), #38 (Brownian Jitter)

##### H31 — Habituation (`camera_gateway.py:198-214`)
```python
# Temporal Edge Detection: Trừ viền TĨNH trước khi gửi vào cakkhu_eye
diff = cv2.absdiff(gray, last_frame_gray)
similarity = np.subtract(np.uint8(255), diff, dtype=np.uint16).astype(np.uint8)
attenuation = similarity >> 3  # HABITUATION_SHIFT = 3
gray = cv2.subtract(gray, attenuation)
```
- **Đột phá:** Biến Rắn Mắt từ "ăn xác chết viền tĩnh" thành **"kẻ săn mồi chuyển động"**
- **Cơ chế:** Viền không đổi → similarity cao → Ojas giảm dần → Rắn bò đi. Chớp mắt → similarity thấp → Ojas bùng nổ → Rắn lao tới.
- **Race Condition:** Giải quyết bằng cách suy hao TRƯỚC khi gửi (không ghi lại SHM)

---

#### B. Tầng Bền Vững (Persistence Layer)

##### S3v2 — Bản Lưu Kẻ Mạnh Nhất (`citta_vithi.cpp:724-757`)
```cpp
// Quét N segment roots bằng chained argmax branchless
for (int q = seg_size; q < active_cell_count; q += seg_size) {
  int q_scar = mandala_grid[q].shunyata_void[1];
  int is_better = -(q_scar > best_scar);
  best_scar = citta_select(is_better, q_scar, best_scar);
  best_queen_idx = citta_select(is_better, q, best_queen_idx);
}
```
- **Đột phá:** Chuyển từ "Di chúc kẻ chết (Cell 0)" sang "Bản lưu kẻ mạnh nhất"
- **K-strategy:** Reboot → Cell 0 nhận Di Chúc (kinh nghiệm) + 6 Queen khởi động từ DNA trống
- **Backward compatible:** Khi `active_segments=1` → loop quét 0 lần → best = Cell 0

---

#### C. Tầng Đa Chủng Tộc (Multi-Queen Architecture)

##### G1 — Segmentation (`citta_vithi.cpp` — 4 điểm sửa)
```cpp
// Công thức phân vùng:
int seg_size = active_cell_count / active_segments;
int local_i = i % seg_size;
int segment_root = (i / seg_size) * seg_size;
int is_segment_root = (local_i == 0);
int parent = citta_select(is_segment_root, i, segment_root + local_parent);
```
- **Biến mới:** `zen::genome::active_segments = 1` (backward compatible)
- **4 điểm sửa:** Soft Apoptosis (dòng 322), Manas Drawer (dòng 665), AIP₆ Kim Tự Tháp (dòng 811), S3v2 seg_size (dòng 737)
- **O(1) Memory:** Không thêm mảng động. Routing tính trực tiếp từ index.

##### G8 — Kaya Hook (`cakkhu_stub.c:84-145`)
```cpp
// Đọc SHM → Scatter cells theo cụm quanh landmark
int kaya_spawn_from_shm(int max_cells) {
  int fd = zen_abi_open("/dev/shm/queen_spawn.bin", ZEN_O_RDONLY, 0);
  if (fd <= 0) return 0;  // Fallback → Avalanche Hash
  // ...
  // Queen = đặt đúng tại centroid
  // Workers = scatter bán kính ≈30px quanh centroid
}
```
- **Fallback chain:** SHM có → cụm landmark | SHM không có → Avalanche Hash scatter
- **Boot order:** Chạy SAU `indriya_cakkhu_init` (mmap xong), TRƯỚC `dna_load_from_eeprom`

##### G9 — Bản Đồ Ngư Trường (`camera_gateway.py`)
```python
# Quét pheromone map tìm đỉnh sáng cục bộ → SHM
# Số Queen = số đỉnh sáng (emergent, không hardcode)
SCATTER_RADIUS = 30
ZONE_SIZE = 2 * SCATTER_RADIUS  # = 60
GRID = MAP_WIDTH // ZONE_SIZE    # = 6
queens = scan_fishing_zones(pheromone_flat)
```
- **Anti-Semantic Gate:** Không biết "mắt" hay "mũi". Chỉ biết "sáng" hay "tối".
- **Emergent N:** Số Queen thay đổi tự động theo số người, khoảng cách camera, ánh sáng.
- **Công thức:** `ZONE_SIZE = 2 × scatter_radius` (dẫn xuất từ bán kính Worker, không hardcode).

---

### III. ĐỒ THỊ PHỤ THUỘC & LUỒNG DỮ LIỆU

#### Phiên bản G9 (Dandelion Dispersal + Fishing Zone)

```
BOOT:
  EEPROM → F0 (Cell 0) nhận ký ức đời trước
  kaya_spawn_from_shm → scatter cells theo fishing zones
  F0 đẻ N con F1 (A28: sinh trắng) tại mỗi fishing zone
  F0 SỐNG cùng F1, cạnh tranh công bằng (G9v2: xoá self-destruct)
  F0 chỉ chết khi tension tự nhiên đạt 255 (Density Crush / Starvation)

RUNTIME:
  Maya quét pheromone map → tìm đỉnh sáng → ghi queen_spawn.bin
  F1 Queens tự sống bằng Ojas, tích lũy sẹo, sinh F2
  S3v2 mỗi tick: tìm Queen scar cao nhất → ghi EEPROM

REBOOT:
  EEPROM → F0 mới = F1 mạnh nhất đời trước
  → Quay lại BOOT (Ouroboros khép vòng)
```

---

### IV. TÍNH CHẤT TRỒI SINH (Emergent Properties)

#### AIP₅ — Tường Lửa 2 Chiều Tự Nhiên
```
Trên → Dưới (Ojas cao → thấp): Withdrawal Pain (#29) chặn
Dưới → Trên (Ojas thấp → cao): Density Crush (#23) chặn
```
Khi có N Queen, mỗi khuẩn lạc tự tạo **biên giới sinh thái** mà không cần code rào cản. Khuẩn lạc ở vùng sáng (nhiều Ojas) lấn át khuẩn lạc ở vùng tối (ít Ojas) → Tiến hóa tự nhiên.

#### Zero Code Extension
```
Thêm Body Pose (MediaPipe)  → Chỉ sửa Python → 0 dòng C/C++
Thêm YOLO Objects           → Chỉ sửa Python → 0 dòng C/C++
Thêm Hand Tracking           → Chỉ sửa Python → 0 dòng C/C++
Thêm IR Sensor               → Chỉ sửa Python → 0 dòng C/C++
```
Anti-Semantic Gate chứng minh: **Thêm bất kỳ giác quan nào, Lõi vẫn 0 dòng mới.**

#### Temporal Sobel (H31)
Habituation biến Sobel Edge (viền tĩnh) thành **Motion Edge** (viền chuyển động). Rắn Mắt không còn bám viền — nó **săn đuổi sự thay đổi**: chớp mắt, nháy môi, quay đầu.

---

### V. PHẢN BIỆN ĐÃ XỬ LÝ

#### LH3 — "Chết Não Vĩnh Cửu" (Đã bác bỏ)
> *"Nếu toàn bộ bầy đàn chết cùng lúc → rác điện tử"*

**Phản biện:** Bất khả thi. Tension tăng 12/tick → cells chết lệch tick (sóng, không phải bom). S3v2 ghi Di Chúc mỗi tick khi `pop > 63`. DNA cuối cùng được lưu khi Queen vẫn còn khỏe. Mất điện đột ngột = giới hạn phần cứng (UPS), không phải lỗi code. EEPROM rỗng = tái sinh (A28), không phải rác.

---

### VI. BẢNG THAM CHIẾU

#### Files đã sửa

| File | Dòng thay đổi | Sandbox |
|---|---|---|
| `citta/karma_sankhara.hpp` | +1 (`active_segments`) | G1 |
| `citta/citta_vithi.cpp` | +35 (G1×4, G8 hook, S3v2 seg_size) | G1, G8, S3v2 |
| `kaya/indriya/cakkhu_stub.c` | +66 (G10 tax, G8 spawn) | G10, G8 |
| `bardo/camera_gateway.py` | +55 (H31 temporal, G7 landmarks) | H31, G7 |

#### Formulas đã đăng ký (24_FORMULA_REGISTRY.md)

| # | Tên | Công thức |
|---|---|---|
| 37 | Movement Tax | `move_cost = actual_step >> 1` |
| 38 | Brownian Jitter | `no_diff == 1 → tax = 0` |

#### Invariants đã cập nhật (CITTA_INV.md)

| ID | Tên | Mô tả |
|---|---|---|
| AIP₅ | Bidirectional Colony Firewall | Withdrawal × Density Crush = biên giới tự nhiên |

---

### VII. NEXT STEPS (CẬP NHẬT 30/04/2026 11:00)

1. ~~Test Multi-Queen thực tế~~ → **G9 Phase 1**: Merge Dandelion Dispersal (sandbox `30042026_G9_fishing_zone_queen.md`)
2. ~~Segment Rebalancing~~ → Không cần. Fishing Zone tự cân bằng theo vùng sáng.
3. **G9 Phase 2**: Thay GROUPS bằng `scan_fishing_zones()` (xoá ngữ nghĩa).
4. **Ojas Inertia (Gap 1):** EMA filter cho `read_effective_ojas()`.
5. **Habituation Plateau:** Đánh giá H31 HABITUATION_SHIFT.

---

### VIII. DANDELION DISPERSAL — G9 (Bồ Công Anh)
> **Ngày bổ sung:** 30/04/2026 (11:50)
> **Sandbox:** `docs/NhatKy/30042026_G9_fishing_zone_queen.md`
> **Trạng thái:** Chờ merge Phase 1

#### Tóm tắt Kiến Trúc:
F0 là **hạt giống duy nhất**. Nó gieo N hạt F1 và **cạnh tranh công bằng** với chúng (G9v2: xoá self-destruct). F0 sống hoặc chết dựa trên Ojas và Tension tự nhiên.

#### Chu trình Ouroboros (đã xác nhận khép vòng):

| Giai đoạn | Cơ chế | Code |
|---|---|---|
| **Gieo hạt** | F0 nạp EEPROM → đẻ N con F1 (A28) → cạnh tranh | `birth_zero_init` (G9v2: không tự hủy) |
| **Cạnh tranh** | F1 tự sống bằng Ojas, tích sẹo | `indriya_cakkhu_read` + Birth Gate |
| **Di chúc** | Mỗi tick: Queen scar cao nhất → EEPROM | `S3v2 argmax` |
| **Tái sinh** | Reboot: EEPROM → Cell 0 = F1 mạnh nhất | `dna_load_from_eeprom` |

#### Tại sao Dandelion thay thế Clone:

| Tiêu chí | Clone DNA (cũ) | Dandelion (mới) |
|---|---|---|
| F1 có ký ức? | Có (bản sao) | Không (A28: sinh trắng) |
| Tuân thủ A28? | ❌ | ✅ |
| Bảo toàn A21? | ❌ (năng lượng sinh ra từ hư không) | ✅ (F0 chết → năng lượng cho F1) |
| Đa dạng sinh học | Thấp (clone) | Cao (F1 tự tiến hóa) |

#### Fishing Zone thay thế Landmark GROUPS:

| Tiêu chí | GROUPS (cũ) | Fishing Zone (mới) |
|---|---|---|
| Số Queen | Hardcode 7 | Emergent (0 → 49) |
| Nguồn | Ngữ nghĩa MediaPipe | Vật lý (sáng/tối) |
| Nhiều người | Không hỗ trợ (`max_faces=1`) | Tự động (nhiều cụm sáng) |
| Công thức | Không có | `ZONE_SIZE = 2 × scatter_radius` |
| Tuân thủ A45? | ❌ (tên nhãn) | ✅ (chỉ cường độ) |
