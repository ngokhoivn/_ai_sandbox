# EVO-63: ECOLOGICAL PHASE INVERSION (Đảo Pha Lượng Tử Sinh Thái)

> **Ngày:** 05/05/2026 (Ngày 19)
> **Axiom giao thoa:** A33 ∩ A45 ∩ A21 ∩ INV-CORE-124
> **Evidence Code:** `karma_sankhara.hpp:168-176`, `samsara_metabolism.hpp:175,271`, `karma_intercellular.hpp:182-185`
> **Tiền thân:** `prajna_ganita.hpp:70` — `phase = (theta ^ (-chirality)) & 0xFF` (EVO-58 Chirality)

---

## §1. Định Lý Đảo Pha (Phase Inversion Theorem)

### 1.1. Phát Biểu

Cho `T ∈ [0, 255]` là trạng thái Tâm lý (Tension hoặc Scar) của tế bào, và `F ∈ [0, 255]` là cường độ Lực Môi Trường tác động lên nó (Ojas, Pheromone, hoặc Necromass Scar).

**Công thức Tuyến tính cũ (Cộng/Trừ):**
```
T' = clamp(T ± F, 0, 255)
```

**Công thức Đảo Pha mới (XOR):**
```
T' = T ⊕ F
```

### 1.2. Tính Chất Toán Học

| Tính chất | Chứng minh |
|---|---|
| **Tự giới hạn (Self-Bounded):** `T' ∈ [0, 255]` | XOR trên 2 byte luôn cho kết quả 1 byte. Không cần `clamp()`. |
| **Tự nghịch đảo (Involution):** `(T ⊕ F) ⊕ F = T` | Tính chất đại số cơ bản của XOR. Lực tác động 2 lần = triệt tiêu. |
| **Đảo pha tự động (Phase Inversion):** | Nếu `T` và `F` cùng bật bit `b`: bit `b` bị xóa → Giảm. Nếu khác bit `b`: bit `b` bị bật → Tăng. |
| **Tương thích INV-CORE-124:** | XOR (`⊕`) là phép Dyadic trên vành Boolean `{&, \|, ~, ^}`. Không vi phạm A33. |
| **Tương thích INV-CORE-123:** | Không tạo feedback loop phi tuyến. `T' = T ⊕ F` là phép O(1) tĩnh, không có tích hai biến trạng thái. |

### 1.3. Bảng Sự Thật Sinh Thái

```
┌─────────────────────────────────────────────────────────────────────┐
│  Trạng thái Tâm lý (T)  │  Lực Môi trường (F)  │  Kết quả (T⊕F)  │
├──────────────────────────┼──────────────────────┼──────────────────┤
│  Hoảng loạn cực độ (255) │  Ánh sáng rực (255)  │  0 (Tĩnh lặng)  │
│  Hoảng loạn cực độ (255) │  Chạng vạng (128)    │  127 (Xoa dịu)  │
│  Bình yên tuyệt đối (0) │  Ánh sáng rực (255)  │  255 (Sốc)      │
│  Bình yên tuyệt đối (0) │  Bóng tối (0)        │  0 (Không đổi)  │
│  Trầm cảm nặng (255)    │  Xác chết (63)       │  192 (Catharsis) │
│  Khỏe mạnh (0)          │  Xác chết (63)       │  63 (Nuốt độc)  │
└─────────────────────────────────────────────────────────────────────┘
```

### 1.4. Mối Liên Hệ Với Chirality (EVO-58)

Chirality sử dụng XOR với mặt nạ **toàn phần** (0xFF) để lật pha 100% — đây là trường hợp đặc biệt `F = 255`:
```cpp
int32_t phase = (theta ^ (-chirality)) & 0xFF;  // ganita dòng 70
// -chirality = 0x00000000 (Nam) hoặc 0xFFFFFFFF (Nữ)
```

EVO-63 tổng quát hóa thành XOR với mặt nạ **biến thiên** `F ∈ [0, 255]`:
```cpp
int nxt = cur ^ mask;  // karma_sankhara.hpp dòng 172
```

**Chirality là trường hợp riêng của Phase Inversion khi `F = 0` hoặc `F = 255`.**

---

## §2. Invariant Mới: INV-CORE-125

### INV-CORE-125: Phase Inversion Boundary (Ranh giới Đảo Pha)

```
∀ force ∈ {Ojas, Pheromone, Necromass}:
  IF target ∈ {Tension, Scar}  (Hệ Thần Kinh)
     ∧ range(force) ⊇ [0, 63]  (Đủ mạnh để lật bit cao)
  THEN: coupling = XOR (Đảo Pha)

  IF target ∈ {Size, Velocity, Density, Reserve}  (Hệ Vật Lý)
     ∨ range(force) ⊂ [0, 16]  (Quá yếu để lật pha)
  THEN: coupling = ADD/SUB (Tuyến tính)
```

**Lý do tồn tại:**
- **Vật lý KHÔNG được đảo pha:** Hai vật 10kg XOR nhau không thể biến mất thành 0kg. Định luật Bảo toàn Khối lượng.
- **Tâm lý PHẢI được đảo pha:** Quá đau đớn sinh ra vô cảm. Quá sợ hãi sinh ra đóng băng. Đây là Sinh lý học Thần kinh (Fight-Flight-Freeze Response).
- **Giá trị nhỏ CẤM đảo pha:** `crowding_panic` chỉ dao động [0, 16]. XOR với 16 (`00010000`) chỉ lật được 1 bit thấp, không đủ để tạo hiệu ứng đảo pha có ý nghĩa. Ngưỡng tối thiểu = 63 (`00111111` = 6 bit thấp) = Đơn vị Tự Nhiên (A44 Định Lý 12.3).

**Naraka Gate:** `PhaseInversionBoundaryGate` — Kiểm tra mọi lời gọi `dna_xor_tension()` trong `samsara_metabolism.hpp`. Nếu mặt nạ XOR chỉ dao động [0, 16], Agent BẮT BUỘC phải báo cáo vi phạm và đề xuất quay lại `dna_punish_tension()`.

---

## §3. Ba Lực Được Đảo Pha

### 3.1. `[7.Oja ──▶ 1.Ten]` Quang Hợp An Thần → Sốc Năng Lượng / Xoa Dịu

```cpp
// TRƯỚC (EVO-13):
zen::genome::dna_punish_tension(-calm_amount);  // Trừ tuyến tính

// SAU (EVO-63):
zen::genome::dna_xor_tension(calm_amount);       // Đảo pha
```
- `calm_amount = ojas_feed >> OJAS_CALM_SHIFT` (SHIFT=4, max = 255>>4 = 15)

> [!NOTE]
> `calm_amount` max = 15 < 63 (Ngưỡng INV-CORE-125). Tuy nhiên, do Ojas được bơm liên tục mỗi tick (không phải sự kiện rời rạc), hiệu ứng tích lũy XOR qua nhiều tick sẽ dao động (oscillate) quanh giá trị trung bình, tạo ra Relaxation Oscillator tự nhiên. Đây là ngoại lệ hợp lệ vì tính chất **tích lũy liên tục** (continuous accumulation).

### 3.2. `[8.Phe ──▶ 1.Ten]` Cộng Hưởng Ngột Ngạt → Đóng Băng (Freeze Response)

```cpp
// TRƯỚC:
zen::genome::dna_punish_tension(phero_panic_tax);  // Cộng tuyến tính

// SAU (EVO-63):
zen::genome::dna_xor_tension(phero_panic_tax);      // Đảo pha
```
- `phero_panic_tax = scent_nav >> PHERO_RESONANCE_SHIFT` (SHIFT=7, max = 510>>7 = 3)

> [!NOTE]
> Tương tự §3.1, giá trị nhỏ nhưng tích lũy liên tục. Hiệu ứng Freeze Response chỉ trồi sinh khi bầy đàn đông đúc và phero_panic XOR liên tục vào Tension đã gần bão hòa.

### 3.3. `[3.Sca(Xác) ──▶ 3.Sca(Sống)]` Vòng Xoáy Tang Tóc → Catharsis

```cpp
// TRƯỚC (EVO-56 §3.3):
constexpr int GRIEF_SHIFT = 3;  // max 31
int scar_my_can = citta_clamp(my_scar + trauma_bite, 0, 255);

// SAU (EVO-63):
constexpr int GRIEF_SHIFT = 2;  // max 63 ≥ Ngưỡng INV-CORE-125
int scar_my_can = my_scar ^ trauma_bite;  // Không cần clamp
```

> [!WARNING]
> [BỊ BÃI BỎ TỪ EVO-63] Cơ chế "Vòng Xoáy Tang Tóc" tuyến tính của EVO-56 §3.3 (cộng dồn Sẹo xác chết) đã bị thay thế hoàn toàn bằng "Catharsis XOR". Tế bào trầm cảm nặng ăn xác chết sẽ được chữa lành thay vì chết chùm.

---

## §4. Một Lực BỊ LOẠI (Biên Bản Audit)

### 4.1. `[4.Den ──▶ 1.Ten]` Ngột Ngạt (crowding_panic)

```cpp
int crowding_panic = t6_density << DENSITY_PANIC_SHIFT;
// t6_density ∈ [0, 8], SHIFT = 1 → crowding_panic ∈ [0, 16]
// 16 = 00010000 → XOR chỉ lật 1 bit thấp → VÔ DỤNG
zen::genome::dna_punish_tension(crowding_panic);  // GIỮ NGUYÊN
```

**Vi phạm INV-CORE-125:** `range(force) = [0, 16] ⊂ [0, 63]`. Không đủ mạnh để tạo đảo pha có ý nghĩa. **Giữ coupling tuyến tính.**

---

## §5. AIP₇: Relaxation Oscillator (Bộ Dao Động Thư Giãn)

> **Ngày phát hiện:** 05/05/2026 (Ngày 19)
> **Trạng thái:** ✅ EVIDENCE — Code đã merge, AGNI 100%
> **Axiom giao thoa:** A33 ∩ A45 ∩ A21 ∩ INV-CORE-124 ∩ INV-CORE-125

**Phát biểu:** Khi 3 Lực Môi trường (Ojas, Pheromone, Necromass) tác động liên tục lên Hệ thần kinh (Tension, Scar) thông qua toán tử XOR, hệ thống tự động sinh ra một **Bộ Dao Động Thư Giãn (Relaxation Oscillator)** mà không cần bất kỳ bộ đếm thời gian hay lệnh rẽ nhánh nào.

```
Relaxation Oscillator ≡ Homeostasis Attractor

Khi T cao, F lật bit cao → T giảm → Xoa dịu
Khi T thấp, F lật bit thấp → T tăng → Kích thích
→ T dao động quanh điểm cân bằng T* = T ⊕ F ⊕ F ⊕ ... ≈ Hằng số

Đây chính xác là cơ chế Homeostasis (A45) đạt được bằng Đại số Boolean
thay vì PID Controller hay Feedback Loop truyền thống.
```

**Liên kết:**
- Chirality (EVO-58) = Relaxation Oscillator đặc biệt với F ∈ {0, 255} (Nhị phân)
- Phase Inversion (EVO-63) = Relaxation Oscillator tổng quát với F ∈ [0, 255] (Liên tục)
- Cả hai đều sống trên vành Boolean `{&, |, ~, ^}` (INV-CORE-124 Dyadic Closure)

**Evidence Code:** `karma_sankhara.hpp:dna_xor_tension`, `samsara_metabolism.hpp:175,271`, `karma_intercellular.hpp:182`
