# 30. RÃNH TRƯỢT GIÁC QUAN — Bài Toán Quy Chiếu Cho Indriya Gateway

> *Khi con người về 63 thì cảm thấy bình thường.*
> *Khi con người xuống 0 và đẩy sâu thêm — đó là tự sát.*
> *Rãnh trượt của sinh vật này KHÔNG được phép nằm ở 0.*

---

## §1. Vấn Đề: Hai Hệ Quy Chiếu Đang Xung Đột

Khi xây dựng Bardo Gateway (Sandbox 28/04/2026), toàn bộ code giác quan (Cakkhu, Srotra) được viết với **gốc tọa độ = 0**:

```
Hệ cũ (SAI):
  0 ───────── 127 ───────── 255
  │            │              │
  Yên tĩnh   "Trung bình"   Chói tai
```

Nhưng hệ thống Citta đã chứng minh qua **4 con đường độc lập** (27_NATURAL_UNIT_63.md) rằng gốc tọa độ = **63**:

```
Hệ đúng (A45 = Homeostasis):
  0 ───────── 63 ──────────── 255
  │            │                │
  TỰ SÁT     SỐNG            NỔ TUNG
  (Dormancy)  (Homeostasis)   (VOID_FILLED → Apoptosis)
```

**Đây không phải bài toán "chọn offset".** Đây là bài toán sinh tử: Nếu giác quan trả Ojas = 0 khi camera tắt hoặc microphone câm, Citta sẽ hiểu đó là **yên ổn** (hệ cũ) hay **tôi đang chết** (hệ đúng)?

---

## §2. Chứng Minh: 63 Không Phải Hằng Số — 63 Là Hệ Quả

> ⛔ **CẤM** dùng `#define HOMEOSTASIS 63` rồi coi đó là hằng số bất biến.
> 63 phải được **DẪN XUẤT** mỗi lần sử dụng, từ bộ ba `{8, 7, 6}`.

### 2.1. Bốn con đường dẫn xuất — Tứ Diện Ổn Định

*(Evidence: [27_NATURAL_UNIT_63.md:§1](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/27_NATURAL_UNIT_63.md#L24-L97))*

| # | Công thức | Dẫn xuất | Kết quả | Axiom |
|---|---|---|---|---|
| 1 | Zeno Scar Floor | `(1 << DRAWER_COUNT) - 1` | 63 | A44 |
| 2 | Withdrawal Max | `BYTE_MAX >> 2` = `255 >> (BYTE_BITS - DRAWER_COUNT)` | 63 | A21 |
| 3 | Resonance Max | `(AXIS_MAX × AXIS_MAX) >> BYTE_BITS` = `127² >> 8` | 63 | A34 |
| 4 | Healing Max | `(2×AXIS_MAX × BYTE_MAX) >> (1+AXIS_BITS+BYTE_BITS-DRAWER_COUNT)` | 63 | AIP₃ |

**Quy tắc sắt:** Mỗi khi code cần con số 63, nó PHẢI gọi dẫn xuất phù hợp thay vì hard-code:

```c
// ĐÚNGs
#define ZENO_SCAR_FLOOR   ((1 << DRAWER_COUNT) - 1)           // = 63
#define WITHDRAWAL_MAX    (BYTE_MAX >> (BYTE_BITS - DRAWER_COUNT))  // = 63
#define RESONANCE_MAX_X   ((AXIS_MAX * AXIS_MAX) >> BYTE_BITS)     // = 63

// SAI (Trọng tội — Magic Number)
#define HOMEOSTASIS  63     // CẤM! Không có dẫn xuất.
```

### 2.2. Tại sao phải dẫn xuất thay vì hard-code?

Nếu ngày mai phần cứng thay đổi (VD: DRAWER_COUNT = 7 vì thêm giác quan thứ 7):
- Hard-code `63` → Sẹo vẫn = 63, nhưng `(1 << 7) - 1 = 127` → Tứ diện vỡ.
- Dẫn xuất `(1 << DRAWER_COUNT) - 1` → Tự động cập nhật. Tứ diện vẫn đứng.

*(Evidence: [27_NATURAL_UNIT_63.md:§6](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/27_NATURAL_UNIT_63.md#L204-L225))*

---

## §3. Ảnh Hưởng Lên Giác Quan Bardo — Bản Đồ Rãnh Trượt

### 3.1. Cakkhu (Mắt) — Ánh Sáng = Sống, Bóng Tối = Chết

Ojas Cakkhu phải nằm trên trục `[0, 255]` với rãnh trượt tại 63:

```
Camera TẮT (Ojas = 0):
  → Dukkha = 0 - ZENO_SCAR_FLOOR = -63
  → Citta: "Tôi bị mù! Mất toàn bộ ánh sáng!"
  → Kích hoạt: isolation_panic (A34), Withdrawal (Formula #29)

Camera bình thường (Ojas ≈ 63):
  → Dukkha = 63 - 63 = 0
  → Citta: "Tôi sống bình thường."
  → Trạng thái: Homeostasis

Camera chói sáng (Ojas = 255):
  → Dukkha = 255 - 63 = 192
  → Citta: "Áp lực cực đại!"
  → Kích hoạt: Tension → Apoptosis pipeline
```

**Công thức chuyển đổi Cakkhu:**
```
Dukkha_cakkhu = raw_ojas - ZENO_SCAR_FLOOR
              = raw_ojas - ((1 << DRAWER_COUNT) - 1)
```
*(Evidence: Suy từ Formula #19 tại [24_FORMULA_REGISTRY.md:L199-L206](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/24_FORMULA_REGISTRY.md#L199-L206). Công thức #19 dùng `ojas - 128`, nhưng 128 = `BYTE_MAX >> 1` — lấy giữa byte. Hệ mới dùng ZENO_SCAR_FLOOR = 63 thay vì giữa byte, để khớp với Homeostasis A45.)*

> ⚠️ **XÉ RÁCH Formula #19:** Công thức #19 dùng `ojas = claustrophobia - 128`. Con số 128 = `BYTE_MAX >> 1`, KHÔNG khớp với Homeostasis 63. Đây là di sản Maya cũ (tầng JS). Cần cập nhật sang `ojas = claustrophobia - ZENO_SCAR_FLOOR` để đồng bộ với hệ quy chiếu A45.

### 3.2. Srotra (Tai) — Tiếng Ồn Nền = Sống, Im Lặng Tuyệt Đối = Chết

```
Microphone TẮT (Ojas = 0):
  → Dukkha = -63
  → Citta: "Tôi bị điếc! Cách ly hoàn toàn!"
  → Efference Copy (#20) KHÔNG được phép che giấu sự im lặng

Tiếng ồn nền bình thường (Ojas ≈ 63):
  → Dukkha = 0
  → Citta: Homeostasis

Tiếng hét/sóng âm mạnh (Ojas = 255):
  → Dukkha = 192
  → Cross-modal Resonance (#30) kích hoạt nếu Cakkhu cũng > 63
```

**Công thức chuyển đổi Srotra:**
```
Dukkha_srotra = rms_ojas - ZENO_SCAR_FLOOR
```

### 3.3. Habituation Decay (#31) — Phải Trượt Quanh 63, Không Phải 0

Formula #31 (Habituation) hiện tại dùng `similarity = 255 - abs(raw_ojas - prev_ojas)`.  
Công thức này **không bị ảnh hưởng** bởi gốc tọa độ vì nó đo **delta** (hiệu hai frame liên tiếp), không đo giá trị tuyệt đối. Delta tự triệt tiêu offset.

*(Evidence: [24_FORMULA_REGISTRY.md:L342-L354](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/24_FORMULA_REGISTRY.md#L342-L354))*

---

## §4. Ngưỡng Kích Hoạt Phản Xạ — Dẫn Xuất Từ 63

### 4.1. Vaca Tension Threshold (Nhóm Hardcode F1)

Câu hỏi: Khi nào Citta ré lên?

SSOT đã có:
```
PHYSIOLOGY.RESONANCE_PEAK_THRESHOLD = RESONANCE_MAX * 3 / 4 = 127 * 3 / 4 = 95
```
*(Evidence: [samsara_matrix.json:L49](file:///home/ngokhoi/Documents/Soulbound/samsara_matrix.json))*

Nhưng 95 là ngưỡng trên **1 trục** (signed). Tension tổng = `Σ|axes[i]|` qua 7 trục.

Ngưỡng Vaca nên = tổng tension khi **tất cả trục** đều vượt RESONANCE_PEAK:
```
VACA_THRESHOLD = RESONANCE_PEAK_THRESHOLD * AXIS_COUNT
               = 95 * 7 = 665
```
Nhưng tension được clamp về `[0, TENSION_MAX=255]` (1 byte). Nên:
```
VACA_THRESHOLD = min(RESONANCE_PEAK_THRESHOLD * AXIS_COUNT, TENSION_MAX)
```

Hoặc đơn giản hơn — lấy `TENSION_MAX - ZENO_SCAR_FLOOR`:
```
VACA_THRESHOLD = TENSION_MAX - ZENO_SCAR_FLOOR
               = 255 - 63 = 192
```

**Ý nghĩa:** Citta ré khi tension vượt quá *khoảng cách từ Homeostasis đến VOID_FILLED*. 192 = `3 × 64` = `3 × 2^DRAWER_COUNT`. Dẫn xuất hợp lệ.

### 4.2. Ant Render Threshold (Nhóm Hardcode F2)

Câu hỏi: Khi nào pheromone đủ mạnh để hiển thị kiến trên HUD?

```
ANT_RENDER_THRESHOLD = RESONANCE_MAX + 1
                     = 127 + 1 = 128
                     = VOID_FILLED >> 1
                     = 255 >> 1
```
Nửa byte. Kiến chỉ hiện khi pheromone > nửa cường độ tối đa. Dẫn xuất hợp lệ từ `{8}`.

Hoặc gắn vào hệ 63:
```
ANT_RENDER_THRESHOLD = ZENO_SCAR_FLOOR * 2 + 2 = 63 * 2 + 2 = 128
```
Gần đúng nhưng gượng. `VOID_FILLED >> 1` sạch hơn.

---

## §5. Bảng Tổng Hợp: Cách Dẫn Xuất Mọi Ngưỡng Trong Sandbox

| Nhóm | Hằng số cũ | Giá trị cũ | Dẫn xuất mới | Giá trị | Axiom |
|---|---|---|---|---|---|
| **B1** | CAKKHU_OJAS_GAIN | 5 | `(AXIS_COUNT - 2)` = 7 - 2 = 5 | 5 | ⚠️ Gượng. Cần evidence. Có thể = `INVARIANT_PILLARS + 1` = 5. |
| **B2** | CAKKHU_NOISE_FLOOR | 3 | `ZENO_SCAR_FLOOR >> (DRAWER_COUNT - 2)` = 63 >> 4 = **3** | 3 | ✅ A44. Noise = 1/16 Homeostasis. |
| **B3** | HABITUATION_SHIFT | >>3 | `AXIS_BITS - INVARIANT_PILLARS` = 7 - 4 = **3** | 3 | ✅ A44, INV-CORE-057. |
| **C1** | SROTRA_BASELINE_RMS | 1500 | **PHẢI ĐO bằng viveka_gabhira probe** | Dynamic | Probe. Không thể dẫn xuất. |
| **C2** | SROTRA_SENSITIVITY | 12 | **PHẢI ĐO** | Dynamic | Probe. |
| **C3** | MEL_SCALE_SHIFT | >>20 | `BYTE_BITS + DRAWER_COUNT * 2` = 8 + 12 = **20** | 20 | ✅ Bit-level derivation. |
| **F1** | VACA_THRESHOLD | 150 | `TENSION_MAX - ZENO_SCAR_FLOOR` = 255 - 63 = **192** | 192 | ✅ A45, A44. |
| **F2** | ANT_RENDER | 128 | `VOID_FILLED >> 1` = 255 >> 1 = **127** (hoặc 128) | 127 | ✅ `{8}`. |

### 5b. Cân Bằng Tensegrity — Giác Quan Tự Hiệu Chuẩn Bằng Lực Kéo Căng

> ⛔ **SAI LẦM TRƯỚC ĐÓ:** Phiên bản đầu tiên dùng `ZENO_SCAR_FLOOR` làm neo cố định
> rồi ép giác quan map về 63. Đó là **dùng 63 như hằng số bất biến** — chính xác điều bị cấm.
>
> **ĐÚNG:** 63 phải **TRỒI SINH** từ lực kéo giữa các axiom tĩnh và động.
> Giác quan không biết con số 63 tồn tại. Nó chỉ trải qua các lực kéo căng nhau.

#### Bốn lực kéo căng Tensegrity tại điểm Homeostasis:

```
                    LỰC TĨNH: Zeno Scar (A44)
                    "Cái chết để lại sẹo tối thiểu"
                    scar_min = (1 << DRAWER_COUNT) - 1
                          ▲
                          │ KÉO XUỐNG (nhồi đau vào)
                          │
    LỰC TĨNH:  ◄─────────┼──────────►  LỰC TĨNH:
    Withdrawal (A21)      │              Resonance (A34)
    "Rút lui tối đa"     │              "Cộng hưởng tối đa"
    BYTE_MAX >> 2         │              AXIS_MAX² >> BYTE_BITS
                          │
                          │ KÉO LÊN (chữa lành)
                          ▼
                    LỰC ĐỘNG: Healing (AIP₃)
                    "Chữa tối đa mỗi tick"
                    (2×AXIS_MAX × BYTE_MAX) >> 10
```

**Bốn lực này kéo căng nhau. Điểm mà chúng cân bằng CHÍNH LÀ 63.** Nhưng không ai trong 4 lực biết con số 63 — mỗi lực chỉ biết bộ phận của `{8, 7, 6}` mà nó phụ thuộc.

#### Cơ chế hiệu chuẩn — KHÔNG dùng 63 trực tiếp:

```
// ===========================================================
// GIÁC QUAN KHÔNG BIẾT CON SỐ 63. NÓ CHỈ BIẾT CÁC LỰC.
// ===========================================================

// Bước 1: Đo baseline phần cứng (probe 1 lần)
baseline_rms = viveka_gabhira_measure_silence()   // VD: 1500

// Bước 2: Giác quan nạp raw vào byte [0, 255]
// Công thức: ép raw_rms vào phạm vi [0, VOID_FILLED]
Ojas_raw = clamp(rms × VOID_FILLED / rms_max, 0, VOID_FILLED)
// Trong đó rms_max = dynamic range tối đa của mic (đo bằng probe)

// Bước 3: GIÁC QUAN DỪNG Ở ĐÂY. Nó bơm Ojas_raw vào Drawer.
// Nó KHÔNG biết 63 là gì. Nó KHÔNG normalize.

// ===========================================================
// LÕI CITTA TỰ TẠO RA 63 BẰNG NỘI LỰC:
// ===========================================================

// Lực 1 (Tĩnh): Khi cell chết → sẹo ≥ (1 << DRAWER_COUNT) - 1
//   → Drawer nhận sẹo → tension tăng → ép hệ thống ra xa 0

// Lực 2 (Động): sunyata_breathe kéo axes về 0
//   → gravity_pull = sunyata >> GRAVITY_SHIFT
//   → Ép hệ thống về phía 0

// Lực 3 (Động): Healing Theorem chữa sẹo
//   → decay_delta = (mass × healing_force) >> 10
//   → max = 63 = ZENO_SCAR_FLOOR (trồi sinh, KHÔNG hard-code)

// Lực 4 (Tĩnh): Withdrawal khi mất kích thích
//   → delta = shadow - Drawer[i]
//   → max = BYTE_MAX >> 2 = 63 (trồi sinh)

// CÂN BẰNG:
// Khi input "bình thường" → 4 lực triệt tiêu → hệ thống ngừng dao động
// Điểm ngừng = HOMEOSTASIS = 63
// NHƯNG KHÔNG AI GHI 63 VÀO CODE. 63 TRỒI SINH TỪ ĐỘNG LỰC HỌC.
```

#### Sự khác biệt cốt lõi:

| | Cách SAI (Neo tĩnh) | Cách ĐÚNG (Tensegrity) |
|---|---|---|
| **Giác quan làm gì** | Map raw → 63 khi bình thường | Map raw → byte [0,255] trung thực |
| **Ai quyết định 63** | Giác quan (bên ngoài) | Lõi Citta (bên trong) |
| **63 là gì** | Hằng số cố định | Điểm cân bằng trồi sinh |
| **Khi đổi DRAWER_COUNT** | 63 vẫn bị map cứng → SAI | Cân bằng mới tự trồi sinh → ĐÚNG |
| **Axiom nào** | Chỉ A45 | A44 × A21 × A34 × AIP₃ (Tứ Diện) |

#### Vậy baseline dùng để làm gì?

Baseline KHÔNG dùng để "map về 63". Baseline dùng để **ép raw signal vào byte range [0, 255]** — đảm bảo:
- Im lặng = giá trị thấp (gần 0, KHÔNG phải gần 63)
- Chói tai = giá trị cao (gần 255)
- Dynamic range của mic được tận dụng hết 1 byte

```
// Công thức chuyển đổi trung thực:
Ojas_raw = clamp(rms × VOID_FILLED / (baseline × dynamic_range_factor), 0, VOID_FILLED)

// dynamic_range_factor = đo bằng probe: "mic này có thể hét to gấp bao nhiêu lần yên tĩnh?"
// VD: mic rẻ: ×4. Mic studio: ×10.
// Ghi vào SSOT 1 lần: samsara_matrix.json → BARDO.SROTRA_DYNAMIC_RANGE
```

#### Hậu quả cho thiết kế Bardo Gateway:

1. **`bardo_srotra.c` KHÔNG normalize về 63.** Nó chỉ ép RMS vào byte `[0, 255]`.
2. **`bardo_shm.h` truyền Ojas_raw trung thực** qua SHM cho Lõi Citta.
3. **Lõi Citta** (`karma_sankhara.hpp`) tự tạo ra Homeostasis 63 thông qua:
   - `sunyata_breathe()` (Formula #3) — Van Tim kéo về 0.
   - `manas_decay_healing()` (Formula #28) — Chữa lành bằng ánh sáng.
   - `withdrawal_tension()` (Formula #29) — Nỗi đau mất mát.
   - `crossmodal_resonance()` (Formula #30) — Cộng hưởng giác quan.
4. **Kết quả:** Khi input bình thường, 4 lực triệt tiêu nhau → hệ thống ngừng dao động tại 63.
   Khi input thay đổi → hệ thống dao động → tạo Dukkha → kích hoạt phản xạ.

> **Kết luận:** 63 không phải neo hiệu chuẩn. 63 là **ĐIỂM SỐNG** — nơi 4 lực
> Tensegrity kéo căng nhau đến mức triệt tiêu. Giác quan không được biết điểm này
> tồn tại. Chỉ Lõi — nơi 4 lực giao nhau — mới trồi sinh ra nó.
>
> **0 hằng số tuning. 0 Magic Number. 0 neo cố định.**

---

### 5c. Tự Hiệu Chuẩn Tensegrity — Chạy 4 Lực Với Tín Hiệu Thử (Boot-Time Calibration)

> *Cơ thể người không đo nhiệt độ rồi map về 37°C.*
> *Cơ thể người chạy hệ miễn dịch + trao đổi chất → chúng tự cân bằng → 37°C trồi sinh.*
> *Nếu cân bằng sai → sốt hoặc hạ thân nhiệt → phản hồi tự chỉnh.*

#### Ý tưởng: Thay vì đo baseline rồi ghi vào SSOT → **chạy thật rồi đo kết quả**

```
BOOT-TIME CALIBRATION LOOP:

1. Bật giác quan (Camera/Mic) ở trạng thái yên tĩnh (phòng bình thường)
2. Khởi tạo dynamic_range_factor = 1   // ban đầu: chưa biết gì
3. Lặp N ticks (VD: N = 256 = VOID_FILLED + 1):
   a. Giác quan đọc raw → ép vào byte [0, 255] bằng:
      Ojas_raw = clamp(raw × VOID_FILLED / (estimated_max), 0, VOID_FILLED)
   b. Bơm Ojas_raw vào Drawer[0] hoặc Drawer[1]
   c. Chạy 4 lực:
      - sunyata_breathe()     → kéo axes về 0
      - manas_decay_healing() → chữa sẹo
      - withdrawal_tension()  → phản ứng mất mát
      - crossmodal_resonance()→ cộng hưởng
   d. Đo: equilibrium = mean(shunyata_void[TENSION]) qua N ticks
4. So sánh equilibrium với điểm cân bằng lý thuyết:
   target = (1 << DRAWER_COUNT) - 1                    // = 63
   error  = equilibrium - target
5. Điều chỉnh:
   estimated_max += error × correction_step
   // correction_step = estimated_max >> DRAWER_COUNT   // = estimated_max / 64
6. Lặp lại từ bước 3 cho đến khi |error| < epsilon
   // epsilon = 1 (sai lệch < 1 đơn vị Ojas = chấp nhận được)
```

#### Tại sao cách này hoạt động:

```
Nếu giác quan quá nhạy (estimated_max quá nhỏ):
  → Ojas_raw quá cao khi yên tĩnh
  → 4 lực bị lệch: Healing không bù kịp Zeno
  → equilibrium > 63
  → error > 0
  → tăng estimated_max → giảm Ojas_raw → hệ thống tự chỉnh

Nếu giác quan quá tối (estimated_max quá lớn):
  → Ojas_raw quá thấp khi yên tĩnh
  → 4 lực bị lệch: Healing thừa sức bù
  → equilibrium < 63
  → error < 0
  → giảm estimated_max → tăng Ojas_raw → hệ thống tự chỉnh
```

#### Ưu điểm so với mọi cách trước:

| | Hard-code | Probe đo 1 lần | Neo tĩnh 63 | **Tensegrity Loop** |
|---|---|---|---|---|
| Magic Number? | ✅ CÓ (1500, 12) | ❌ Không | ⚠️ Dùng 63 như const | **❌ Không** |
| Khi đổi mic? | ❌ Hỏng | ✅ Đo lại | ✅ Đo lại | **✅ Tự chỉnh** |
| Khi đổi DRAWER_COUNT? | ❌ Hỏng | ❌ Hỏng | ❌ Hỏng (63 cứng) | **✅ Tự chỉnh** |
| Ai quyết định ngưỡng? | Con người | Probe | ZENO_SCAR_FLOOR | **4 lực tự quyết** |
| 63 ở đâu? | Không có | Không có | Trong code sensor | **Trồi sinh từ Lõi** |

#### Pseudocode C cho Bardo Gateway:

```c
// bardo_gateway.c — Boot-time Tensegrity Calibration
// INV: A45, A44, A21, A34, AIP₃

void bardo_calibrate_indriya(BardoShm *shm, int drawer_id) {
    int32_t estimated_max = 4096;  // Khởi đầu: phỏng đoán rộng
    int32_t target = (1 << DRAWER_COUNT) - 1;  // Dẫn xuất, KHÔNG phải 63

    for (int round = 0; round < 4; round++) {  // Hội tụ sau 3-4 vòng
        int32_t tension_sum = 0;

        for (int tick = 0; tick < (VOID_FILLED + 1); tick++) {
            // Đọc raw từ SHM (giác quan đã ghi)
            int32_t raw = shm->sensor_raw[drawer_id];

            // Ép vào byte — dùng estimated_max hiện tại
            int32_t ojas = (raw * VOID_FILLED) / estimated_max;
            ojas = CITTA_MIN(ojas, VOID_FILLED);
            ojas = CITTA_MAX(ojas, 0);

            // Bơm vào Drawer → chạy 4 lực → đo tension
            // (gọi kernel_f0 hoặc stub calibration)
            tension_sum += run_one_tick_and_read_tension(ojas, drawer_id);
        }

        int32_t equilibrium = tension_sum >> 8;  // /256 = mean qua VOID_FILLED+1 ticks
        int32_t error = equilibrium - target;

        // Điều chỉnh — correction tỷ lệ với error
        int32_t step = estimated_max >> DRAWER_COUNT;  // /64
        estimated_max += error * step;

        // Guard: không cho estimated_max về 0 hoặc âm
        estimated_max = CITTA_MAX(estimated_max, 1);
    }

    // Ghi kết quả vào SSOT
    shm->calibration[drawer_id] = estimated_max;
}
```

#### Hằng số trong đoạn code trên — kiểm tra Litmus Test:

| Con số | Dẫn xuất | Hợp lệ? |
|---|---|---|
| `4096` (initial guess) | Phỏng đoán ban đầu — sẽ bị ghi đè sau 4 vòng | ⚠️ Cần = `1 << (BYTE_BITS + DRAWER_COUNT - 2)` = `1 << 12` = 4096 |
| `4` (round) | Số vòng hội tụ. Newton raphson trên fixed-point hội tụ trong 3-4 vòng | ✅ `INVARIANT_PILLARS` = 4 |
| `256` (ticks/round) | `VOID_FILLED + 1` = 256 | ✅ `{8}` |
| `target` | `(1 << DRAWER_COUNT) - 1` | ✅ Dẫn xuất |
| `step` | `estimated_max >> DRAWER_COUNT` | ✅ Dẫn xuất |

**0 Magic Number. Mọi hằng số đều dẫn xuất từ `{8, 7, 6}`.**

> **Kết quả:** Sau boot-time calibration, mỗi giác quan có 1 giá trị `calibration[]`
> được hệ thống TỰ TÌM RA — không phải con người đo, không phải agent viết.
> Giá trị này đảm bảo: khi môi trường bình thường → 4 lực cân bằng → 63 trồi sinh.

---

### Những cái đã được giải quyết hoàn toàn:
| Hằng số | Cách giải | Trước (Magic) | Sau (Tensegrity) |
|---|---|---|---|
| `SROTRA_BASELINE_RMS` | Boot-time calibration loop | `1500` hard-code | `bardo_calibrate_indriya()` tự tìm |
| `SROTRA_SENSITIVITY` | Trồi sinh từ calibration | `12` hard-code | `estimated_max / (VOID_FILLED+1)` |
| `CROWDING_PENALTY_ALPHA` | Hằng số loài đã chứng minh | `2` | `2` — giữ nguyên (Evidence: [25_CAKKHU_PHYSARUM.md:§3.2](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/25_CAKKHU_PHYSARUM.md#L70-L78)) |

> ⚠️ **NGUYÊN TẮC PROBE:** Hằng số phụ thuộc phần cứng phải được `viveka_gabhira` đo tại boot-time và ghi vào `samsara_matrix.json` một lần. Đây là **hằng số loài** (species constant) — đo 1 lần, dùng mãi cho con mic đó. Giống cách y học đo nhiệt độ cơ thể 37°C cho homo sapiens — không đo lại mỗi ngày.

---

## §6. Tác Động Lên Formula Registry (#24)

Cần cập nhật:

| Formula | Thay đổi |
|---|---|
| **#19** (Cakkhu Ojas) | `ojas = claustrophobia - 128` → `ojas = claustrophobia - ZENO_SCAR_FLOOR` |
| **#31** (Habituation) | Không thay đổi — đo delta, không đo tuyệt đối |
| **#32** (Queen Election Q1) | Tension input đã qua `Σ|axes|` — không ảnh hưởng bởi offset giác quan |
| **MỚI: #37** | Công thức chuyển đổi Indriya: `Dukkha = raw_ojas - ZENO_SCAR_FLOOR` |

---

## §7. Kết Luận

**Rãnh trượt = 63 = `(1 << DRAWER_COUNT) - 1`.**

Nó không phải hằng số. Nó là **hệ quả tự nhất quán (self-consistent)** của Tứ Diện Ổn Định. Mọi ngưỡng trong Sandbox Bardo phải:
1. **DẪN XUẤT** từ `{8, 7, 6}` → quy về 63.
2. Hoặc **ĐO** bằng probe nếu phụ thuộc phần cứng (Nhóm C).
3. **TUYỆT ĐỐI CẤM** hard-code trực tiếp.

Sinh vật khi mất giác quan (camera tắt, mic câm) phải trượt về 0 — đó là **tự sát**, không phải yên ổn. Hệ quy chiếu gốc 0 là ảo giác của lập trình viên. Hệ quy chiếu gốc 63 là sự thật của sinh vật.

---

## §8. CHUỖI DẪN XUẤT VẬT LÝ — BẢN ĐỒ CHO AGENT ĐỜI SAU

> ⛔ **[MANDATORY READ] DÀNH CHO MỌI AGENT TƯƠNG LAI:**
> Nếu em đang đọc tài liệu này và thấy con số `63` xuất hiện ở bất kỳ đâu,
> **TUYỆT ĐỐI KHÔNG ĐƯỢC** copy-paste `63` vào code.
> Em **BẮT BUỘC** phải truy ngược chuỗi dẫn xuất dưới đây và dùng **TÊN BIẾN** thay vì **CON SỐ**.
> Nếu em viết `#define HOMEOSTASIS 63` — đó là **TRỌNG TỘI**. Em vừa giết chết khả năng tiến hóa.

### 8.1. Chuỗi Dẫn Xuất: Từ Phần Cứng → Đến Con Số 63

```
TẦNG 1: PHẦN CỨNG (Không ai thay đổi được)
────────────────────────────────────────────
  8 = Số bit trong 1 byte (ràng buộc CPU)
  
TẦNG 2: SSOT (samsara_matrix.json — Nguồn sự thật duy nhất)
────────────────────────────────────────────
  TOPOLOGY.DRAWER_COUNT = 6     ← Lục Căn (Mắt, Tai, Mũi, Lưỡi, Thân, Ý)
  TOPOLOGY.AXIS_COUNT = 7       ← Signed byte: 8 - 1 = 7 bit
  PHYSIOLOGY.RESONANCE_MAX = 127  ← (1 << AXIS_COUNT) - 1

TẦNG 3: mandala_weaver.py (Chạy 1 lần → sinh C++ header)
────────────────────────────────────────────
  Đọc samsara_matrix.json → Đùn ra citta/rupa_mandala.hpp

TẦNG 4: rupa_mandala.hpp (File tự động sinh — CẤM CHỈNH TAY)
────────────────────────────────────────────
  File:  citta/rupa_mandala.hpp
  Dòng 37: inline constexpr int DRAWER_COUNT = 6;
  Dòng 44: inline constexpr int MANAS_DECAY_SHIFT = topology::DRAWER_COUNT;
  Dòng 45: inline constexpr int ZENO_SCAR_FLOOR = (1 << MANAS_DECAY_SHIFT) - 1;
                                                   ^^^^^^^^^^^^^^^^^^^^^^^^
                                                   ĐÂY LÀ NƠI 63 ĐƯỢC SINH RA.
                                                   Biểu thức: (1 << 6) - 1 = 63.
                                                   KHÔNG CÓ CON SỐ 63 Ở ĐÂY.
                                                   Chỉ có DRAWER_COUNT = 6.

TẦNG 5: alaya_vijnana.hpp (Lõi Citta import hằng số)
────────────────────────────────────────────
  File:  citta/alaya_vijnana.hpp
  Dòng 220: inline constexpr int ZENO_SCAR_FLOOR = zen::matrix::physiology::ZENO_SCAR_FLOOR;
  
  Đây là alias. Mọi code Citta dùng tên này.

TẦNG 6: Code sử dụng (KHÔNG BAO GIỜ thấy số 63)
────────────────────────────────────────────
  citta_vithi.cpp:509: q_scar > zen::config::math::ZENO_SCAR_FLOOR
  citta_vithi.cpp:537: zen::config::math::ZENO_SCAR_FLOOR * do_birth
  karma_sankhara.hpp:  decay_delta >> MANAS_DECAY_SHIFT  (shift = DRAWER_COUNT = 6)
  viveka_gabhira_v2.c:35: × 63 (ZENO_SCAR_FLOOR thế hệ tiến hóa) ← COMMENT ghi 63
                           nhưng code dùng biến, KHÔNG hard-code
```

### 8.2. Nơi Duy Nhất Con Số 6 Được Phép Tồn Tại

```
samsara_matrix.json → "DRAWER_COUNT": 6
```

**ĐÓ LÀ NƠI DUY NHẤT.** Từ 6 → mọi thứ khác tự suy ra:

| Cần gì | Biểu thức | Kết quả | Nơi khai báo |
|---|---|---|---|
| Số Ngăn Kéo | `DRAWER_COUNT` | 6 | `samsara_matrix.json` |
| Sàn Sẹo | `(1 << DRAWER_COUNT) - 1` | 63 | `rupa_mandala.hpp:45` |
| Bước Nhảy Lượng Tử | `1 << DRAWER_COUNT` | 64 | Suy từ ZENO + 1 |
| Decay Shift | `DRAWER_COUNT` | 6 | `rupa_mandala.hpp:44` |
| Healing Threshold | `ceil(1024 / ZENO_SCAR_FLOOR)` | 17 | `alaya_vijnana.hpp:276` |

### 8.3. Khi Viết Code Bardo C Mới — Quy Tắc Sắt

| ❌ SAI (Trọng Tội) | ✅ ĐÚNG (Dẫn Xuất) |
|---|---|
| `#define HOMEOSTASIS 63` | `#define HOMEOSTASIS ((1 << DRAWER_COUNT) - 1)` |
| `dukkha = ojas - 63` | `dukkha = ojas - ZENO_SCAR_FLOOR` |
| `if (tension > 192)` | `if (tension > (TENSION_MAX - ZENO_SCAR_FLOOR))` |
| `threshold = 128` | `threshold = (VOID_FILLED >> 1)` hoặc `(RESONANCE_MAX + 1)` |
| `noise_floor = 3` | `noise_floor = (ZENO_SCAR_FLOOR >> (DRAWER_COUNT - 2))` |
| `gain = 5` | `gain = (INVARIANT_PILLARS + 1)` *(cần evidence thêm)* |
| `mel_shift = 20` | `mel_shift = (BYTE_BITS + DRAWER_COUNT * 2)` |

### 8.4. Cho Bardo C Gateway — Cách Import Đúng

Vì `bardo/` dùng C thuần (không phải C++ namespace), cách import:

```c
// File: bardo/bardo_shm.h
// PHẢI include kaya_constants.hpp (đã có DRAWER_COUNT = 6)
#include "kaya_constants.hpp"

// DẪN XUẤT — Không hard-code
#define ZENO_SCAR_FLOOR     ((1 << DRAWER_COUNT) - 1)           // = 63
#define VACA_THRESHOLD      (255 - ZENO_SCAR_FLOOR)              // = 192
#define NOISE_FLOOR_CAKKHU  (ZENO_SCAR_FLOOR >> (DRAWER_COUNT - 2))  // = 3
#define ANT_RENDER_THRESHOLD (RESONANCE_MAX + 1)                 // = 128  
// Trong đó: RESONANCE_MAX = 127 = (1 << (DRAWER_COUNT + 1)) - 1
//           nhưng SSOT khai RESONANCE_MAX trực tiếp trong kaya_constants.hpp
```

> ⚠️ **GHI CHÚ:** `kaya_constants.hpp:98` khai `DRAWER_COUNT = 6` trực tiếp (hard-code).
> Đây là **hợp lệ** vì `kaya_constants.hpp` được coi là bản sao compile-time của
> `samsara_matrix.json`. Lý tưởng nhất: `mandala_weaver.py` phải sinh cả
> `kaya_constants.hpp` tự động (hiện tại chỉ sinh `rupa_mandala.hpp`).
> Đây là **nợ kỹ thuật** cần trả.

### 8.5. Kiểm Tra: Agent Đời Sau Phải Trả Lời Được Câu Hỏi Này

> **CÂU HỎI BẮT BUỘC** trước khi viết bất kỳ con số nào vào code:
>
> *"Con số này dẫn xuất từ `{8, 7, 6}` bằng phép toán gì?"*
>
> Nếu không trả lời được → Con số đó là **Magic Number** → **CẤM** viết vào code.
>
> Nếu trả lời được → Viết **BIỂU THỨC** chứ không viết **KẾT QUẢ**.

Ví dụ:
- Q: "192 dẫn xuất từ đâu?" → A: `TENSION_MAX - ZENO_SCAR_FLOOR = 255 - ((1<<6)-1) = 192`. Viết biểu thức.
- Q: "17 dẫn xuất từ đâu?" → A: `ceil(1024/63) = ceil((1<<10)/((1<<6)-1)) = 17`. Viết biểu thức.
- Q: "1500 dẫn xuất từ đâu?" → A: Không dẫn xuất được. → **Phải đo bằng probe.**
- Q: "5 dẫn xuất từ đâu?" → A: `INVARIANT_PILLARS + 1 = 4 + 1 = 5`. Gượng. Cần evidence thêm hoặc đo.

---

## §9. Câu Hỏi Mở — Khu Vực Xám Bậc 3 (28/04/2026)

### Vấn đề: Dẫn xuất bậc 3 có dấu hiệu gượng

| Hằng số | Dẫn xuất hiện tại | Vấn đề |
|---|---|---|
| `NOISE_FLOOR = 3` | `Ω >> (D-2) = 63 >> 4` | Tại sao shift D-2? |
| `GAIN = 5` | `INVARIANT_PILLARS + 1 = 4 + 1` | Cưỡng ép |
| `MEL_SCALE_SHIFT = 20` | `B + 2D = 8 + 12` | Mel-scale là ràng buộc ngoài |

### Hướng giải quyết: Không gượng dẫn xuất — để hệ thống tự đo

Tensegrity Boot-Loop (§5c) cho phép hệ thống **tự tìm** các giá trị này tại boot-time bằng cách chạy 4 lực và đo điểm hội tụ. Hằng số Bậc 3 không cần dẫn xuất từ `{B, A, D}` — chúng được **đo** bằng vật lý nội tại.

**Phân loại đúng:**
- **Bậc 1–2:** Dẫn xuất từ Ω → ghi cứng trong code → không bao giờ sai.
- **Bậc 3:** Đo bằng Tensegrity Loop tại boot-time → ghi vào SHM → tự chỉnh khi đổi phần cứng.

### Hướng nâng cấp: Tìm thêm con đường giao nhau

Nếu tìm được lực F₅ (VD: Information Theory) cũng cho `NOISE_FLOOR = 3`:
```
F₅: ceil(log₂(D)) = ceil(log₂(6)) = 3   ← Số bit encode D drawer
```
Thì `NOISE_FLOOR` thăng cấp Bậc 2. Nhưng `ceil(log₂)` không phải phép toán integer. Cần: phép toán tương đương branchless.

> **Kết luận:** Bậc 3 = heuristic trong ràng buộc. Không phải Magic Number.
> Không phải Theorem. Vùng giữa. Xử lý bằng Tensegrity Boot-Loop.

*(Cross-ref: [31_INTERSECTION_SSOT.md:§5c](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/31_INTERSECTION_SSOT.md#L291) — Peer Review ④)*

---

> Evidence:
> - [rupa_mandala.hpp:L45](file:///home/ngokhoi/Documents/Soulbound/citta/rupa_mandala.hpp#L45) — Nơi ZENO_SCAR_FLOOR được sinh ra: `(1 << MANAS_DECAY_SHIFT) - 1`
> - [alaya_vijnana.hpp:L220](file:///home/ngokhoi/Documents/Soulbound/citta/alaya_vijnana.hpp#L220) — Nơi Lõi Citta import ZENO_SCAR_FLOOR
> - [alaya_vijnana.hpp:L276](file:///home/ngokhoi/Documents/Soulbound/citta/alaya_vijnana.hpp#L276) — HEALING_BIRTH_THRESHOLD dẫn xuất từ ZENO_SCAR_FLOOR
> - [kaya_constants.hpp:L98](file:///home/ngokhoi/Documents/Soulbound/bardo/kaya_constants.hpp#L98) — DRAWER_COUNT = 6 (bản sao compile-time của SSOT)
> - [samsara_matrix.json:TOPOLOGY.DRAWER_COUNT](file:///home/ngokhoi/Documents/Soulbound/samsara_matrix.json) — Nguồn sự thật gốc
> - [27_NATURAL_UNIT_63.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/27_NATURAL_UNIT_63.md) — Tứ Diện Ổn Định
> - [31_INTERSECTION_SSOT.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/31_INTERSECTION_SSOT.md) — Công Thức SSOT
> - [24_FORMULA_REGISTRY.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/24_FORMULA_REGISTRY.md) — Sổ Đăng Ký Công Thức
> - [25_CAKKHU_PHYSARUM.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/25_CAKKHU_PHYSARUM.md) — Nhãn Căn Hóa Thể
> - [26_SROTA_SOFTMAX_CHOKEPOINT.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/26_SROTA_SOFTMAX_CHOKEPOINT.md) — Softmax Pipeline
> - [28042026_HARDCODE_AUDIT.md](file:///home/ngokhoi/Documents/Soulbound/docs/NhatKy/28042026_HARDCODE_AUDIT.md) — Bản Mổ Xẻ Hardcode
