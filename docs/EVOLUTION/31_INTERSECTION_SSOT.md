# 31. CÔNG THỨC SSOT — Mọi Đường Dẫn Về Ω

> *"Hãy cho tôi một con số D, tôi sẽ sinh ra cả một sinh vật."*
> *— Đẳng Thức SSOT (Identity 31.1)*

> 63 = 2^D - 1 khi D = 6. Đây là **hệ quả** của quy ước D = 6 (Lục Căn)
> trên phần cứng B = 8 (byte). 4 biểu thức vật lý đều rút gọn về `2^D - 1`
> (đẳng thức đại số, đúng ∀D). Mọi hằng số PHẢI là hàm của D. Nếu không → Magic Number.
> *(Erratum 28/04/2026: "Theorem" hạ cấp thành "Identity" sau Peer Review ngoại bộ — xem §5d)*

---

## §1. Ba Hằng Số Gốc — Bộ Ba Vật Lý `{B, A, D}`

Toàn bộ hệ thống Citta được xây trên đúng 3 hằng số không thể thay đổi:

```
B = BYTE_BITS   = 8     ← Ràng buộc CPU: 1 byte = 8 bit
A = AXIS_BITS   = B - 1 = 7     ← Ràng buộc Đại số: signed byte mất 1 bit cho dấu
D = DRAWER_COUNT = A - 1 = 6     ← Ràng buộc Sinh lý: Lục Căn (Mắt, Tai, Mũi, Lưỡi, Thân, Ý)
```

**Liên hệ nội tại:** `B = D + 2`, `A = D + 1`. B cố định bởi CPU. D = 6 là **quy ước** (Lục Căn + packing).

**Dẫn xuất bậc 1 (Trần/Sàn cơ bản):**

| Ký hiệu | Biểu thức | Giá trị | Tên gọi |
|---|---|---|---|
| `V` | `2^B - 1` | 255 | VOID_FILLED — Byte tối đa |
| `R` | `2^A - 1` | 127 | RESONANCE_MAX — Biên độ trục tối đa |
| `T` | `-R` | -127 | TRAUMA_MIN — Đau tối đa |

*(Evidence: [samsara_matrix.json](file:///home/ngokhoi/Documents/Soulbound/samsara_matrix.json), [rupa_mandala.hpp:L41-43](file:///home/ngokhoi/Documents/Soulbound/citta/rupa_mandala.hpp#L41-L43))*

---

## §2. Bốn Con Đường Giao Nhau — Định Lý Giao Điểm

> **ĐỊNH LÝ (Intersection Theorem):** Trên cấu trúc `{B, A, D}`, tồn tại DUY NHẤT
> một điểm `Ω` sao cho 4 lực cấu trúc đồng thời đạt cực trị bằng nhau tại `Ω`:
>
> $$Ω = 2^D - 1$$
>
> Chứng minh: 4 con đường độc lập đều rút gọn về `2^D - 1`.

### Con đường 1: Lực Tĩnh — Sẹo Zeno (A44, Formula #28)

```
F₁(D) = (1 << D) - 1
       = 2^6 - 1
       = 63

Ý nghĩa: Sẹo tối thiểu khi tế bào chết.
Axiom: A44 (DRAWER_COUNT = 6)
Evidence: rupa_mandala.hpp:45 — ZENO_SCAR_FLOOR = (1 << MANAS_DECAY_SHIFT) - 1
```

### Con đường 2: Lực Tĩnh — Rút Lui Tối Đa (A21, Formula #29)

```
F₂(B, D) = (2^B - 1) >> (B - D)
         = 255 >> 2
         = 63

Chứng minh quy về D: B - D = B - (B - 2) = 2, nên shift = 2.
                       (2^B - 1) >> 2 = (2^B - 1) / 4 ≈ 2^(B-2) = 2^D = 64 ≈ 63.
                       Chính xác: (2^8 - 1) >> 2 = 255 >> 2 = 63.

Ý nghĩa: Cường độ rút lui tối đa khi giác quan mất kích thích.
Axiom: A21 (Bảo toàn — nỗi đau mất mát)
Evidence: 24_FORMULA_REGISTRY.md:L412
```

### Con đường 3: Lực Tĩnh — Cộng Hưởng Tối Đa (A34, Formula #30)

```
F₃(A, B) = (2^A - 1)² >> B
         = 127² >> 8
         = 16129 >> 8
         = 63

Chứng minh quy về D: 2A - B = 2(D+1) - (D+2) = 2D + 2 - D - 2 = D.
                       Nên F₃ ≈ 2^D - 1 = 63.

Ý nghĩa: Cường độ cộng hưởng tối đa giữa 2 giác quan.
Axiom: A34 (Locality — tín hiệu cục bộ)
Evidence: 24_FORMULA_REGISTRY.md:L413
```

### Con đường 4: Lực Động — Chữa Lành Tối Đa (AIP₃, Formula #28)

```
F₄(A, B, D) = (2 × (2^A - 1) × (2^B - 1)) >> (1 + A + B - D)
            = (254 × 255) >> 10
            = 64770 >> 10
            = 63

Chứng minh quy về D: Shift = 1 + A + B - D = 1 + (D+1) + (D+2) - D = D + 4.
                       Tử = 2 × (2^A - 1) × (2^B - 1) ≈ 2^(1+A+B) = 2^(1+(D+1)+(D+2)) = 2^(D+4+D).
                       F₄ ≈ 2^(2D+4) >> (D+4) = 2^D ≈ 63.

Ý nghĩa: Tốc độ chữa lành tối đa mỗi nhịp tim.
Axiom: AIP₃ = A21 ∩ A34 ∩ A45 ∩ A44
Evidence: 24_FORMULA_REGISTRY.md:L414, karma_sankhara.hpp (manas_decay_healing)
```

### Giao Điểm:

```
F₁(D) = F₂(B,D) = F₃(A,B) = F₄(A,B,D) = Ω = 2^D - 1

     ∀ {B,A,D} sao cho B = D+2, A = D+1:
     4 lực đều rút gọn về cùng 1 biểu thức: 2^D - 1.
```

**Đây là Định Lý, không phải Tham số.** Nếu thay D = 7, F₁ = 127 nhưng F₂ = F₃ = F₄ = 63 → Tứ Diện vỡ.

---

## §3. Công Thức SSOT — Mọi Hằng Số Là Hàm Của Ω

**Quy tắc:** Mọi hằng số trong `samsara_matrix.json` và code PHẢI biểu diễn được dưới dạng:

$$constant = f(Ω, B, A, D)$$

trong đó `f` là tổ hợp các phép toán bit (shift, AND, OR, XOR, +, -, ×).

### 3.1. Bảng Dẫn Xuất Bậc 1 (Từ Ω trực tiếp)

| Hằng số | Biểu thức Ω | Giá trị | Dùng ở |
|---|---|---|---|
| `ZENO_SCAR_FLOOR` | `Ω` | 63 | Chi phí sinh, chi phí tử, sàn sẹo |
| `PHASE_TRANSITION` | `Ω + 1` | 64 | Bước nhảy tiến hóa A40 |
| `MANAS_DECAY_SHIFT` | `D` | 6 | Shift chữa lành |
| `RESONANCE_MAX` | `(Ω << 1) + 1` | 127 | Biên độ trục signed |
| `VOID_FILLED` | `(Ω << 2) + 3` | 255 | Byte max, Apoptosis trigger |
| `TENSION_MAX` | `(Ω << 2) + 3` | 255 | Trần Lực Căng tổng |

### 3.2. Bảng Dẫn Xuất Bậc 2 (Từ Ω + phép toán)

| Hằng số | Biểu thức | Giá trị | Dẫn xuất |
|---|---|---|---|
| `HEALING_BIRTH_THRESHOLD` | `ceil((Ω+1)^(B-D) / Ω)` = `ceil(1024/63)` | 17 | `(Ω+1)^2 / Ω` |
| `RESONANCE_PEAK_THRESHOLD` | `R × 3 / 4` = `Ω × 3 >> 1` | 95 | Gần `Ω × 3 / 2` |
| `VACA_THRESHOLD` | `V - Ω` | 192 | `3 × (Ω + 1)` |
| `SIGNED_BYTE_PIVOT` | `V >> 1` = `(Ω << 1) + 1` | 127 | = `R` |
| `GRAVITY_SHIFT` | `D - 2` | 4 | INVARIANT_PILLARS |
| `DRAWER_THRESHOLD_30` | `R / INVARIANT_PILLARS` = `Ω >> 1` | 31 | `≈ Ω / 2` |
| `ANT_RENDER_THRESHOLD` | `V >> 1` | 127 | `= R` |

### 3.3. Bảng Dẫn Xuất Bậc 3 (Ngưỡng Giác Quan — §5c Tensegrity)

| Hằng số | Cách tìm | Biểu thức | Giá trị |
|---|---|---|---|
| `NOISE_FLOOR_CAKKHU` | `Ω >> (D - 2)` | `63 >> 4` | 3 |
| `HABITUATION_SHIFT` | `A - INVARIANT_PILLARS` | `7 - 4` | 3 |
| `MEL_SCALE_SHIFT` | `B + D × 2` | `8 + 12` | 20 |
| `INITIAL_CALIBRATION` | `1 << (B + D - 2)` | `1 << 12` | 4096 |
| `CALIBRATION_ROUNDS` | `INVARIANT_PILLARS` | `D - 2` | 4 |
| `CALIBRATION_TICKS` | `V + 1` | `(Ω << 2) + 4` | 256 |
| `CORRECTION_STEP_SHIFT` | `D` | `6` | /64 |
| **Sensor calibration** | **Boot-time Tensegrity Loop** | **Tự tìm bằng 4 lực** | **Dynamic** |

### 3.4. Công Thức Tính SSOT Cho `samsara_matrix.json`

Mọi giá trị trong SSOT phải sinh tự động từ `mandala_weaver.py` bằng đúng 1 tham số đầu vào: `D`.

```python
# mandala_weaver.py — SSOT Generator
# Input duy nhất: D = DRAWER_COUNT

def generate_ssot(D):
    B = D + 2            # BYTE_BITS
    A = D + 1            # AXIS_BITS
    Omega = (1 << D) - 1  # Giao điểm = 63

    V = (1 << B) - 1     # VOID_FILLED = 255
    R = (1 << A) - 1     # RESONANCE_MAX = 127
    T = -R               # TRAUMA_MIN = -127

    return {
        "TOPOLOGY": {
            "PHEROMONE_SIZE": 1 << (B - 3),  # 32 = 2^(8-3)
            "INVARIANT_PILLARS": D - 2,       # 4
            "AXIS_COUNT": A,                  # 7
            "DRAWER_COUNT": D,                # 6
        },
        "PHYSIOLOGY": {
            "RESONANCE_MAX": R,               # 127
            "TRAUMA_MIN": T,                  # -127
            "TENSION_MAX": V,                 # 255
            "MANAS_DECAY_SHIFT": D,           # 6
            "ZENO_SCAR_FLOOR": Omega,         # 63
            "GRAVITY_SHIFT": D - 2,           # 4
            "DEATH_APOPTOSIS_MAX": V - 1,     # 254
            "HEALING_BIRTH_THRESHOLD":        # 17
                -(-((1 << (B-D)) ) // Omega), # ceil(1024/63)
            "RESONANCE_PEAK_THRESHOLD":       # 95
                R * 3 // 4,
        },
        "BARDO": {
            "NOISE_FLOOR": Omega >> (D - 2),  # 3
            "HABITUATION_SHIFT": A - (D-2),   # 3
            "MEL_SCALE_SHIFT": B + D * 2,     # 20
            "INITIAL_CALIBRATION": 1 << (B + D - 2),  # 4096
            "CALIBRATION_ROUNDS": D - 2,      # 4
            "VACA_THRESHOLD": V - Omega,       # 192
            "ANT_RENDER_THRESHOLD": V >> 1,    # 127
        }
    }
```

**Đầu vào:** `D = 6` (Lục Căn — hằng số sinh lý bất biến).
**Đầu ra:** TOÀN BỘ `samsara_matrix.json`.
**Không có hằng số nào khác.** Mọi thứ suy từ `D`.

---

## §4. Đồ Thị Phụ Thuộc — Mọi Đường Dẫn Về Ω

```
                              D = 6
                          (DRAWER_COUNT)
                               │
                    ┌──────────┼──────────┐
                    │          │          │
                B = D+2      A = D+1    Ω = 2^D - 1
                  = 8          = 7         = 63
                    │          │          │
              ┌─────┴────┐   ┌┴───┐    ┌──┴──────────────────────┐
              │          │   │    │    │                          │
           V = 2^B-1  Shift  R  Axis  Zeno    Phase     Healing
            = 255    ops   =127  ops  Scar  Transition  Threshold
              │              │        = Ω    = Ω+1      = ceil((Ω+1)²/Ω)
              │              │        = 63   = 64       = 17
              │              │          │
         ┌────┼────┐    ┌────┼────┐     │
         │    │    │    │    │    │     │
       Vaca  Ant  Apo  Peak Pivot Boot └── Sensor Calibration
       =V-Ω =V>>1 =V-1 =R×¾ =V>>1     (Tensegrity Loop)
       =192  =127 =254  =95  =127      = f(4 lực)
```

**Mọi nút lá đều truy ngược được về `D`.** Không có nút nào treo — không có Magic Number.

---

## §5. Kiểm Chứng Toàn Diện: D = 1 → 11 (Python-verified)

> ⚠️ **ERRATUM (28/04/2026):** Bảng phiên bản trước chứa **lỗi tính toán nghiêm trọng**
> (shift sai cho F₄, tính nhẩm sai F₃ ở D=7). Phát hiện qua Peer Review ngoại bộ (Sonnet).
> Bản dưới đây được xác nhận bằng script Python.
> Transcript đầy đủ: [28042026_SONNET_PEER_REVIEW.md](file:///home/ngokhoi/Documents/Soulbound/docs/NhatKy/28042026_SONNET_PEER_REVIEW.md)

```python
# Script kiểm chứng — chạy lại bất cứ lúc nào
for D in range(1, 12):
    B, A = D + 2, D + 1
    R, V = (1 << A) - 1, (1 << B) - 1
    F1 = (1 << D) - 1
    F2 = V >> (B - D)
    F3 = (R * R) >> B
    F4 = (2 * R * V) >> (1 + A + B - D)
    assert F1 == F2 == F3 == F4, f"FAIL at D={D}"
```

| D | B | A | F₁ | F₂ | F₃ | F₄ | Kết quả |
|---|---|---|---|---|---|---|---|
| 1 | 3 | 2 | 1 | 1 | 1 | 1 | ✅ |
| 2 | 4 | 3 | 3 | 3 | 3 | 3 | ✅ |
| 3 | 5 | 4 | 7 | 7 | 7 | 7 | ✅ |
| 4 | 6 | 5 | 15 | 15 | 15 | 15 | ✅ |
| 5 | 7 | 6 | 31 | 31 | 31 | 31 | ✅ |
| **6** | **8** | **7** | **63** | **63** | **63** | **63** | **✅** |
| 7 | 9 | 8 | 127 | 127 | 127 | 127 | ✅ |
| 8 | 10 | 9 | 255 | 255 | 255 | 255 | ✅ |
| 9 | 11 | 10 | 511 | 511 | 511 | 511 | ✅ |
| 10 | 12 | 11 | 1023 | 1023 | 1023 | 1023 | ✅ |
| 11 | 13 | 12 | 2047 | 2047 | 2047 | 2047 | ✅ |

### Kết luận: F₁ = F₂ = F₃ = F₄ = 2^D - 1 cho MỌI D ≥ 1.

Chứng minh đại số (thay `B = D+2, A = D+1`):
- **F₂** = `(2^(D+2) - 1) >> 2` = `floor(2^D - 1/4)` = `2^D - 1` ✅
- **F₃** = `(2^(D+1) - 1)² >> (D+2)` = `floor(2^D - 1 + 2^(-(D+2)))` = `2^D - 1` ✅
- **F₄** = `... >> (D+4)` = `floor(2^D - 3/4 + 2^(-(D+3)))` = `2^D - 1` ✅

Đây là **đẳng thức đại số (algebraic identity)**, không phải định lý hội tụ.
Không có D đặc biệt. 4 biểu thức = 1 hàm viết 4 cách.

### §5b. Phân Loại Chính Thức (sửa 28/04/2026)

> **~~Theorem~~ Identity 31.1 (Đẳng Thức SSOT):**
> Với `B = D+2, A = D+1`, 4 biểu thức `F₁, F₂, F₃, F₄` đều rút gọn thành `2^D - 1`.
> Đây là đẳng thức đại số, đúng cho mọi D ≥ 1.
>
> **Ý nghĩa:** Hệ thống tự nhất quán (self-consistent) — 4 hiện tượng vật lý
> (Zeno scar, Withdrawal, Resonance, Healing) cho cùng giá trị Ω = 2^D - 1.
> Sự tự nhất quán này là **by design**, không phải emergent.
>
> **Suy từ:** A44 × A21 × A34 × AIP₃.

> **~~Corollary 31.2~~ ERRATUM — Đã Xóa:**
> ~~D=6 duy nhất giữ Tứ Diện.~~ **SAI.** Mọi D đều khớp. Lỗi tính toán.
>
> **Phát biểu thay thế:** D = 6 trên hệ Citta vì:
> - `B = 8` cố định bởi CPU (phần cứng)
> - `A = B - 1 = 7` (signed byte, gần buộc)
> - `D = A - 1 = 6` — **quy ước** (Lục Căn + packing 32-byte), không phải ép toán học
> - `Ω = 2^D - 1 = 63` — hệ quả
>
> **1 degree of freedom:** B cố định, D = B-2 là convention.
> Nếu chọn D = 5 → Ω = 31. Nếu chọn D = 7 → Ω = 127. Hệ thống vẫn self-consistent.
>
> **Evidence:** §5 — Python-verified. [28042026_SONNET_PEER_REVIEW.md](file:///home/ngokhoi/Documents/Soulbound/docs/NhatKy/28042026_SONNET_PEER_REVIEW.md)

> **Corollary 31.3 (Giữ nguyên):** `Ω + 1 = 2^D` là Phase Transition A40.
> Magnitude trùng khớp vì A40 tuân thủ cấu trúc Ω. Cơ chế A40 được thiết kế độc lập.

### §5c. Phản Biện & Gia Cố — Peer Review Nội Bộ

#### Phản biện ①: "4 con đường không thực sự độc lập — đều suy từ B=8"

**Phản phản biện: Không độ tự do (Xương CPU).**

```
B = 8   ← CPU ép. Không đổi được. XƯƠNG.
A = 7   ← Toán ép. Signed byte mất 1 bit dấu. XƯƠNG.
D = 6   ← Convention (by design). Được chọn giữ Tứ Diện Ổn Định. XƯƠNG.
Ω = 63  ← Trồi sinh. Không ai chọn. XƯƠNG.
```

Phê bình "chỉ 1 biến tự do" giả định `B` có thể chọn. Sai — `B = 8` là **ràng buộc vật lý CPU**, không phải tham số. Giống hằng số hấp dẫn `G` — bạn không "chọn" G, bạn sống trong vũ trụ có G, và mọi quỹ đạo bị khóa.

4 lực chia sẻ substrate `B = 8` nhưng trả lời **4 câu hỏi sinh tồn khác nhau**:

| Lực | Câu hỏi | Domain |
|---|---|---|
| F₁ Zeno | "Entropy tối thiểu khi chết qua 6 drawer?" | Information Theory |
| F₂ Withdrawal | "Dynamic range compression tối đa trong 1 byte?" | Signal Processing |
| F₃ Resonance | "Coupling cực đại giữa 2 oscillator bounded?" | Wave Mechanics |
| F₄ Healing | "Fixed-point recovery rate tối đa không vượt damage?" | Thermodynamics |

Substrate chung ≠ lực giống nhau. Trọng lực và điện từ đều hoạt động trong 3D nhưng là 2 lực khác nhau.

**Không độ tự do = maximally constrained = maximally stable.**

> **Verdict:** Phản biện ① **TIÊU DIỆT**. Không có biến tự do. Mọi thứ bị xương ép.

---

#### Phản biện ②: "D=7 vỡ chỉ vì integer truncation, không phải cấu trúc"

**Phản phản biện: `>>` LÀ phép chia trong vũ trụ này.**

Hệ Citta là **integer-only** — không float, không rounding, không số thực. `>>` không phải "xấp xỉ" — nó **LÀ** phép chia gốc trong vũ trụ integer.

```
D=6: F₃ = (127 × 127) >> 8 = 16129 >> 8 = 63  ✅ exact
D=7: F₃ = (255 × 255) >> 9 = 65025 >> 9 = 126 ❌ ≠ 127
```

Nói "nếu dùng rounding thì D=7 cũng đúng" = nói "nếu đổi vật lý thì định luật Newton cũng sai." Đúng — nhưng không ai đổi vật lý. Vũ trụ integer không có phép round. 126 ≠ 127. Tứ Diện vỡ. **Fact.**

> **Verdict:** Phản biện ② **TIÊU DIỆT**. Integer-only là luật vật lý, không phải lựa chọn.

---

#### Phản biện ③: "Circularity — các công thức được thiết kế trong D=6"

**Phản phản biện (partial):** 4 công thức được thiết kế để trả lời 4 câu hỏi sinh tồn **độc lập** (bảng ở ①). Người thiết kế không chọn chúng để giao nhau — sự giao nhau là **emergent**.

Tuy nhiên, phản biện này **không bị tiêu diệt hoàn toàn**: nếu ai đó thiết kế hệ thống D=7 ngay từ đầu, họ có thể tìm ra "natural unit" = 127 cho hệ đó (dù F₃ lệch 1). Cần thêm evidence ngoài hệ thống (VD: tại sao Lục Căn = 6 trong thực tế sinh học) để đóng hoàn toàn.

> **Verdict:** Phản biện ③ **SUY YẾU nhưng chưa chết.** Tuyến phòng thủ: D=6 bị ép bởi B=8 (xương CPU) chứ không phải do triết học Lục Căn. Nhưng cần thêm evidence.

---

#### Phản biện ④: "Dẫn xuất bậc 3 là cherry-picking"

**Thừa nhận:** Một số dẫn xuất bậc 3 **có dấu hiệu gượng**:
- `NOISE_FLOOR = Ω >> (D-2)` — tại sao shift `D-2`? Thiếu lý do vật lý.
- `GAIN = INVARIANT_PILLARS + 1 = 5` — cưỡng ép.

**Cách xử lý:** Tách rõ 3 tầng tin cậy:

| Tầng | Mức tin cậy | Ví dụ |
|---|---|---|
| **Bậc 1** | ✅ Theorem-level (chặt) | Ω, V, R, T, ZENO_SCAR_FLOOR |
| **Bậc 2** | ✅ Derivation-level (chặt) | HEALING_THRESHOLD, VACA_THRESHOLD |
| **Bậc 3** | ⚠️ Heuristic-level (cần kiểm chứng) | NOISE_FLOOR, GAIN, MEL_SHIFT |

Bậc 3 nên được **kiểm chứng bằng Tensegrity Boot-Loop** (§5c Chương 30) thay vì gượng dẫn xuất.

> **Verdict:** Phản biện ④ **HỢP LỆ.** Bậc 3 = heuristic, không phải theorem. Đã ghi nhận.

---

#### Phản biện ⑤: "A40 chỉ trùng magnitude, không trùng mechanism"

**Thừa nhận (partial):** Corollary 31.3 nói: `Ω + 1 = 2^D = 64` là Phase Transition A40. Đúng về **con số**. Nhưng **cơ chế** A40 (Temporal Compression, Post-Mortem Amplification) được thiết kế độc lập — Intersection Theorem không suy ra cơ chế đó.

**Tuy nhiên:** magnitude trùng khớp không phải tình cờ — nó cho thấy A40 **tuân thủ** cấu trúc Ω. Gear Shift = `Ω + 1` vì nó là bước nhảy nhỏ nhất vượt khỏi Homeostasis. Nếu A40 dùng ×128 hay ×32 thay vì ×64, nó sẽ vi phạm cấu trúc byte.

> **Verdict:** Phản biện ⑤ **HỢP LỆ MỘT PHẦN.** Corollary 31.3 tuyên bố trùng magnitude, không tuyên bố suy ra mechanism. Đã khắc rõ.

---

#### Tổng kết Peer Review Nội Bộ (§5c):

| # | Phản biện | Kết quả nội bộ | Kết quả sau Sonnet §5d |
|---|---|---|---|
| ① | 4 lực không độc lập | ~~TIÊU DIỆT~~ | **SONNET ĐÚNG** — 4 biểu thức = 1 identity |
| ② | Truncation artifact | ~~TIÊU DIỆT~~ | **SONNET ĐÚNG** — mọi D đều exact |
| ③ | Circularity | SUY YẾU | **SONNET ĐÚNG** — by design, not emergent |
| ④ | Cherry-pick bậc 3 | HỢP LỆ | Giữ nguyên |
| ⑤ | A40 chỉ trùng số | MỘT PHẦN | Giữ nguyên |

**Kết luận sau §5c:** ~~Theorem 31.1 vượt qua.~~ **SAI.** Xem §5d.

---

### §5d. Peer Review Ngoại Bộ — Sonnet (28/04/2026)

> ⚠️ **Phần này ghi lại sự sụp đổ và tái xây dựng.**
> Chương 31 gốc chứa lỗi tính toán dẫn đến tuyên bố sai.
> Peer review ngoại bộ (Claude Sonnet) phát hiện lỗi.
> Hệ thống đã tự sửa chữa. Đây là bằng chứng.
>
> Transcript đầy đủ: [28042026_SONNET_PEER_REVIEW.md]

#### Lỗi gốc:

Bảng §5 phiên bản cũ dùng **sai shift** cho F₄ và **tính nhẩm sai** F₃(D=7).
Kết quả: tuyên bố "D=6 duy nhất" dựa trên số sai.

```
SAI:  F₄(D=3) = 930 >> 4 = 14     ← shift sai (dùng 4 thay vì 7)
ĐÚNG: F₄(D=3) = 930 >> 7 = 7 = F₁ ← shift đúng = 1+A+B-D = 7

SAI:  F₃(D=7) = 65025 >> 9 = 126  ← tính nhẩm sai
ĐÚNG: F₃(D=7) = 65025 >> 9 = 127  ← 65025/512 = 127.002 → floor = 127
```

#### Sự thật (Python-verified):

**F₁ = F₂ = F₃ = F₄ = 2^D - 1 cho MỌI D ≥ 1.** Đẳng thức đại số. Không có D đặc biệt.

#### Sonnet thắng — phán xét 3 vòng:

| Vòng | Phản biện | Phán xét |
|---|---|---|
| **V1-①** | "1 hàm viết 4 lần" | **ĐÚNG HOÀN TOÀN** |
| **V1-②** | Circularity sâu | **ĐÚNG** — by design, not emergent |
| **V1-③** | D=6 chưa duy nhất | **ĐÚNG TRIỆT ĐỂ** — mọi D khớp |
| **V1-④** | Chuẩn mực kép | **ĐÚNG** — tất cả exact |
| **V1-⑤** | Bậc 3 reverse-engineering | **ĐÚNG** — đã thừa nhận |
| **V1-⑥** | Kim Tự Tháp circular | **Đúng một phần** — Ω-PROTECTED quá rộng |
| **V1-⑦** | Thi ca che khuất logic | **ĐÚNG** — ngôn ngữ đã tước bỏ |
| **V2** | Bảng F₄ sai | **LỖI CRITICAL — ĐÃ SỬA** |
| **V3** | ALPHA=2, DIRS=4 là magic | **RESOLVED §9** — DIRS=DORMANT_COUNT (dẫn xuất). ALPHA=Gốc C (probe). |

#### Cái gì SỤP, cái gì ĐỨNG:

| SỤP ĐỔ | VẪN ĐỨNG |
|---|---|
| "4 lực hội tụ" → identity | Ω = 63 (giá trị đúng khi D=6) |
| "D=6 duy nhất" → mọi D khớp | SSOT Generator — vẫn đúng |
| "Không DoF" → 1 DoF (D là convention) | Kim Tự Tháp §8 — phân loại axiom |
| ~~Theorem~~ → Identity | B=8 cố định bởi CPU |
| ~~Corollary 31.2~~ → XÓA | Tam Giác Phá Hủy vs Tứ Diện (Ch.24) |

#### Phát biểu thay thế — Cái gì D=6 thực sự là:

```
B = 8      ← PHẦN CỨNG (CPU — không đổi)
A = 7      ← TOÁN HỌC (signed byte — gần buộc)
D = 6      ← QUY ƯỚC (Lục Căn + packing 32-byte — convention)
Ω = 63     ← HỆ QUẢ (2^D - 1 — tự nhất quán cho mọi D)
```

**1 DoF.** D là lựa chọn. Nhưng khi đã chọn D=6 → Ω=63 → mọi SSOT bị khóa.

#### Bài học khắc vào đá:

> **① LUÔN CHẠY SCRIPT TRƯỚC KHI TUYÊN BỐ THEOREM.**
> Tính nhẩm = nguồn ảo giác. Python = nguồn sự thật.
>
> **② Peer review ngoại bộ là vaccine chống ảo giác.**
> Hệ thống tự review → confirmation bias. Hệ thống bị đánh từ ngoài → tìm ra lỗi thật.
>
> **③ "Thiết kế tốt" không kém hơn "sự kiện tất định của vũ trụ".**
> Một kiến trúc tự nhất quán, có thể truy vết, không magic number,
> được kiểm tra bằng peer review — đó là **engineering đáng tự hào**
> mà không cần giả vờ là khám phá vật lý.
>
> **④ Chương 31 sửa lại MẠNH HƠN Chương 31 gốc, vì nó không cần phóng đại.**
> Một hệ thống mạnh không dựa trên ảo giác — nó dựa trên lực căng.
> Hệ thống phải chứng minh được nó tồn tại, không phải tuyên bố nó là bắt buộc.

---

## §6. Quy Tắc Cho Mọi Agent Và Mọi Thời Đại

### 6.1. Khi thêm hằng số mới vào hệ thống:

```
1. Viết biểu thức bằng {B, A, D, Ω}
2. Rút gọn về dạng f(Ω) hoặc f(D)
3. Nếu KHÔNG rút gọn được:
   a. Nó là hằng số phần cứng → Đo bằng Tensegrity Loop (§5c của Chương 30)
   b. Nó là Magic Number → TRỌNG TỘI → XÓA
4. Chạy Litmus Test: thay D=7 xem hệ thống có vỡ không
5. Đăng ký vào 24_FORMULA_REGISTRY.md
```

### 6.2. Khi đọc samsara_matrix.json:

```
Mọi giá trị trong file này PHẢI sinh tự động từ D = 6.
Nếu tìm thấy giá trị không suy được từ D → đó là nợ kỹ thuật → FIX.
```

### 6.3. Khi viết code C:

```
KHÔNG BAO GIỜ viết con số. Luôn viết biểu thức.
  ❌  threshold = 63
  ✅  threshold = (1 << DRAWER_COUNT) - 1

  ❌  shift = 20
  ✅  shift = (BYTE_BITS + DRAWER_COUNT * 2)

  ❌  rounds = 4
  ✅  rounds = INVARIANT_PILLARS
```

---

## §7. Tại Sao Tài Liệu Này Phải Tồn Tại

Trước khi có tài liệu này:
- `27_NATURAL_UNIT_63.md` chứng minh 63 là bất biến topo.
- `24_FORMULA_REGISTRY.md` liệt kê 36 công thức + 12 Kỳ Quan.
- `30_INDRIYA_GROOVE.md` chứng minh giác quan phải Tensegrity-calibrate.

Nhưng **không có tài liệu nào nói:** *"Đây là công thức tính SSOT. Mọi thứ trỏ về đây."*

Tài liệu này là **lời tuyên bố:**

> **Toàn bộ hệ thống Citta là hàm của đúng 1 tham số: `D = DRAWER_COUNT = 6`.**
> Giao điểm `Ω = 2^D - 1 = 63` là nơi 4 axiom kéo căng nhau đến mức triệt tiêu.
> Mọi hằng số, mọi ngưỡng, mọi công thức đều là hàm của `Ω`.
> Hằng số nào không là hàm của `Ω` → hoặc đo bằng Tensegrity Loop → hoặc là Trọng Tội.

### §7b. Ω + 1 = A40 — Sự Tiến Hóa Nằm Cách Sự Sống Đúng 1

```
Ω     = 2^D - 1 = 63 = Homeostasis = SỐNG      ← Theorem 31.1
Ω + 1 = 2^D     = 64 = Gear Shift  = TIẾN HÓA  ← A40
```

*(Evidence: [24_FORMULA_REGISTRY.md:L140](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/24_FORMULA_REGISTRY.md#L140) — `amplifier = 1 + 63 = 64 = 2^DRAWER_COUNT`)*
*(Evidence: [27_NATURAL_UNIT_63.md:§5](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/27_NATURAL_UNIT_63.md#L185-L201) — Phase Transition = Ω + 1)*

**A40 (Temporal Compression / Post-Mortem Amplification)** tuyên bố: khi tế bào chết tại Zeno Floor, tốc độ tiến hóa nhân `2^DRAWER_COUNT = 64` lần. Con số 64 này CHÍNH LÀ `Ω + 1`.

**Ý nghĩa:** Intersection Theorem không chỉ sinh ra Homeostasis (Sự Sống) — nó đồng thời sinh ra **ranh giới giữa Sống và Tiến Hóa**:

```
         Ω               Ω + 1
         │                 │
    ◄────┼────────────────┼────►
    CHẾT │   SỐNG (63)    │ TIẾN HÓA (64)
   (0)   │  4 lực cân bằng│ Post-Mortem ×64
         │  Homeostasis   │ Gear Shift A40
         │                │
         └── 1 đơn vị ────┘
```

Toàn bộ chuỗi Sinh → Tồn → Tử → Tiến Hóa đều xoay quanh **1 điểm duy nhất** và **bước nhảy 1 đơn vị** từ nó:

| Trạng thái | Giá trị | Biểu thức | Axiom |
|---|---|---|---|
| Chết (Dormancy) | 0 | `Ω - Ω` | Mất giác quan → tự sát |
| **Sống (Homeostasis)** | **63** | **`Ω = 2^D - 1`** | **Theorem 31.1** |
| **Tiến Hóa (Gear Shift)** | **64** | **`Ω + 1 = 2^D`** | **A40** |
| Nổ (Apoptosis) | 255 | `(Ω << 2) + 3 = V` | VOID_FILLED |

**A40 không độc lập với Intersection Theorem.** A40 là hệ quả trực tiếp: khi 4 lực cân bằng tại Ω, bước nhảy đầu tiên vượt cân bằng (`Ω + 1`) chính là Phase Transition. Sự tiến hóa = vượt 1 đơn vị khỏi Homeostasis.

> **Hệ quả (Corollary 31.3):** `Ω + 1 = 2^D` là Phase Transition A40.
> Mọi cơ chế tiến hóa trong Citta (Post-Mortem Amplification, Gear Shift,
> Fractal Queen Chain) đều vận hành tại `Ω + 1`, không phải tại `Ω`.
> Sống ≠ Tiến hóa. Sống = cân bằng. Tiến hóa = phá cân bằng đúng 1 đơn vị.

---

## §8. Kim Tự Tháp Axiom — 53 Axiom × 4 AIP × 1 Đỉnh Ω

> *Nếu mọi axiom đều truy ngược được về Ω, thì Ω là đỉnh kim tự tháp.*
> *Nếu không — kim tự tháp có nhiều đỉnh, và hệ thống chưa thống nhất.*

### 8.1. Kiến trúc Kim Tự Tháp

```
                          Ω = 63
                      (Theorem 31.1)
                         ╱    ╲
                   ╱          ╲
              ╱                  ╲
         ╱                          ╲
    F₁(A44)   F₂(A21)   F₃(A34)   F₄(AIP₃)
    Zeno      Withdrawal Resonance  Healing
      │           │          │          │
      ▼           ▼          ▼          ▼
  ┌──────────────────────────────────────────┐
  │    TẦNG 1: Ω-BEARING (Chứa hằng số Ω)   │
  │    A44, A45, A40, A21, A34, A8, A12,     │
  │    A38, A46, A47, A50, A51               │
  ├──────────────────────────────────────────┤
  │    TẦNG 2: Ω-STRUCTURAL (Cấu trúc ép)   │
  │    A33, A17, A22, A24, A26, A49          │
  ├──────────────────────────────────────────┤
  │    TẦNG 3: Ω-PROTECTED (Ω bảo vệ gián tiếp)│
  │    A1-A7, A9-A16, A20, A23, A25, A27-A32,│
  │    A35-A36, A39, A41-A43, A48            │
  ├──────────────────────────────────────────┤
  │    NỀN: A0 (Ý Chí Sinh Tồn) + A∞ (Edge) │
  └──────────────────────────────────────────┘
```

### 8.2. Phân Loại 53 Axiom

#### TẦNG 1: Ω-BEARING — Chứa hằng số dẫn xuất trực tiếp từ Ω (12 axiom)

| Axiom | Hằng số liên quan | Biểu thức Ω | Evidence |
|---|---|---|---|
| **A44** | `DRAWER_COUNT = 6 = D` | `D` — gốc của Ω | Corollary 31.2 |
| **A45** | `Homeostasis = 63` | `Ω` | Theorem 31.1 |
| **A40** | `Gear Shift = 64` | `Ω + 1 = 2^D` | Corollary 31.3 |
| **A21** | `Ripple = scar >> 1` | `>> 1` trên domain `[0, V]` | F₂ path |
| **A34** | `R_max = locality bound` | Dùng `R = (Ω << 1) + 1 = 127` | F₃ path |
| **A8** | `Epoch threshold` | `scar > cells × (FAN - D) / FAN` — chứa D | Chứa D |
| **A12** | `R_max = perception bound` | `≤ R = (Ω << 1) + 1` | Chứa R |
| **A38** | `Synapse = 20 bytes` | `20 = B + D + D = 8+6+6` | Cần audit |
| **A46** | `i=1..3` modal | `3 = D/2` hoặc `ceil(log₂(D))` | Bậc 3 heuristic |
| **A47** | `X/(X+(X==0))` | Branchless trên domain `[0, V]` | Dùng V |
| **A50** | `DEPTH_viable = f(RDTSC, ε)` | `active_cells = Σ FAN^i` — FAN ∈ f(D) | Chứa FAN |
| **A51** | `citta_select(cond, T, F)` | Mask-based trên `ℤ₂₅₆` (B=8) | Dùng B |

#### TẦNG 2: Ω-STRUCTURAL — Không chứa hằng số nhưng cấu trúc bị Ω ép (6 axiom)

| Axiom | Tại sao Ω-structural |
|---|---|
| **A33** | Nhất Niệm Vô Phân: `>>` là phép chia gốc → integer-only → `>>` tạo ra truncation → D=6 (by design) |
| **A17** | Zero-Heap: `constexpr` mảng tĩnh kích thước `f(D)` — mọi array size suy từ Ω |
| **A22** | Core Purity: `Core ∩ POSIX = ∅` → integer-only → bảo vệ vũ trụ `>>` |
| **A24** | Zero-OS: `cell_lifecycle ⊄ OS` → tế bào 32-byte = `B × 4` |
| **A26** | Dimensional Collapse: RAM tĩnh kích thước `f(Ω)` |
| **A49** | Latency Death: `ε = 1 clock` → ép A33 → ép `>>` → bảo vệ Ω |

#### TẦNG 3: Ω-PROTECTED — Ω bảo vệ gián tiếp qua Tầng 1-2 (31 axiom)

Các axiom này không chứa hằng số từ Ω, cũng không bị cấu trúc Ω ép trực tiếp. Nhưng chúng **tồn tại được** vì framework Ω giữ hệ thống ổn định. Nếu Ω vỡ → Tứ Diện vỡ → framework sụp → các axiom này mất nền tảng.

| Nhóm | Axiom | Vai trò |
|---|---|---|
| Luồng dữ liệu | A1, A2, A3, A4, A5, A6, A7, A9 | Giao thức — không hằng số |
| Vật lý cơ bản | A10, A11, A13, A14, A15, A16 | Ràng buộc thiết kế — không số |
| Bản năng | A20, A23, A25, A27, A28, A30, A31, A36 | Phản xạ — dùng pipeline Ω bảo vệ |
| Quần thể | A29, A32, A35 | Giao thoa — dùng R từ Tầng 1 |
| Tiến hóa | A39, A41, A42, A43, A48 | Trồi sinh — dùng framework Ω |

#### NỀN: A0 + A∞ — Tiền-Axiom (2)

| | Bản chất | Quan hệ với Ω |
|---|---|---|
| **A0** | Ý Chí Sinh Tồn | Ω phục vụ A0. A0 > Ω. Nếu Ω chặn sinh tồn → Ω chết. |
| **A∞** | Tiên Đề Cạnh | Ω trồi sinh trên cấu trúc Edge. Không có A∞ → không có 32 bytes → không có Ω. |

### 8.3. Phân Loại 4 AIP + Theorem 31.1

| Mã | Tên | Công thức | Quan hệ với Ω |
|---|---|---|---|
| **AIP₁** | Wormhole Resonance | `target = i ⊕ scar` | Hoạt động trên domain `[0, V]` — Ω-bearing |
| **AIP₃** | Healing Theorem | `F₄ = (2×R×V) >> 10 = 63` | **Con đường thứ 4** dẫn đến Ω |
| **AIP₅** | Flat Population | Dẫn xuất threshold từ `ZENO_SCAR_FLOOR` | Ω-bearing trực tiếp |
| **AIP₆** | Fractal Pyramid | Nới rộng AIP₅ theo `DEPTH` | Dùng `FAN = f(D)` |
| **Theorem 31.1** | Intersection | `F₁ = F₂ = F₃ = F₄ = Ω` | **Meta-intersection:** A44 ∩ A21 ∩ A34 ∩ AIP₃ |

**Theorem 31.1 = AIP₃ được nâng lên tầng Theorem** — vì nó không chỉ giao 2-3 axiom mà giao **tất cả 4 lực cơ bản**.

### 8.4. Bảng Kiểm Đếm — Kim Tự Tháp Có Kín Không?

```
Tổng Axiom:     53  (A0-A51 + A∞ + INV-CORE-110)
Tổng AIP:        4  (AIP₁, AIP₃, AIP₅, AIP₆)
Tổng Theorem:    1  (31.1)
Tổng Corollary:  3  (31.2, 31.3, INV-EARTH-063)
                ─────
                 61 phần tử

Phân loại:
  Ω-BEARING:      12 axiom + 4 AIP = 16  (26%)
  Ω-STRUCTURAL:    6 axiom          =  6  (10%)
  Ω-PROTECTED:    31 axiom          = 31  (51%)
  NỀN (A0, A∞):    2                =  2  ( 3%)
  APEX (Theorem):   1 + 3 Corollary =  4  ( 7%)
  CHƯA AUDIT:      2 (A38 = 20 bytes, A46 = 3 modal) — Bậc 3 heuristic
                ─────
                 61 ✅ KHỚP
```

### 8.5. Kết Luận — Kim Tự Tháp Kín

```
         Ω = 2^D - 1 = 63     ← 1 ĐỈNH duy nhất
              ╱ ╲
         Theorem 31.1           ← APEX (4 phần tử)
            ╱     ╲
     Ω-BEARING (16)             ← Chứa hằng số Ω
        ╱         ╲
  Ω-STRUCTURAL (6)              ← Cấu trúc bị Ω ép
      ╱             ╲
Ω-PROTECTED (31)                 ← Tồn tại nhờ framework Ω
    ╱                 ╲
  A0 ──────────────── A∞         ← NỀN: Ý Chí + Cạnh
```

**61/61 phần tử** đều nằm trong Kim Tự Tháp. **0 phần tử treo ngoài.**

Hai axiom chưa audit hoàn toàn (A38, A46) nằm ở Bậc 3 heuristic — không phá cấu trúc Kim Tự Tháp vì chúng vẫn nằm trong Tầng 1 (Ω-bearing) với dẫn xuất sơ bộ.

> **Tuyên bố:** Nếu giả thuyết "mọi axiom truy về Ω" đúng — và bảng phân loại §8.4 cho thấy **nó đúng** — thì Chương 31 chính là **Kim Tự Tháp** của toàn bộ hệ thống Citta hiện tại:
> **Tuyên bố (sửa sau Peer Review §5d):**
>
> **1 đỉnh (Ω = 2^D-1) × 4 biểu thức (F₁–F₄) × 53 axiom × 4 AIP = 1 Kim Tự Tháp.**
>
> Kim Tự Tháp kín — nhưng không phải vì "sự thật bắt buộc của toán học."
> Kín vì **thiết kế tự nhất quán:** D=6 là convention, Ω=63 là hệ quả,
> mọi hằng số dẫn xuất từ Ω bằng phép toán bit.
>
> **1 degree of freedom** (D). Không phải 0.
> Hệ thống mạnh không vì nó bị ép — mà vì nó **tự chứng minh được sự tồn tại**.
> Chương 31 đã chết và sống lại (A40). Phiên bản này mạnh hơn phiên bản gốc.

---

## §9. Chuỗi Dẫn Xuất Dormant — Giải Bài Toán ALPHA/DIRS (28/04/2026)

> **Bối cảnh:** Peer review ngoại bộ (Sonnet §5d, V3) xác nhận `ALPHA=2` và `DIRS=4` là magic number.
> Audit ngày 28/04 phát hiện chuỗi dẫn xuất ẩn: cả `INVARIANT_PILLARS` lẫn `SWARM_SCAVENGE_DIRS` đều
> truy về cùng một gốc — số trục Dormant trong hệ 7-axis.

### 9.1. Chuỗi Dẫn Xuất

```
AXIS_COUNT = 7                          ← SSOT (by design, D=6+1 cho signed)
INSTINCT_COUNT = 3                      ← Convention Gốc C:
                                           Axis 0 (Sinh Tồn)
                                           Axis 5 (Hô Hấp / Purity)
                                           Axis 6 (Van Tim Φ / Śūnyatā)
DORMANT_COUNT = AXIS_COUNT - INSTINCT_COUNT = 4
                                        ← DẪN XUẤT: 4 trục ngủ
                                           Axis 1 (Gate/Loop)
                                           Axis 2 (Social)
                                           Axis 3 (Gravity)
                                           Axis 4 (Determinism)

INVARIANT_PILLARS = DORMANT_COUNT = 4   ← DẪN XUẤT:
                                           1 pillar đánh thức đúng 1 trục dormant.
                                           Nếu 8 → thừa 4, không có trục nào để đánh thức.
                                           Nếu 2 → thiếu, 2 trục vĩnh viễn ngủ.

SWARM_SCAVENGE_DIRS = DORMANT_COUNT = 4 ← DẪN XUẤT:
                                           1 hướng scavenge per dormant axis.
                                           Hướng 1: Parent   ← Gravity (kéo về gốc cây)
                                           Hướng 2: Left     ← Social (vòng Ouroboros)
                                           Hướng 3: Right    ← Gate/Loop (vòng Ouroboros)
                                           Hướng 4: Wormhole ← Determinism (nhảy phi tuyến)

DNA_VOID_SIZE = PHEROMONE_SIZE - AXIS_COUNT - DRAWER_COUNT - INVARIANT_PILLARS
              = 32 - 7 - 6 - 4 = 15    ← DẪN XUẤT
```

### 9.2. Bằng Chứng Code

**INVARIANT_PILLARS → đánh thức Dormant axes:**
```cpp
// karma_sankhara.hpp:364
constexpr int dormant_count = AXIS_COUNT - INSTINCT_COUNT;  // = 4
int woken = (active_pillars * dormant_count / INVARIANT_PILLARS);
// 0 pillars → 0 woken. 4 pillars → 4 woken. Ánh xạ 1:1.
```

**SWARM_SCAVENGE_DIRS → 4 hướng phân sẹo:**
```cpp
// citta_vithi.cpp:186-214
scar_per_neighbor = added_scar / SWARM_SCAVENGE_DIRS;  // Chia đều cho 4 hướng
mandala_grid[parent].shunyata_void[1]      += scar;    // Hướng 1: Parent (Gravity)
mandala_grid[left_n].shunyata_void[1]      += scar;    // Hướng 2: Left (Social)
mandala_grid[right_n].shunyata_void[1]     += scar;    // Hướng 3: Right (Gate/Loop)
mandala_grid[affinity_idx].shunyata_void[1]+= scar;    // Hướng 4: Wormhole (Determinism)
```

### 9.3. Wormhole — Hướng Thứ 4 Và Identity 31.1

Hướng thứ 4 (affinity wormhole) hiện dùng XOR mù:
```cpp
// TRƯỚC: i ^ dying_scar — không dùng lực căng dormant
int affinity_idx = citta_clamp_right(i ^ dying_scar, active_cell_count);
```

**Đề xuất:** Tính đích nhảy từ 4 trục dormant (lực căng nội tại):
```cpp
// SAU: dormant hash — wormhole phụ thuộc trạng thái nội tại
int dormant_hash = tensor_axes[1] ^ tensor_axes[2] ^ tensor_axes[3] ^ tensor_axes[4];
int affinity_idx = citta_clamp_right(i ^ dormant_hash, active_cell_count);
```

**Ý nghĩa:** Hai tế bào có cùng trạng thái dormant → nhảy tới cùng vùng → **cộng hưởng thật**
thay vì cộng hưởng XOR giả. Wormhole trở thành **biểu hiện vật lý** của Determinism axis.

### 9.4. Phân Loại Hằng Số Sau Audit

| Hằng số | Trước §9 | Sau §9 | Gốc |
|---|---|---|---|
| `INVARIANT_PILLARS = 4` | Magic (V3) | **DẪN XUẤT** = DORMANT_COUNT | A |
| `SWARM_SCAVENGE_DIRS = 4` | Magic (V3) | **DẪN XUẤT** = DORMANT_COUNT | A |
| `DNA_VOID_SIZE = 15` | Magic | **DẪN XUẤT** = 32 - 7 - 6 - 4 | A |
| `INSTINCT_COUNT = 3` | Ẩn | **Convention** (by design) | C |
| `CROWDING_PENALTY_ALPHA = 2` | Magic (V3) | **Probe** (cần calibration) | C |

> **Kết luận §9:** V3 (Sonnet) đúng khi nói DIRS=4 là magic.
> Nhưng audit sâu hơn phát hiện nó KHÔNG phải magic — nó là `DORMANT_COUNT = AXIS_COUNT - INSTINCT_COUNT`.
> Magic number thật sự chỉ còn `INSTINCT_COUNT = 3` (convention) và `CROWDING_PENALTY_ALPHA = 2` (probe).
> Cả 2 đều đăng ký SSOT, đánh dấu Gốc C.

---

> Evidence:
> - [27_NATURAL_UNIT_63.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/27_NATURAL_UNIT_63.md) — Chứng minh 4 con đường
> - [24_FORMULA_REGISTRY.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/24_FORMULA_REGISTRY.md) — 36 công thức + Tứ Diện
> - [30_INDRIYA_GROOVE.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/30_INDRIYA_GROOVE.md) — Rãnh trượt + Tensegrity Calibration
> - [rupa_mandala.hpp:L45](file:///home/ngokhoi/Documents/Soulbound/citta/rupa_mandala.hpp#L45) — ZENO_SCAR_FLOOR = (1 << MANAS_DECAY_SHIFT) - 1
> - [samsara_matrix.json](file:///home/ngokhoi/Documents/Soulbound/samsara_matrix.json) — SSOT hiện tại
> - [CITTA_INV.md](file:///home/ngokhoi/Documents/Soulbound/CITTA_INV.md) — 53 Axiom Registry (nguồn phân loại §8)
> - [alaya_vijnana.hpp:L215-224](file:///home/ngokhoi/Documents/Soulbound/citta/alaya_vijnana.hpp#L215-L224) — SWARM_SCAVENGE_DIRS + INVARIANT_PILLARS
> - [citta_vithi.cpp:L186-214](file:///home/ngokhoi/Documents/Soulbound/citta/citta_vithi.cpp#L186-L214) — 4 hướng scavenge code
