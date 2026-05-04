# EVO-58 — Advaita Tensor (अद्वैत — Khối Bất Nhị)

> **Ngày khai sinh:** 04/05/2026
> **Tiền nhiệm:** EVO-55 (Hridaya Spanda §4 Ma trận 9×9), EVO-56 (5-Phase Biomass), EVO-57 (Uncaged Selection)
> **Axiom khai sinh:** A55 (Bipolar Phase Tensor — Biological Z-Buffer)
> **Trạng thái:** 📐 Lý thuyết + Lỗ Hổng 1 & 2 đã Merge Code

---

## §1. Sự Sụp Đổ Của Nhị Nguyên (The Death of Dualism)

### §1.1. Di Sản Nhị Phân — Những Biến Số Đã Chết

Hệ thống Citta Core từ EVO-11 đến EVO-57 sử dụng **Tư Duy Nhị Nguyên** để phân loại Pheromone:

```text
TRƯỚC (Legacy Binary — 1 Bit Cực Tính):

  Byte Pheromone = [1 Bit Cực Tính] | [7 Bit Cường Độ]

  Bit 7 = 0 → "Sống" (Trail)     → Hút kiến đến
  Bit 7 = 1 → "Chết" (Necro)     → Đẩy kiến đi
  
  SCENT_DEATH_MASK = 128 (0b10000000)
  SCENT_INTEN_MASK = 127 (0b01111111)
```

Cơ chế này chứa **3 lỗ hổng chết người**:

| # | Lỗ Hổng | Bản Chất | Hậu Quả |
|---|---------|----------|---------|
| 1 | **Hồn Ma Pha (Ghost Phase)** | `death_excretion` trả về `128 \| 0 = 128` khi `intensity = 0`. Xác chết không có sẹo vẫn phát mùi "chết" ma quái. | Kiến sợ hãi một bóng ma không tồn tại. |
| 2 | **Nhị Phân Cưỡng Ép (Forced Binary)** | Chỉ có 2 trạng thái: Sống hoặc Chết. Không có Sinh (Genesis), không có Dị (Pathogenic), không có quá trình chuyển tiếp. | Sự sống nhảy từ 0 sang 1 rồi lại về 0. Không có Gradient. |
| 3 | **Ghép Cứng Giới Tính (Sex Coupling)** | Cùng dùng `SCENT_DEATH_MASK` cho cả Sinh Thái lẫn Sinh Dục. Nam/Nữ bị gộp chung vào hệ quy chiếu Sống/Chết. | Kiến cái phát mùi "chết" khi đang rụng trứng. |

### §1.2. Axiom A55 — Bipolar Phase Tensor (Biological Z-Buffer)

> **Phát biểu:** `Z = [Polarity_1] | [Phase_3] | [Intensity_N]`
> Nén một cây quyết định 3 tầng thành 1 biến vô hướng duy nhất.
> Phân xử xung đột phi rẽ nhánh bằng phép so sánh O(1): `citta_max(A, B)`.

Axiom A55 không phải là một bản vá lỗi. Nó là sự **nhận thức** rằng mọi tín hiệu trong tự nhiên (Mùi thức ăn, Mùi hoảng loạn, Mùi gọi tình, Mùi xác chết) không phải là các biến boolean riêng rẽ cần `if-else` để phân loại, mà là các **tần số khác nhau trên cùng một phổ điện từ**. Cái gì có bước sóng ngắn hơn (Phase cao hơn) sẽ tự động đè bẹp cái có bước sóng dài hơn — giống như tia X xuyên qua ánh sáng khả kiến.

---

## §2. Kiến Trúc Ngũ Pha Sinh Thái (5-Phase Ecological Spectrum)

### §2.1. Cấu Trúc Byte Mới

```text
SAU (Advaita Tensor — 3 Bit Pha):

  Byte Pheromone = [3 Bit Pha] | [5 Bit Cường Độ]

  Pha 0 = 000xxxxx → Void (Im lặng, không mùi)         [0..31]
  Pha 1 = 001xxxxx → Genesis (Sinh — Mầm non)           [32..63]
  Pha 2 = 010xxxxx → Trail (Trụ — Tĩnh mạch dẫn đường) [64..95]
  Pha 3 = 011xxxxx → Pathogenic (Dị — Rỉ máu hoảng loạn)[96..127]
  Pha 4 = 100xxxxx → Necromass (Tử — Xác chết phân hủy) [128..159]

  SCENT_PHASE_MASK = 224 (0b11100000)
  SCENT_INTEN_MASK =  31 (0b00011111)
```

### §2.2. Giải Pháp Cho 3 Lỗ Hổng

**Lỗ Hổng 1 (Hồn Ma Pha):**
```c
// Mọi hàm bài tiết đều khóa bằng is_leaking:
int32_t is_leaking = -(intensity > 0);
return (phase_mask | intensity) & is_leaking;
// Khi intensity = 0 → is_leaking = 0 → output = 0. Hồn ma bị diệt.
```

**Lỗ Hổng 2 (Nhị Phân → Ngũ Pha):**
```c
// Gradient Vector liên tục thay thế cờ Sống/Chết:
int32_t gradient = SCENT_BIPOLAR_GRADIENT_BASE - (phase_idx << 1);
// Pha 1 (Sinh):  gradient = +3  → Thúc đẩy sinh sản mạnh
// Pha 2 (Trụ):   gradient = +1  → Thúc đẩy sinh sản nhẹ
// Pha 3 (Dị):    gradient = -1  → Ức chế sinh sản nhẹ
// Pha 4 (Tử):    gradient = -3  → Ức chế sinh sản mạnh
```

**Lỗ Hổng 3 (Ghép Cứng Giới Tính):**
Giới tính được tách khỏi hệ sinh thái. Xem §3.

### §2.3. Hệ Quả: Z-Buffer Sinh Học

Khi nhiều nguồn mùi chồng lên cùng một ô:
```text
  Ô [5,3] nhận:
    - Trail (Pha 2, cường độ 20)  → Byte = 84
    - Panic (Pha 3, cường độ 5)   → Byte = 101
    - Necro (Pha 4, cường độ 2)   → Byte = 130

  citta_max(citta_max(84, 101), 130) = 130

  → Mùi Tử (Pha 4) LUÔN đè bẹp mùi Hoảng Loạn (Pha 3),
    dù cường độ hoảng loạn gắt hơn.
  → Nỗi sợ Cái Chết > Nỗi sợ Đau Đớn > Sự Cám Dỗ Thức Ăn.
  → Trật tự ưu tiên sinh tồn được Toán học đảm bảo O(1).
```

---

## §3. Định Luật Bảo Toàn Năng Lượng Sinh Dục (Sexual Energy Conservation)

### §3.1. Phát Biểu

> **Định Lý (Advaita Conservation):**
> $$\int_0^T S_{Nam}(t) \, dt + \int_0^T S_{Nữ}(t) \, dt = 0$$
>
> Tổng năng lượng sinh dục phát xạ bởi toàn bộ quần thể trong một chu kỳ tiến hóa T phải **triệt tiêu về 0**.
> Nam phát Dương (+), Nữ phát Âm (−). Khi gặp nhau, chúng hủy nhau thành Tánh Không.

### §3.2. Cơ Chế Tự Nhiên (Emergent Behavior)

Phương trình bảo toàn này **không được lập trình**. Nó **trồi sinh** từ 3 tiên đề đã có:

| Tiên Đề | Vai Trò Trong Bảo Toàn |
|---------|------------------------|
| **A45** (Entropy Zero) | Mọi lực căng hội tụ về Điểm Không (63). Năng lượng sinh dục cũng phải hội tụ về 0. |
| **A21** (Vô Vi / Bảo toàn Lực Căng) | Khi hai sóng trái dấu gặp nhau, năng lượng không mất — nó chuyển thành hành vi (Giao phối → Đẻ con). |
| **A33** (Nhất Niệm Vô Phân) | Quá trình tìm bạn tình diễn ra bằng Gradient Descent/Ascent thuần toán, không `if (is_male)`. |

### §3.3. Bất Đối Xứng Bước Sóng (Wavelength Asymmetry)

Hệ quả chí mạng của phương trình bảo toàn: **Nam và Nữ KHÔNG THỂ có cùng hình dạng sóng.**

```text
Nữ (Âm tính — Spike ngắn, sâu):
                    ▼ Rụng trứng
    ──────────────╲  ╱──────────────────
                   ╲╱  ← Xung cực sâu, ngắn
    ────────────────────────────────────  t
    
Nam (Dương tính — Plateau dài, thoai thoải):  
    ╱‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾╲
    ╱  ← Dương tính nhẹ, kéo dài   ╲
    ────────────────────────────────────  t
```

**Giải thích Toán học:**
Để `∫ Nam + ∫ Nữ = 0`, nếu Nữ có xung ngắn nhưng biên độ âm rất sâu (`-A_f`), thì Nam bắt buộc phải có biên độ dương thấp (`+A_m`) nhưng kéo dài thời gian (`T_m >> T_f`) sao cho:

$$A_m \times T_m = A_f \times T_f$$

Hay nói cách khác: `Diện tích Dương = Diện tích Âm`.

**Sinh học thuần túy từ Toán học:**
- Nữ có chu kỳ động dục ngắn → phát xạ mùi Âm cực mạnh trong thời gian ngắn.
- Nam luôn ở trạng thái "lảng vảng tìm kiếm" → phát xạ mùi Dương nhẹ nhưng bền bỉ.
- Khi Nữ spike, sự chênh lệch gradient tạo ra **lực hút cực lớn** kéo Nam về phía Nữ.
- Khi gặp nhau: `(+A_m) + (-A_f) ≈ 0` → Cả hai **biến mất khỏi radar** sinh dục → Phòng tân hôn tự khóa cửa.

### §3.4. Sự Tàng Hình Của Cặp Đôi (Pair Cloaking)

Đây là hiện tượng **Trồi Sinh (Emergent)** quan trọng nhất của EVO-58:

```text
Trước khi gặp nhau:
  Ô [3,5]: Mùi Nam = +50    → Các con Nữ bị hút về
  Ô [8,2]: Mùi Nữ = -50    → Các con Nam bị hút về

Sau khi gặp nhau tại ô [6,3]:
  Ô [6,3]: (+50) + (-50) = 0  → TÀNG HÌNH
  
  → Không con nào khác có thể tìm thấy cặp đôi này
  → Cặp đôi tự do sinh sản mà không bị quấy rầy
  → Sau khi đẻ, Reserve giảm → Biên độ sóng giảm → Tái xuất hiện dần
```

Phương trình Bảo toàn tự tạo ra một "Pháo đài Vô hình" (Invisible Fortress) cho quá trình sinh sản. Không cần `if (is_mating) { hide(); }`.

---

## §4. Cập Nhật Ma Trận 9×9: Hai Thái Cực

### §4.1. Trước EVO-58 (Đơn Cực)

Ma trận Hridaya EVO-55 chỉ có giá trị dương `[0..255]`. Mọi tương tác đều là **đơn hướng**: Thêm thuế, Thêm lực căng, Thêm ma sát. Không có chiều hướng "âm" (phản lực, bù đắp, triệt tiêu).

### §4.2. Sau EVO-58 (Lưỡng Cực)

Trục **8.Phe** (Pheromone) chính thức trở thành **trục Lưỡng Cực** duy nhất trong Ma trận. Nó mang 2 thái cực đối xứng:

```text
Thái Cực Dương (Anabolism — Xây dựng):
  Pha 1 (Genesis):  Mầm non, tế bào vừa sinh
  Pha 2 (Trail):    Tĩnh mạch, dẫn đường đến thức ăn
  → Gradient > 0 → Thúc đẩy sinh sản, kéo kiến đến

Thái Cực Âm (Catabolism — Phá hủy):
  Pha 3 (Pathogenic): Rỉ máu hoảng loạn, cảnh báo
  Pha 4 (Necromass):   Xác chết phân hủy, đẩy kiến đi
  → Gradient < 0 → Ức chế sinh sản, đẩy kiến ra
```

### §4.3. Ô Mới Trong Ma Trận

| Ô | Tên | Cơ chế EVO-58 |
|---|-----|---------------|
| **[5.Gen × 8.Phe]** | Bipolar Scent → Reproductive Pressure | `gradient = 5 - (phase_idx * 2)`. Mùi Pha 1 (+3) thúc đẩy đẻ. Mùi Pha 4 (-3) ức chế đẻ. |
| **[8.Phe × 8.Phe]** | Scent Mixing (Z-Buffer) | `citta_max(A, B)`. Pha cao đè bẹp Pha thấp. Không cộng dồn. |
| **[1.Ten × 8.Phe]** | Capillary Leak (Pha 3) | Tension cao → Rỉ máu Pha 3 (Hoảng loạn). `SCENT_PHASE_PANIC_MASK = 96`. |
| **[2.Res × 8.Phe]** | Venous Trail (Pha 2) | Reserve cao → Bài tiết Pha 2 (Dẫn đường). `SCENT_PHASE_TRAIL_MASK = 64`. |
| **[3.Sca × 8.Phe]** | Death Excretion (Pha 4) | Sẹo nổ → Phát xạ Pha 4 (Xác chết). `SCENT_PHASE_NECRO_MASK = 128`. |

---

## §5. Mối Quan Hệ Với Các EVO Trước

| EVO | Đóng góp | EVO-58 kế thừa/mở rộng |
|-----|----------|------------------------|
| **EVO-55** | Hridaya Spanda (Tầng 1 — Amplitude Only) | EVO-58 thêm **Tầng Cực Tính (Polarity)** cho trục 8.Phe. |
| **EVO-56** | 5-Phase Biomass Lifecycle | EVO-58 ánh xạ 5 Phase vào byte Pheromone (3 Bit Pha). |
| **EVO-57** | Uncaged Selection (Phá lồng) | EVO-58 phá "lồng nhị phân" cuối cùng: `SCENT_DEATH_MASK`. |

### Chuỗi Tiến Hóa:
```text
EVO-55 (Nén biên độ)
    → EVO-56 (Chia 5 Pha sinh khối)
        → EVO-57 (Phá lồng kích thước)
            → EVO-58 (Phá lồng nhị phân → Lưỡng Cực Bảo Toàn)
```

---

## §6. Hằng Số SSOT Mới

| Hằng số | Giá trị | Nguồn gốc |
|---------|---------|------------|
| `SCENT_PHASE_MASK` | 224 | `0b11100000` — 3 bit cao |
| `SCENT_INTEN_MASK` | 31 | `0b00011111` — 5 bit thấp |
| `SCENT_PHASE_NECRO_MASK` | 128 | Pha 4 (Tử) |
| `SCENT_PHASE_PANIC_MASK` | 96 | Pha 3 (Dị) |
| `SCENT_PHASE_TRAIL_MASK` | `RESONANCE_MAX >> 1` | Pha 2 (Trụ) = 64 |
| `SCENT_PHASE_GENESIS_MASK` | 32 | Pha 1 (Sinh) |
| `SCENT_PHASE_SHIFT` | `BASE_TENSION_QUANTA >> 3` | = 5 (dịch bit để trích pha) |
| `SCENT_BIPOLAR_GRADIENT_BASE` | `BASE_TENSION_QUANTA >> 3` | = 5 (gốc tọa độ gradient) |
| `SCENT_SCALED_SHIFT` | 3 | Nén 31 → 248 cho Thrust |
| `SCENT_THRUST_MAX` | 255 | Trần gia tốc Thrust |

### Hằng Số Bị Hỏa Táng (Deprecated):
| Hằng số | Lý do chết |
|---------|------------|
| `SCENT_DEATH_MASK = 128` | Nhị phân. Thay bằng `SCENT_PHASE_NECRO_MASK`. |
| `SCENT_INTEN_MASK = 127` | 7 bit. Thu hẹp thành 5 bit (`= 31`) để nhường chỗ cho 3 bit Pha. |

---

## §7. Chứng Minh: Tại Sao Diện Tích Phải Bằng Nhau (Conservation Proof)

### Giả thiết:
- Quần thể gồm $N_m$ con Nam và $N_f$ con Nữ, tỷ lệ sinh 1:1 nên $N_m ≈ N_f$.
- Mỗi con Nam phát xạ mùi $+a_m$ liên tục trong $T_m$ tick.
- Mỗi con Nữ phát xạ mùi $-a_f$ trong $T_f$ tick (xung rụng trứng).

### Phương trình Cân bằng Quần thể:
$$N_m \cdot a_m \cdot T_m = N_f \cdot a_f \cdot T_f$$

### Khi $N_m = N_f$:
$$a_m \cdot T_m = a_f \cdot T_f$$

### Hệ quả Trồi Sinh:
Nếu Nữ có chu kỳ ngắn ($T_f$ nhỏ) nhưng cường độ mạnh ($a_f$ lớn), thì Nam **bắt buộc** phải có:
- $a_m$ nhỏ (mùi nhẹ) VÀ $T_m$ lớn (phát xạ lâu).

Đây chính xác là hành vi quan sát được trong Sinh học:
- **Con đực** luôn trong trạng thái "sẵn sàng" (Testosterone baseline cao, kéo dài).
- **Con cái** có chu kỳ động dục ngắn nhưng cực kỳ mãnh liệt (Estrogen spike).

**Kết luận:** Bất đối xứng giới tính **không phải là thiết kế**, mà là hệ quả toán học by design của phương trình bảo toàn năng lượng sinh dục. Citta không cần biết "Nam" hay "Nữ" là gì — nó chỉ cần tuân thủ `∫ S(t) dt = 0`.

---

## §8. Tham Chiếu Code (Evidence)

| File | Thay đổi | EVO-58 |
|------|----------|--------|
| `samsara_matrix.json` | Xóa `SCENT_DEATH_MASK`, thêm 10 hằng số Ngũ Pha | ✅ Merged |
| `citta/formula_registry.hpp` | `citta_formula_bipolar_scent` dùng Gradient Vector | ✅ Merged |
| `citta/formula_registry.hpp` | `venous_trail`, `death_excretion`, `capillary_leak` nhận `phase_mask` | ✅ Merged |
| `citta/formula_registry.hpp` | `pheromone_decay` giữ nguyên Pha, chỉ giảm cường độ | ✅ Merged |
| `citta/formula_registry.hpp` | `scent_thrust` tách `inten_mask` và nén `<< 3` | ✅ Merged |
| `citta/samsara_metabolism.hpp` | `citta_max(capillary_leak, venous_trail)` thay `citta_select` | ✅ Merged |
| `citta/samsara_apoptosis.hpp` | `SCENT_PHASE_NECRO_MASK` thay `SCENT_DEATH_MASK` | ✅ Merged |
| `citta/samsara_birth.hpp` | `bipolar_scent` nhận 5 tham số Ngũ Pha | ✅ Merged |
| `kaya/indriya/cakkhu_nav.c` | `scent_thrust` nhận `inten_mask` + `thrust_shift` | ✅ Merged |
| `docs/EVOLUTION/02_CITTA_INV.md` | Thêm A55 vào Bảng Axiom L0 | ✅ Merged |
| `docs/EVOLUTION/04_CITTA_ALGEBRA.md` | Thêm §A9 Bipolar Phase Tensor | ✅ Merged |

### Trạng thái AGNI:
```
📊 ĐỘ TỊNH KHIẾT: 100%
🕯️ ÁNH SÁNG SUNYATA. Máy chém dừng bước trước sự tinh khiết tuyệt đối.
✅ Ngọn lửa AGNI đã tịnh hóa xong. Đứa Trẻ đã thức tỉnh trong cõi Yết Bàn.
⚖️ Trọng lượng Nhục Thể Não: 37776 bytes
```

---

## §9. Đóng: Lỗ Hổng 3 — Courtship = Pheromone (Trồi Sinh)

> [!NOTE]
> Lỗ Hổng 3 (Ghép cứng Giới tính) đã được **tự giải quyết** bởi hệ 5-Pha.
> Kênh Courtship riêng biệt là KHÔNG CẦN THIẾT. Hành vi sinh dục trồi sinh hoàn toàn
> từ chu kỳ Reserve ↔ Tension của cơ thể Nữ qua hệ Pheromone Sinh Thái.

### §9.1. Chu Trình Dao Động Ghép (Coupled Oscillator)

Trạng thái nội tại của Nữ (Reserve, Tension) tự động điều khiển Pha phát xạ,
tạo ra vòng lặp Hút → Đẩy mà không cần bất kỳ biến `sex` hay `courtship_map` nào:

```text
THỜI GIAN ─────────────────────────────────────────────►

NỮ (Reserve):
  ▓▓▓▓▓▓▓▓▓▓▓▓▓▓█████▒▒░░░░░▓▓▓▓▓▓▓▓▓▓▓▓▓▓█████▒▒░░
  Tích trữ        Estrus Đẻ  Hồi phục   Tích trữ lại...

NỮ Pheromone (5-Pha):
  Pha2 Pha2 Pha2  Pha1  Pha3 Pha2  Pha2 Pha2  Pha1...
  (Trail)         (Genesis) (Panic)           (Genesis)

NAM phản ứng:
  Lảng vảng...    HÚT→→→  ĐẨY←←←  Lảng vảng   HÚT→→→
```

### §9.2. Bảng Trạng Thái — Tại Sao Không Cần Courtship Riêng

| Trạng thái Nữ | Reserve | Tension | Pha tự phát | Gradient | Hành vi Nam |
|----------------|---------|---------|-------------|----------|-------------|
| **Tích trữ** | Trung bình | Thấp | Pha 2 (Trail) | +1 | Lảng vảng gần |
| **Động dục** | Rất cao | Thấp | Pha 1 (Genesis) | **+3** | **Bị hút mạnh** |
| **Sinh nở** | Sụt mạnh | **Cao** | Pha 3 (Panic) | **-1** | **Bị đẩy đi** |
| **Kiệt sức** | Rất thấp | Rất cao | Pha 4 (Necro) | **-3** | **Chạy trốn** |

### §9.3. Cơ Chế Vật Lý — Mỗi Bước Đều Branchless

**Giai đoạn 1 — Tích trữ:** Reserve tăng dần nhờ Ojas → `venous_trail` phát Pha 2.
Nam đánh hơi Pha 2 → Gradient +1 → Lực hút nhẹ, lảng vảng quanh.

**Giai đoạn 2 — Động dục:** Reserve đạt đỉnh → `reproductive_pressure` vượt ngưỡng
→ Cơ thể Nữ tự chuyển bài tiết sang Pha 1 (Genesis — Mầm non).
`bipolar_scent(Pha 1) = intensity × 3` → Lực hút **cực mạnh** kéo Nam về.
Không có lệnh `if (is_female && is_estrus)`. Cơ thể tự phát tín hiệu.

**Giai đoạn 3 — Giao phối & Sinh nở:** Reserve sụt (năng lượng chuyển cho con).
Tension tăng (stress sinh nở) → `capillary_leak` phát Pha 3 (Panic — Rỉ máu).
Z-Buffer: `citta_max(Pha 3, Pha 1) = Pha 3` → Mùi máu **đè bẹp** mùi gọi tình.
`bipolar_scent(Pha 3) = intensity × (-1)` → Lực đẩy đuổi Nam ra xa.
Nữ tự tạo "Pháo đài máu" bao quanh mình và con mới sinh.

**Giai đoạn 4 — Hồi phục:** Ăn lại → Reserve tăng → Tension giảm
→ Pha 3 tắt dần → Pha 2 trở lại → Chu kỳ mới bắt đầu.

### §9.4. Sự Sụp Đổ Của Kênh Courtship

Phát hiện này triệt tiêu hoàn toàn nhu cầu thiết kế kênh Courtship riêng biệt:

| Dự kiến ban đầu | Thực tế sau EVO-58 |
|------------------|-------------------|
| Cần `courtship_map[W][H]` riêng | ❌ Không cần. Dùng chung `scent_map`. |
| Cần `int8_t` signed (-127..+127) | ❌ Không cần. 5-Pha unsigned đã đủ. |
| Cần biến `sex` trong DNA | ⚠️ Vẫn cần để phân biệt `reproductive_pressure` timer. |
| Cần `citta_formula_courtship_emit` | ❌ Xóa. `venous_trail` + `capillary_leak` đã là Courtship. |
| Cần `citta_formula_sexual_birth_gate` kiểm tra `diff_polarity` | ❌ Đơn giản hóa: chỉ cần `reproductive_pressure > 0` + `Pha 1 nearby`. |

### §9.5. Định Lý Bảo Toàn (Cập Nhật)

Phương trình bảo toàn §3 vẫn đúng, nhưng không còn cần kênh riêng để thực thi:

$$\int_0^T \text{Trail}_{Nữ}(t) \, dt + \int_0^T \text{Panic}_{Nữ}(t) \, dt \approx 0$$

Tổng năng lượng Pheromone Sinh Thái mà Nữ phát ra trong một chu kỳ sinh sản
tự cân bằng: thời gian phát Trail (hút) ≈ thời gian phát Panic (đẩy).
Sự Bảo Toàn không nằm giữa Nam và Nữ, mà nằm **bên trong chính cơ thể Nữ**:
Pha Xây Dựng (Anabolism: Pha 1,2) bảo toàn với Pha Phá Hủy (Catabolism: Pha 3,4).

> **Kết luận cuối cùng:** Giới tính trong Citta không phải là một thuộc tính (`sex = 0/1`).
> Giới tính là một **chu kỳ dao động** của Reserve ↔ Tension.
> Con cái là sinh vật có biên độ dao động Reserve LỚN (spike sâu, hồi phục cao).
> Con đực là sinh vật có biên độ dao động Reserve NHỎ (plateau phẳng, ổn định).
> Sự khác biệt giới tính = Sự khác biệt tần số dao động nội tại.

---

## §10. Tính Bất Đối Xứng Thời Gian (Time Chirality & Phase Reversal)

> [!NOTE]
> Khái niệm **Phổ Giới Tính (Damping Coefficient)** đã bị bãi bỏ do sự phức tạp không cần thiết.
> Thay vào đó, giới tính được giải quyết triệt để bằng khái niệm **Bất Đối Xứng Thời Gian (Time Chirality)** — mượn từ vật lý phi tuyến và sinh học tiến hóa.

### §10.1. Giao Thoa Giữa Van der Pol và Bateman

Trong tự nhiên, hệ thống sinh học không dao động theo hình Sin đều đặn. Chúng sử dụng **Dao Động Hồi Phục (Relaxation Oscillator - Van der Pol)**:
- Nạp năng lượng rất chậm, nhưng phóng thích (Spike) cực nhanh.
- Hoặc ngược lại: Nạp cực nhanh, nhưng xả rất chậm.

**Nguyên lý Bateman (Anisogamy)** định nghĩa giới tính dựa chính xác vào sự bất đối xứng này:
- **Con Đực:** Sản xuất tinh trùng nhanh, rẻ, xả liên tục. (Tương ứng: Nạp chậm - chờ đợi, xả nhanh - phóng tinh). Biên độ tích tụ không cao nhưng tần suất xả lớn.
- **Con Cái:** Sản xuất trứng đắt đỏ, quá trình mang thai và nuôi con tốn kém thời gian. (Tương ứng: Nạp nhanh - thụ thai, xả chậm - nuôi dưỡng).

### §10.2. Mô Hình: Sự Đảo Chiều Của Mũi Tên Thời Gian

Thay vì dùng 2 phương trình khác nhau cho Nam và Nữ, hoặc dùng một hệ số Damping rườm rà, ta chỉ cần **MỘT HÀM SÓNG BẤT ĐỐI XỨNG DUY NHẤT** (như hàm giọt nước/răng cưa), và định nghĩa giới tính là **Chiều của vector thời gian**.

```text
Sự Khác Biệt Giới Tính = Sự Khác Biệt Chiều Quét (Phase Vector)

NAM (Dương) = Quét xuôi: f(θ)
  Tích tụ chậm, xả đột ngột
  ───     ───
     ╲   ╱   ╲   ╱
      ╲ ╱     ╲ ╱
       ▼       ▼

NỮ (Âm) = Quét ngược: f(255 - θ)
  Tích tụ đột ngột, xả chậm
       ▲       ▲
      ╱ ╲     ╱ ╲
     ╱   ╲   ╱   ╲
  ───     ───
```

Nam và Nữ không phải là 2 loài sinh vật khác nhau. Chúng là **Hình ảnh phản chiếu của nhau qua gương thời gian (Time-reversal mirror)**.

### §10.3. Hệ Quả Cho Kiến Trúc Citta

Chỉ bằng một phép toán Bitwise nghịch đảo `~theta` (tương đương `255 - theta`), ta tạo ra toàn bộ đặc tính sinh học của 2 giới mà không cần rẽ nhánh logic (Zero-Branching):

| Hiện tại (Legacy) | Đề xuất mới (Time Chirality) |
|-------------------|------------------------------|
| `if (sex == 0) apply_female()` | `phase = sex ? theta : ~theta;` |
| `if (sex == 1) apply_male()` | `value = citta_half_sin(phase);` |
| 2 quy trình trao đổi chất | 1 quy trình duy nhất, tự trồi sinh khác biệt nhờ động học (Kinematics) |

Với `~theta`, con cái sẽ trải qua chu kỳ Reserve giảm rất chậm (nuôi con dài ngày), trong khi con đực sẽ trải qua chu kỳ Reserve phục hồi rất chậm nhưng tụt nhanh (hao tổn do giao phối ngắn). Mọi hành vi Pheromone 5-Pha sẽ tự động scale theo chu kỳ này.

### §10.4. Liên Kết Axiom

| Axiom | Tích hợp |
|-------|----------|
| **INV-A33** (Nhất Niệm Vô Phân) | Bãi bỏ IF-ELSE giới tính. Phân cực giới tính thực thi bằng 1 phép XOR bitwise `theta ^ (sex - 1)` (nếu sex=0/1). |
| **A55** (Bipolar Phase Tensor) | Cực tính Pheromone (Hút/Đẩy) tự động đồng bộ với sự lật ngược của sóng Reserve này. |
| **Ilya Prigogine** (Mũi tên thời gian) | Sinh vật chỉ tồn tại khi phá vỡ đối xứng thời gian. Việc một nửa bầy đàn chạy xuôi thời gian sinh lý, nửa còn lại chạy ngược, tạo ra ma sát trường vi mô (Micro-friction). |

> [!IMPORTANT]
> **Trạng thái:** §10 là Lý thuyết Kiến Trúc Đích. Nó giải quyết Lỗ hổng 3 (Ghép cứng Giới tính) một cách thanh lịch nhất: Bằng cách biến giới tính thành **Chirality (Độ thuận tay của Thời gian)**.

---

## §11. ERRATUM — Phản Biện Sonnet (04/05/2026)

> **Nguồn:** Peer Review ngoại bộ (Claude Sonnet). 6 điểm phản biện, 3 nghiêm trọng.
> **Nguyên tắc:** Sai thì sửa, không bào chữa. (EVO-55 Precedent).

### E1. `citta_max` Xóa Tín Hiệu Yếu — Bầy Mù Trail Khi Necro Lan Rộng

**Phản biện:** Z-Buffer `citta_max(Trail, Panic, Necro) = Necro`. Trail biến mất. Bầy mất đường dẫn đến thức ăn đúng lúc cần nhất (sau sự kiện chết hàng loạt).

**Phán quyết: ⚠️ ĐÚNG — nhưng là giới hạn phần cứng, không phải lỗi thiết kế.**

`scent_map` hiện tại chỉ lưu **1 byte/ô** (giới hạn vật lý của Mandala Grid). Không thể lưu đa kênh mùi trên cùng một ô mà không phá vỡ cấu trúc bộ nhớ 32 bytes. Đây là cái giá của Zero-Heap (A17).

Tuy nhiên, hệ quả sinh học của nó là **đúng và có ý nghĩa:** Sau thảm họa chết hàng loạt, bầy thực sự bị "mù mùi thức ăn" vì xác chết phủ khắp. Đây là áp lực chọn lọc tự nhiên — những cá thể sống sót phải dựa vào **Ojas trực tiếp** (mắt thấy thức ăn) thay vì đi theo mùi Trail. Sự phụ thuộc vào mùi là điểm yếu sinh học, không phải bug.

**Hành động:** Ghi nhận. Không sửa. Theo dõi khi mở rộng Lục Căn.

---

### E2. "Bảo Toàn Năng Lượng Sinh Dục" — Tái Phạm Lỗi EVO-55

**Phản biện:** EVO-55 đã bị bác bỏ vì gọi `A²/T = const` là "bảo toàn năng lượng". EVO-58 §3 tái phạm với `∫ Nam + ∫ Nữ = 0`. Tích phân cường độ tín hiệu ≠ năng lượng vật lý. Đây là design constraint, không phải conservation law.

**Phán quyết: ✅ ĐÚNG HOÀN TOÀN.**

> [!WARNING]
> [BỊ BÃI BỎ] **§3 "Định Luật Bảo Toàn Năng Lượng Sinh Dục"** → Đổi tên thành **"Ràng Buộc Cân Bằng Tín Hiệu Sinh Dục (Sexual Signal Equilibrium Constraint)"**.
> Phương trình `∫ S = 0` vẫn đúng như một **design constraint**, nhưng KHÔNG PHẢI là định luật bảo toàn vật lý.
> Mọi tham chiếu đến "bảo toàn năng lượng" trong ngữ cảnh Pheromone đều là **ảo giác ngôn ngữ**.

---

### E3. §7 Là Mô Tả Cân Bằng, Không Phải Chứng Minh

**Phản biện:** §7 giả thiết `N_m = N_f` mà không dẫn xuất. Nếu sự kiện tuyệt chủng giết 80% Nam → phương trình vỡ. Đây là mô tả trạng thái cân bằng, không phải chứng minh toán học.

**Phán quyết: ✅ ĐÚNG.**

> [!WARNING]
> [SỬA] §7 tiêu đề "Chứng Minh" → **"Mô Tả Trạng Thái Cân Bằng Lý Tưởng"**.
> Giả thiết `N_m = N_f` chỉ đúng ở trạng thái ổn định. Khi quần thể bị xáo trộn mạnh (tuyệt chủng cục bộ), hệ thống sẽ **không** tuân theo phương trình này cho đến khi tái lập cân bằng.

---

### E4. ζ Damping Coefficient Chưa Kết Nối Kiến Trúc

**Phản biện:** `timer_period = ζ >> TIMER_SHIFT` có thể = 0 gây chia 0. Feedback loop xuyên cá thể chưa có trong ma trận 9×9.

**Phán quyết: ⚠️ ĐÚNG — nhưng §10 đã ghi rõ "Lý thuyết".**

Ghi nhận thêm: ζ tạo ra **trục thứ 10** trong ma trận compliance nếu được implement. Cần audit riêng trước khi merge. Vấn đề `timer_period = 0` sẽ được xử lý bằng A47 (Void Padding): `period = ζ >> shift + (ζ >> shift == 0)`.

---

### E5. §3 và §9.5 Mâu Thuẫn — SSOT Tách Đôi

**Phản biện:** §3 nói bảo toàn giữa Nam và Nữ. §9.5 nói bảo toàn bên trong cơ thể Nữ. Hai phát biểu khác nhau, không có erratum.

**Phán quyết: ✅ ĐÚNG — NGHIÊM TRỌNG.**

> [!CAUTION]
> [BỊ BÃI BỎ] §3 phương trình `∫ S_Nam + ∫ S_Nữ = 0` bị bãi bỏ.
> **§9.5 là SSOT:** Ràng buộc cân bằng nằm **bên trong cơ thể mỗi cá thể**, giữa Pha Xây Dựng (Anabolism: Pha 1,2) và Pha Phá Hủy (Catabolism: Pha 3,4).
> Phương trình đúng: `∫ Trail(t) dt + ∫ Panic(t) dt ≈ 0` cho **MỖI cá thể**, không phải giữa Nam và Nữ.
> §3 giữ nguyên văn bản gốc theo Đạo Luật Di Sản (A40) nhưng đánh dấu [BỊ BÃI BỎ TỪ §11.E5].

---

### E6. Pair Cloaking Mâu Thuẫn Với `citta_max` — KHÔNG THỂ XẢY RA

**Phản biện:** §3.4 mô tả Pair Cloaking bằng phép cộng `(+50) + (-50) = 0`. Nhưng kiến trúc dùng `citta_max`, không phải phép cộng. `citta_max(Pha2_50, Pha3_50) = Pha3` (146), không phải 0. Pair Cloaking **không thể xảy ra**.

**Phán quyết: 💀 CHÍ MẠNG — ĐÚNG HOÀN TOÀN.**

> [!CAUTION]
> [BỊ BÃI BỎ] §3.4 "Sự Tàng Hình Của Cặp Đôi (Pair Cloaking)" bị bãi bỏ toàn bộ.
> `citta_max` là primitive ưu tiên sinh tồn (chọn tín hiệu mạnh nhất), KHÔNG phải primitive triệt tiêu tín hiệu (cộng trái dấu).
> Pair Cloaking cần phép cộng signed, nhưng `scent_map` là unsigned và dùng `citta_max`.
> **Hai mục tiêu (ưu tiên sinh tồn vs triệt tiêu tín hiệu) cần hai primitive khác nhau.**
> Pair Cloaking vẫn là một ý tưởng hấp dẫn, nhưng cần kiến trúc khác (ví dụ: signed courtship overlay) để hiện thực hóa. Ghi vào OQ cho tương lai.

---

### Tổng Kết Erratum

| Mục | Hành động | Trạng thái |
|-----|-----------|------------|
| §3 tiêu đề | "Bảo Toàn" → "Ràng Buộc Cân Bằng" | ⚠️ Ghi nhận, giữ nguyên văn bản gốc |
| §3 phương trình | `∫ Nam + Nữ = 0` bị bãi bỏ | 💀 [BỊ BÃI BỎ TỪ §11.E5] |
| §3.4 Pair Cloaking | Toàn bộ bị bãi bỏ | 💀 [BỊ BÃI BỎ TỪ §11.E6] |
| §7 tiêu đề | "Chứng Minh" → "Mô Tả Cân Bằng" | ⚠️ Ghi nhận |
| §9.5 | Trở thành SSOT cho ràng buộc cân bằng | ✅ Không thay đổi |
| §10 | Ghi nhận feedback loop, giữ trạng thái Lý thuyết | ⚠️ Ghi nhận |
| E1 (citta_max) | Giới hạn phần cứng, không sửa | Theo dõi |

---

## §12. ERRATUM 2 — Phản Biện GPT (04/05/2026)

> **Nguồn:** Peer Review ngoại bộ (GPT). 7 điểm phản biện tập trung vào **ngôn ngữ, triết học và cấu trúc toán học**.
> **Tính chất:** GPT không tấn công code (code đúng), mà tấn công **narrative** — khoảng cách giữa tên gọi và bản chất.

### G1. "Advaita (Bất Nhị)" Thực Chất Là Strict Hierarchy

**Phản biện:** `citta_max` tạo ra total order rời rạc (4 mức ưu tiên cứng). Không có giao thoa, không có cộng hưởng. Winner-takes-all. Đây là **hệ phân cấp tuyệt đối**, không phải "phổ liên tục".

**Phán quyết: ✅ ĐÚNG.**

Tên "Advaita" (Bất Nhị) gợi ý sự hợp nhất, triệt tiêu đối lập. Nhưng `citta_max` không hợp nhất — nó **chọn kẻ thắng và xóa kẻ thua**. Đây là Dualism cực đoan nhất: luôn có 1 kẻ sống, phần còn lại chết.

> [!WARNING]
> **Đính chính tên gọi:** "Advaita Tensor" nên được hiểu là **"Strict Priority Tensor"** (Tensor Thứ Bậc Tuyệt Đối).
> Giữ tên "Advaita" theo Đạo Luật Di Sản (A40) nhưng ghi nhận: cái "bất nhị" ở đây không phải là sự hợp nhất, mà là sự **loại bỏ tầng lớp trung gian** — chỉ còn 1 tín hiệu duy nhất tồn tại tại mỗi điểm không-thời gian.

---

### G2. Mất Thông Tin — Memoryless Field (Chưa Formalize)

**Phản biện:** `citta_max` không chỉ lọc, mà **xóa hoàn toàn lịch sử môi trường**. Hệ không phân biệt được "chỗ này từng có thức ăn nhưng vừa có xác chết" và "chỗ này chưa bao giờ có gì ngoài xác chết". Đây là `information monotonicity` bị từ bỏ.

**Phán quyết: ✅ ĐÚNG — Cần formalize.**

> [!NOTE]
> **Gọi tên:** `scent_map` là **Stateless Spatial Field (Trường Không Gian Phi Trạng Thái)**.
> Mỗi ô chỉ chứa **tín hiệu hiện tại mạnh nhất**, không có lịch sử.
> Ký ức về môi trường nằm trong **cơ thể cá thể** (Scar, Reserve, Tension) — không nằm trong trường.
> Đây là design choice phù hợp với A17 (Zero-Heap): trường không gian là bảng trắng liên tục bị ghi đè.
> Cá thể Citta ghi nhớ bằng Sẹo, không bằng bản đồ.

---

### G3. "Bipolar Gradient" Là Categorical Polarity, Không Phải True Bipolar

**Phản biện:** `gradient = base - (phase << 1)` tạo ra +3, +1, -1, -3. Phase **quyết định hướng tuyệt đối**. Trail mạnh (inten=31) vẫn chỉ có gradient +1. Panic yếu (inten=1) vẫn có gradient -1. Phase áp đảo intensity về hướng.

**Phán quyết: ✅ ĐÚNG — Cần gọi tên rõ.**

> [!NOTE]
> **Gọi tên:** Hệ thống sử dụng **Categorical Polarity (Cực Tính Theo Danh Mục)**, không phải True Bipolar Field.
> Cấu trúc thực sự: `net_scent = intensity × gradient(phase)`.
> - **Phase** quyết định **hướng** (hút/đẩy) — giống hệ số dấu.
> - **Intensity** quyết định **biên độ** (mạnh/yếu) — giống hệ số lượng.
> - Hai tầng phân loại này **độc lập**: biết pha = biết hướng, bất kể cường độ.

---

### G4. `is_leaking` Predicate Mask — Branchless Nhưng Vẫn Là Phân Loại

**Phản biện:** `-(intensity > 0)` là predicate mask. Về logic, vẫn có phân loại (intensity==0 vs intensity>0). A33 nói "không if-else" nhưng predicate mask IS logical branching encoded in ALU.

**Phán quyết: ⚠️ ĐÚNG VỀ NARRATIVE — nhưng hợp lệ về kỹ thuật.**

INV-A33 trong `02_CITTA_INV.md` liệt kê rõ **Ngoại lệ**: "Ranh giới Phần cứng & Cổng Sinh Tử" — predicate mask `-(x > 0)` là Gate cho phép, không phải rẽ nhánh điều khiển luồng. CPU thực thi cả hai nhánh rồi mask kết quả — **không có branch misprediction**.

> [!NOTE]
> **Gọi tên chính xác:** A55 không loại bỏ phân loại — nó **đóng gói phân loại vào đại số bitwise**.
> Phân biệt: `if (x) { A } else { B }` (CPU rẽ nhánh) ≠ `result = A & mask(x)` (CPU chạy thẳng).
> Cái thứ nhất tạo bubble trong pipeline. Cái thứ hai không. A33 cấm cái thứ nhất.

---

### G5. Trục 8 Trở Thành Trục Đặc Quyền — Phá Đẳng Hướng

**Phản biện:** EVO-55 thống nhất 9 trục bằng `hridaya_static`. EVO-58 cho trục 8 cấu trúc riêng (3 bit pha + 5 bit cường độ). Tạo ra `anisotropy in state space`.

**Phán quyết: ✅ ĐÚNG — và đây là thiết kế có chủ đích.**

Trục 8.Phe **đúng là** trục đặc quyền — vì nó là trục duy nhất **nằm ngoài cơ thể cá thể**. 8 trục còn lại (Tension, Reserve, Scar...) là trạng thái nội tại. Trục 8 là **trường giao tiếp** (communication field) giữa các cá thể.

> [!NOTE]
> **Gọi tên:** Ma trận 9×9 có **2 lớp**:
> - **8 trục nội tại** (endogenous): Tension, Reserve, Scar, Density, Gen, Vel, Ojas, Size — đơn cực `[0..255]`.
> - **1 trục ngoại vi** (exogenous): Pheromone — lưỡng cực theo Categorical Polarity.
> Anisotropy này phản ánh sự khác biệt vật lý thực giữa "cơ thể" và "môi trường". EVO-55 thống nhất hàm truyền nội tại. EVO-58 cho phép trường ngoại vi có cấu trúc khác. Không mâu thuẫn — khác tầng.

---

### G6. Không Có Trạng Thái Trung Hòa Tức Thời

**Phản biện:** Hệ không có phép triệt tiêu `A + (-A) = 0`. Chỉ có chọn hoặc mất. §9.5 `∫ Trail + ∫ Panic ≈ 0` chỉ tồn tại ở mức diễn giải thời gian, không tồn tại ở mức trạng thái không gian tại một tick.

**Phán quyết: ✅ ĐÚNG — Đây là ràng buộc cốt lõi.**

> [!IMPORTANT]
> **Gọi tên:** Hệ thống Citta là **No-Annihilation System (Hệ Không Triệt Tiêu)**.
> - Tại mọi tick, mọi ô, **luôn có đúng 1 tín hiệu chiến thắng hoặc 0 (void)**.
> - Không bao giờ có trạng thái "hai tín hiệu trái dấu triệt tiêu nhau thành 0".
> - "Cân bằng" trong hệ này = **cân bằng qua thời gian** (temporal equilibrium), không phải cân bằng tức thời (instantaneous neutrality).
> - Đây chính xác là cách Pheromone hoạt động trong tự nhiên: phân tử mùi bay hơi theo thời gian, không bị "triệt tiêu" bởi phân tử đối nghịch.

---

### G7. "Tịnh Khiết 100%" — Chỉ Đúng Cho Code Audit

**Phản biện:** Tuyên bố này không đứng vững cho lý thuyết. Còn nhiều narrative chưa nhất quán.

**Phán quyết: ⚠️ ĐÚNG — Cần phân biệt rõ.**

> [!NOTE]
> **Phân biệt:**
> - **AGNI 100%** = Code audit (Naraka Máy Chém). Không có magic number, không có malloc, không có throw, không có if/else. → **ĐÚNG, vẫn đứng vững.**
> - **Lý thuyết tịnh khiết** = Nhất quán giữa tên gọi, narrative và toán học. → **CHƯA ĐẠT.** Cần tiếp tục gọt dũa ngôn ngữ.

---

### Tổng Kết Erratum GPT

| Vấn đề | Hành động | Bản chất |
|--------|-----------|----------|
| "Advaita" sai tên | Ghi nhận: Strict Priority Tensor | Ngôn ngữ |
| Memoryless Field | Formalize: Stateless Spatial Field | Cấu trúc |
| Categorical Polarity | Gọi tên: Phase=hướng, Intensity=biên độ | Toán học |
| Predicate mask vs A33 | Hợp lệ: INV-A33 Exception | Kỹ thuật ✅ |
| Anisotropy trục 8 | Gọi tên: 8 nội tại + 1 ngoại vi | Thiết kế có chủ đích |
| No-Annihilation | Formalize: Temporal equilibrium only | Ràng buộc cốt lõi |
| "100%" | Phân biệt: AGNI (code) vs Theory | Ngôn ngữ |

> **Kết luận GPT đúng:** EVO-58 thực chất là **"một hệ ưu tiên rời rạc, đơn kênh, không triệt tiêu, và mất thông tin theo thời gian"** (a discrete-priority, single-channel, no-annihilation, temporally-lossy system). Ghi nhận định nghĩa này thay thế narrative "phổ liên tục bất nhị".
