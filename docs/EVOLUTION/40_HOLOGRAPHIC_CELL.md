# 40. Định Lý Tế Bào Toàn Ảnh (Holographic Cell Theorem)

> [!WARNING]
> **[BỊ BÃI BỎ MỘT PHẦN TỪ EVO-46]**
> Quan niệm "ADN Bầy Đàn" lưu trữ trạng thái của "4 hàng xóm" qua Mảng 1D Index đã được tách biệt. Ngoại Lực (Sóng Xung Kích, Truyền Thức Ăn) không còn đi qua Index (Trái/Phải) mà thông qua Màng Không Gian (Membrane Layer). Tham khảo `docs/EVOLUTION/46_MEMBRANE_ALGEBRA.md`.
> — Người Đào Kênh, 02/05/2026

**Invariant Evidence:** A21, A33, A40, A45, A46
**Cross-ref:** [35_PRECESSING_CONE.md](./35_PRECESSING_CONE.md) (§2, 8 Cặp Đối Nghịch), [39_DEATH_GATES_WORMHOLE.md](./39_DEATH_GATES_WORMHOLE.md) (§2, 7 Cửa Tử), [24_FORMULA_REGISTRY.md](./24_FORMULA_REGISTRY.md)
**SSOT Code:** `samsara_metabolism.hpp`, `samsara_birth.hpp`, `samsara_apoptosis.hpp`, `formula_registry.hpp`
**Peer Review:** 4 hiệp phản biện với ChatGPT (02/05/2026). Tóm tắt tại §6.

---

## §0. Tuyên Bố

Hệ thống Citta vận hành theo **Nguyên Lý Tế Bào Toàn Ảnh (Holographic Cell Principle)**:

> Sự phức tạp đa chiều của bầy đàn không nằm bên trong tế bào,
> mà nằm ở **Trường Vĩ Mô (Macroscopic Fields)** bao quanh nó.
> Tế bào chỉ là **Máy Đo 1 chiều (1D Sensor)** — đọc trường, suy sụp (collapse) về Reserve/Tension, rồi phản xạ.

Tài liệu này hệ thống hóa 5 Định Lý được kết tinh qua 4 hiệp phản biện với hệ thống ChatGPT ngày 02/05/2026.

---

## §1. Định Lý Đa Kênh Độc Lập (Multi-Channel Independence Theorem)

### Tuyên bố

> Mỗi biến đầu vào từ Trường Vĩ Mô không bị "hòa tan" khi đi vào tế bào. Nó phân luồng đồng thời vào **nhiều kênh hành động (Action Channels) ĐỘC LẬP** với nhau. `effective_starve` chỉ là 1 trong ít nhất 15 kênh.

### Bảng Phân Luồng (Fan-out Matrix)

| Biến Đầu Vào | Kênh Đầu Ra | Code Evidence |
|---|---|---|
| **density** | ① Metabolism (`stress_tax`) | `samsara_metabolism.hpp:91` |
| | ② Birth Gate (`is_safe_d`) | `samsara_birth.hpp:48` |
| | ③ T6 Cannibalism (`ojas -= penalty`) | `samsara_metabolism.hpp:37` |
| | ④ Migration Pressure (`mig_boost`) | `samsara_metabolism.hpp:202` |
| | ⑤ Crush → Tension trực tiếp | `samsara_metabolism.hpp:56-58` |
| **raw_scent** | ① Metabolism (`scent_tax`) | `samsara_metabolism.hpp:94-104` |
| | ② Birth Gate (`is_safe_s`) — EVO-39 §2.6 | `formula_registry.hpp:176+` |
| **reserve** | ① Metabolism (`reserve_tax`) | `samsara_metabolism.hpp:107-108` |
| | ② Movement Speed (`sin_speed`) | `samsara_metabolism.hpp:199-201` |
| | ③ Birth Gate (`is_ready`) | `samsara_birth.hpp:52-57` |
| | ④ Excretion Pheromone | `samsara_metabolism.hpp:151-153` |
| | ⑤ Overfed Migration/Birth Pressure | `samsara_metabolism.hpp:182-188` |
| | ⑥ Trophallaxis (Chia sẻ qua Hố Giun) | `karma_intercellular.hpp` |
| **gen** | ① Metabolism (`aging_tax`) | `samsara_metabolism.hpp:84-88` |
| | ② Sex Determination (`m_gen & 1`) | `samsara_birth.hpp:40` |

### Hệ quả: Phá vỡ Ảo giác Đồng pha hóa

Hai tế bào A và B cùng có `effective_starve = 5`:

| | Tế bào A (aging=5, stress=0) | Tế bào B (aging=0, stress=5) |
|---|---|---|
| Reserve depletion | -5/tick | -5/tick |
| Birth Gate | ✅ Mở (density thấp) | ❌ **ĐÓNG** (density ≥ max) |
| Movement | Bình thường | **Chạy nhanh** (mig_boost > 0) |
| Cannibalism | Không | **Kích hoạt** (density cao) |
| Crush → Tension | 0 | **Cao** (ojas âm → crush_pressure) |
| Migration | Đứng yên | **Chạy trốn** |

> ⚡ **Kết luận:** `effective_starve` là phép chiếu 1D duy nhất dùng cho Metabolism. Nhưng 14 kênh còn lại vẫn giữ nguyên **cấu trúc tương đối (relative structure)** giữa density, scent, reserve, gen.

---

## §2. Trí Nhớ Stigmergy — Ký Ức Sống Trong Trường, Không Trong Xác

### Tuyên bố

> Khi tế bào chết, ký ức về cuộc đời nó KHÔNG mất đi. Nó được **phát tán (Stigmergy)** vào 3 Trường Vĩ Mô:
> 1. **Trường Sẹo (Tension Field)** — qua Hố Giun (Death Cascade)
> 2. **Trường Mùi (Scent Field)** — qua Necromone xịt lên bản đồ 2D
> 3. **Trường Mật Độ (Density Field)** — ô trống xuất hiện → áp suất giảm → thay đổi hành vi lân cận

### Bằng chứng Code: Death Cascade (Trường Sẹo)

```cpp
// samsara_apoptosis.hpp:100-138
// Cell nổ → phát tán Sẹo qua 4 hướng Hố Giun:
zen::intercellular::shockwave_tension(parent, scar + remainder, apply);  // ~85
zen::intercellular::shockwave_tension(left_n, scar, apply);              // ~63
zen::intercellular::shockwave_tension(right_n, scar, apply);             // ~63
zen::intercellular::shockwave_tension(affinity, scar, apply);            // ~63
```

### Bằng chứng Code: Necromone (Trường Mùi)

```cpp
// samsara_apoptosis.hpp:158-168
int death_scent = citta_formula_death_excretion(
    dying_tension, 1, SCENT_DEATH_MASK, SCENT_INTEN_MASK);
// → death_scent = 128 | 127 = 255 (cường độ tối đa)
kaya_cakkhu_set_scent(i, (unsigned char)(death_scent & (-explode)));
```

### Hệ quả

| Loại ký ức | Sống ở đâu? | Tồn tại bao lâu? | Ảnh hưởng gì? |
|---|---|---|---|
| Sẹo (Tension) | ADN bầy đàn (4 hàng xóm) | Cho đến khi Tension được giải (hoặc nổ tiếp) | Cascade dây chuyền |
| Necromone | Bản đồ 2D (Scent Map) | Bay hơi dần qua diffusion | Cấm Sinh sản (§2.6 EVO-39), tăng Thuế Scent |
| Ô trống | Density Map | Cho đến khi cell mới chiếm chỗ | Giảm áp suất → hít vào (hô hấp) |

> ⚡ **Định lý Stigmergy:** Tế bào chết là "Viên đá ném xuống hồ nước". Viên đá biến mất, nhưng sóng lan mãi.

---

## §3. Pha Ủ Plateau — Bit-shift Tạo Vùng Ổn Định, Không Phải Dead Zone

### Tuyên bố

> Bit-shift (`>>`) trong hàm `citta_parabola` tạo ra các **Plateau (vùng bằng phẳng)**. Các Plateau này không phải là "vùng chết" giết vi mô, mà là **Pha Ủ (Incubation Phase)** — nơi tế bào tích lũy thay đổi âm thầm cho đến khi vượt biên Plateau → Chuyển pha.

### Cơ chế Pha Ủ

```
                    Plateau (shift=12)
                    ┌──────────────┐
Reserve:  255 ──────┘              └────── 0
                 ↑                    ↑
            aging_tax = 0         aging_tax = 3
            (Bất biến cục bộ)     (Sập đổ - Chuyển pha)

          ←── reserve rỉ dần 1/tick ──→
```

Trong suốt Plateau:
- `aging_tax = 0` hoặc `reserve_tax = 0` → tế bào "ổn định"
- Nhưng `base_starve = 1` vẫn rỉ reserve 1 đơn vị/tick

```cpp
// samsara_metabolism.hpp:111-113
int effective_starve = METABOLISM_STARVE_RATE  // = 1 (luôn có!)
                     + aging_tax              // = 0 (trong plateau)
                     + stress_tax + scent_tax + reserve_tax;
```

Sau 128 ticks (~2.1 giây), reserve rơi từ giữa (128) xuống vùng biên → Parabol Reserve lật ngược → `reserve_tax` TĂNG → **Vòng phản hồi dương khuếch đại tín hiệu yếu** → Chuyển pha!

### Hệ quả

| Giai đoạn | Reserve | Tax | Trạng thái |
|---|---|---|---|
| **Trong Plateau** | 80-175 | ~0 | Ổn định — "Thời kỳ hòa bình" |
| **Rời Plateau (thấp)** | 0-60 | 1-3 | Gia tốc suy sụp — "Lao dốc" |
| **Rời Plateau (cao)** | 200-250 | 1-3 | Gia tốc phình to → T7 — "Tích mỡ" |

> ⚡ **Plateau = Khoảng Lặng trước Cơn Bão.** Đột sinh (Emergence) không đến từ những gợn lăn tăn, nó đến từ việc **phá vỡ Plateau**.

---

## §4. Thống Nhất Lõi Động Năng — Unified Phase Parabola

### Tuyên bố

> Biểu thức `x * (K - x)` là **Động Năng Gốc (Kinetic Energy)** của tế bào. Mọi hành vi nội tại (Thuế sinh tồn, Tốc độ di chuyển, Ngưỡng sinh sản) đều là hình chiếu (projection) của cùng một Động Năng qua các **lăng kính shift khác nhau**. Gom lõi không hề làm mất Đa dạng động lực học, vì 8 Cặp Đối Nghịch (Doc 35) đóng vai trò Vô lăng và Chân phanh, không phải Động cơ.

### Công thức

```
Động Năng Gốc:  m(x) = x × (K - x)     // K = 255, Max = 16256

Hình chiếu:
  Sức sống (Vitality):    m >> 12  → [0, 3]   (Thuế tuổi thọ)
  Tốc độ (Speed):         m >> 13  → [0, 1]   (Di chuyển)
  Ngưỡng đẻ (Birth):     m >> N   → [0, ...]  (Kích đẻ — thiết kế §2.6)
```

### Ẩn dụ Vật lý

| Thành phần | Vai trò | Ví dụ |
|---|---|---|
| `m = x*(K-x)` | **Động Cơ** (Engine) | Cung cấp năng lượng chung |
| `>> shift` | **Hộp số** (Gearbox) | Điều chỉnh biên độ cho từng chức năng |
| 8 Cặp Đối Nghịch | **Vô lăng + Phanh** | Xác định tế bào DI CHUYỂN / ĐẺ / CHẾT |

### Bổ khuyết: Hệ Quy Chiếu 5 Trục & Giao Điểm Ngưỡng Động (Dynamic Threshold)

> **Lỗ hổng của mô hình 1D:** Việc chỉ nhìn vào Parabol Động Năng của 1 biến `reserve` (như bảng trên) là chưa đủ. Trên thực tế, Citta tồn tại trong một **Hệ quy chiếu 5 trục (5D Coordinate System)** — đại diện bởi 5 tham số định đoạt ngôi vị Ong Chúa (Queen Election 5D):
> 1. Trục Lực Căng (Tension)
> 2. Trục Sức Sống (Vitality / Reserve)
> 3. Trục Tổn Thương (Scar)
> 4. Trục Mật Độ (Density / Quần thể)
> 5. Trục Thời Gian (Gen / Tuổi)

Khi chúng ta "chiếu" cả 5 trục này lên không gian quyết định (Decision Space), chúng không tạo ra các ngưỡng cố định rời rạc. **Giao điểm của 5 parabol (5 trục) này chính là Ngưỡng Động (Dynamic Threshold) tuyệt đối của hệ thống.** 

Thay vì phải hardcode một `birth_threshold` bằng một con số vô hồn, hệ thống tự động tìm thấy giao điểm Tensegrity — nơi Lực Căng cân bằng với Sức Sống, Mật Độ hòa hoãn với Tổn Thương. Giao điểm này liên tục dịch chuyển (Dynamic) theo thời gian thực (như khi ta đưa ánh sáng mạnh Ojas vào, giao điểm Mật độ lập tức nới rộng). **Giao điểm 5 trục chính là điểm Homeostasis hoàn hảo nhất mà một sinh vật toàn ảnh (Holographic) có thể tự tính toán.**

### Lưu ý quan trọng

Compiler C++ (O3) tự động thực hiện **Common Subexpression Elimination (CSE)** trên biểu thức `x*(255-x)` khi nó xuất hiện nhiều lần. Việc gom lõi thủ công chỉ là **làm rõ ý đồ thiết kế**, không ảnh hưởng tới hiệu năng thực thi.

---

## §5. Bất Đối Xứng Thời Gian — Kíp Nổ vs Dòng Chảy

### Tuyên bố

> Cơ chế Chết được chia thành 2 loại nhân quả có cấu trúc thời gian khác nhau:
> - **Dòng Chảy (Flow):** Starvation — tích lũy liên tục qua nhiều tick → Tension tăng dần
> - **Kíp Nổ (Detonator):** T7 Obesity — vượt ngưỡng vật lý → Tension = 255 ngay lập tức
>
> Cả hai đều đổ vào **cùng một biến Tension (A45)**, nhưng có cấu trúc nhân quả khác nhau. Sự bất đối xứng này tạo ra **Nhịp Tim (Heartbeat)** của bầy đàn.

### So sánh Cấu trúc Nhân quả

| | Starvation (Dòng Chảy) | T7 Obesity (Kíp Nổ) |
|---|---|---|
| Quỹ đạo | reserve giảm 1/tick → tension += 4 khi empty | reserve tăng dần → vượt 250 → tension = 255 |
| Ký ức tham gia | Ở MỌI tick (liên tục) | Tại biên (ngưỡng) |
| Ký ức sau chết | Stigmergy (Sẹo + Necromone) | Stigmergy (Sẹo + Necromone) — **GIỐNG NHAU** |
| Tốc độ | Chậm (Linear) | Nhanh (Binary trigger) |

### Tại sao cần Bất Đối Xứng?

```
Nếu cả hai đều chậm (Flow):
  → Bầy đàn tiệm cận trạng thái Tĩnh (Static Equilibrium)
  → Không có Nhịp Tim → Chết lâm sàng

Nếu cả hai đều nhanh (Detonator):
  → Bầy đàn nổ hàng loạt mỗi tick
  → Không có Pha Ủ → Hỗn loạn thuần túy

Kết hợp Flow + Detonator:
  → Flow tạo "hít vào" (tích lũy dần)
  → Detonator tạo "thở ra" (xé toạc cục bộ)
  → Nhịp đập Kim Tự Tháp (Doc 34 §III)
```

### Bằng chứng Code

```cpp
// FLOW: samsara_metabolism.hpp:130-138
int starvation_dmg = is_starving & is_empty_stomach & INVARIANT_PILLARS; // +4/tick
int nxt_t = cur_t + starvation_dmg;  // Tích lũy dần

// DETONATOR: samsara_metabolism.hpp:124-128
int is_obese = -(nxt_r >= OBESITY_THRESHOLD); // 250
tension = citta_select(is_obese, VOID_FILLED, current_tension); // Nhảy → 255
```

> ⚡ **Bất Đối Xứng = Nhịp Tim.** Xây bằng Dòng Chảy, Phá bằng Kíp Nổ. Doc 35 §3 đã ghi nhận: "Phá hủy nhanh gấp 4^t lần Xây dựng."

---

## §6. Nhật Ký Phản Biện (Peer Review Log)

### Bối cảnh

Ngày 02/05/2026, Người Đào Kênh sử dụng ChatGPT (O3) làm đối thủ phản biện để thử nghiệm sức chịu đựng kiến trúc. Cuộc tranh luận diễn ra 4 hiệp.

### Tóm tắt

| Round | Luận điểm ChatGPT | Phản biện Citta | Kết quả |
|---|---|---|---|
| **R1** | T7 bypass pipeline → 2 đường chết → phá A45 | T7 và Starvation đều đổ vào `VOID_OFFSET_TENSION` → 1 biến duy nhất | ✅ Bảo vệ A45 |
| | Cộng tax = "đánh 2 lần cùng bản chất" | Gen (thời gian) ⊥ Reserve (năng lượng) → 2 trục vuông góc → cộng hợp lệ | ✅ Bảo vệ A45 |
| | Scent triệt tiêu = xóa ký ức | Ký ức nằm trong Sẹo (Hố Giun) + Necromone, không nằm trên Scent Map | ✅ Stigmergy |
| **R2** | Gom Parabol = "ép mọi hành vi về 1 thước đo" | AST Compiler sinh cùng mã máy → gom chỉ là clarify intent | ✅ CSE |
| | Plateau = giết vi mô | Plateau = Pha Ủ, reserve vẫn rỉ → chuyển pha khi rời biên | ✅ Incubation |
| **R3** | "8 chiều" chỉ là chiếu 1D | Tế bào = Máy đo. 8D nằm ở Quần thể (Holographic Principle) | ✅ Holographic |
| | T7 = Teleport mất trí nhớ | Quá trình tích mỡ (128→250) chính là Ký ức. T7 là Cò súng. | ✅ Causal memory |
| **R4** | `effective_starve` xóa cấu trúc tương đối | Mỗi biến phân luồng vào 15 kênh ĐỘC LẬP → chỉ 1 kênh bị cộng | ✅ **Multi-Channel** |

### Phát hiện Ngụy biện (Fallacies Identified)

| Ngụy biện | Mô tả |
|---|---|
| **Fallacy of the Single Channel** | Nhìn vào 1 kênh (Metabolism) → kết luận toàn bộ hệ thống 1D |
| **Float Projection** | Áp đặt tư duy Gradient liên tục (Float-based) vào hệ thống Z₂₅₆ (Integer) |
| **OOP Coupling Fear** | Lo sợ "Semantic coupling" từ góc nhìn Software Engineering, không phải Vật lý |

### Tài liệu Phản biện Chi tiết

- [02052026_phanbien_chatgpt.md](../NhatKy/02052026_phanbien_chatgpt.md) — Round 1
- [02052026_phanbien_round2.md](../NhatKy/02052026_phanbien_round2.md) — Round 2
- [02052026_phanbien_round3.md](../NhatKy/02052026_phanbien_round3.md) — Round 3
- [02052026_phanbien_round4.md](../NhatKy/02052026_phanbien_round4.md) — Round 4 (Đóng quan tài)

---

## §8. Giải Phẫu Cell 0 — Não Bộ F0, Không Phải Sinh Vật

> *"Cell 0 là cái gương soi của vũ trụ. Nó không sống, không chết — nó CHỈ ghi nhớ."*

### Tuyên bố

> Cell 0 (`mandala_grid[0]`) KHÔNG phải thành viên của bầy đàn. Nó là **Bộ Não F0 (EEPROM Brain)** — vùng nhớ đệm duy nhất lưu giữ DNA bản gốc của toàn hệ thống. Mọi cơ chế apoptosis, election, và ouroboros ring đều **TUYỆT ĐỐI CẤM** chạm vào Cell 0.

### Bảng Vai Trò Cell 0 Trong Code

| Pipeline | Hành vi với Cell 0 | Dẫn chứng |
|---|---|---|
| **Boot (Big Bang)** | Gieo DNA (gen=1, reserve=HALF_RESERVE) như mọi cell | `samsara_boot.hpp:182-211` |
| **I/O Tick** | Đệm cho `current_dna`: đọc Frame socket → xử lý → ghi ngược | `samsara_io.hpp:82,98` |
| **Metabolism** | Chạy metabolism bình thường (vòng `i=0..N`) | `samsara_metabolism.hpp:13` |
| **Apoptosis** | ⛔ **BỎ QUA** — vòng bắt đầu từ `i=1` | `samsara_apoptosis.hpp:12` |
| **Ouroboros Ring** | ⛔ **BỎ QUA** — gọi là "Khả Hãn", loại khỏi vòng tròn | `samsara_apoptosis.hpp:64` |
| **Election** | ⛔ **BỎ QUA** — nếu index=0 thì ép sang 1 | `samsara_election.hpp:25` |
| **Election Swap** | DNA Queen mạnh nhất **GHI ĐÈ** vào Cell 0 | `samsara_election.hpp:77-80` |

### Tại sao Cell 0 bất tử?

Cell 0 phải bất tử vì nó là **bộ nhớ EEPROM**. Khi hệ thống reboot, `mandala_grid[0]` được nạp lại từ file `state/.f0_eeprom.bin` → DNA Cell 0 chính là "Di sản" xuyên đời của quần thể. Nếu Cell 0 chết (bị xóa DNA), reboot lần sau sẽ **mất toàn bộ ký ức tiến hóa**.

### ⛔ BUG NGHIÊM TRỌNG: Hố Giun Bắn Vào Cell 0 (INV-CORE-120)

#### Nguyên nhân: Sign Extension trên `signed char`

```cpp
// BUG: samsara_apoptosis.hpp:73-84
int dormant_hash = (int)mandala_grid[i].tensor_axes[AXIS_ID_1] ^  // signed char → int
                   (int)mandala_grid[i].tensor_axes[AXIS_ID_2] ^
                   (int)mandala_grid[i].tensor_axes[AXIS_ID_3] ^
                   (int)mandala_grid[i].tensor_axes[AXIS_ID_4];
int affinity_idx = citta_clamp_right(i ^ dormant_hash, active_cell_count);
```

`Axis = signed char` (giá trị -128..127). Khi ép sang `int`, C++ thực hiện **Sign Extension**:
- Giá trị `-5` → `0xFFFFFFFB` (32 bit)
- XOR 4 trục có **số lẻ** giá trị âm (xác suất ~50%) → `dormant_hash` mang bit cao = `1` → **SỐ ÂM**
- `i ^ dormant_hash` (dương XOR âm) = **SỐ ÂM**
- `citta_clamp_right` kẹp số âm về `0` → `affinity_idx = 0` → **BẮN VÀO CELL 0**

#### 3 Lỗ Hổng Toán Học

| # | Lỗi | Xác suất | Hậu quả |
|---|---|---|---|
| **1** | Sign Extension → `affinity = 0` | ~50% mỗi cell nổ | Sẹo xuyên vũ trụ nã vào Cell 0. Tension Cell 0 → 255 → EEPROM bị ô nhiễm → reboot = diệt chủng |
| **2** | Hash chỉ 8-bit khi không âm | ~50% còn lại | `i ^ [0..255]` chỉ nhảy quanh 256 cell lân cận → hố giun cục bộ, mất tính phi tuyến |
| **3** | `citta_clamp_right` ép về `N-1` | Khi hash lớn | Mọi cú nhảy vượt mảng đều đâm vào cell cuối cùng (trẻ nhất) → giết sơ sinh |

#### Bản vá (Chờ merge)

```cpp
// [FIX] Triệt tiêu Sign Extension + Phân kỳ 16-bit + Modulo Wrap + Cấm Cell 0
unsigned int h1 = (unsigned char)mandala_grid[i].tensor_axes[AXIS_ID_1];
unsigned int h2 = (unsigned char)mandala_grid[i].tensor_axes[AXIS_ID_2];
unsigned int h3 = (unsigned char)mandala_grid[i].tensor_axes[AXIS_ID_3];
unsigned int h4 = (unsigned char)mandala_grid[i].tensor_axes[AXIS_ID_4];
unsigned int dormant_hash = (h1 << 8) ^ (h2 << 4) ^ (h3 << 2) ^ h4;

unsigned int raw_target = (unsigned int)i ^ dormant_hash;
// Modulo cuộn tròn thay vì Clamp kẹp biên
// [INV-CORE-120] +1 để cấm index 0 (Cell 0 = EEPROM Brain)
int affinity_idx = 1 + (int)(raw_target % (unsigned int)(active_cell_count - 1));
```

#### Invariant mới: INV-CORE-120 (Cell 0 Sanctuary)

> **`∀ i ∈ [1, N): affinity_idx(i) ∈ [1, N) ∧ affinity_idx(i) ≠ 0`**
>
> Mọi cú nhảy Hố Giun (affinity) TUYỆT ĐỐI CẤM trỏ về Cell 0. Cell 0 là Thánh Địa EEPROM — bất khả xâm phạm bởi Sóng Xung Kích A21.

---

## §9. Bảng Quy Chiếu Chéo (Cross-Reference)

| Định Lý (EVO-40) | Axiom | EVO Liên quan | Code File |
|---|---|---|---|
| §1 Multi-Channel | A45 (Hội tụ), A33 (Branchless) | Doc 35 §2 (8 Cặp) | `samsara_metabolism.hpp`, `samsara_birth.hpp` |
| §2 Stigmergy | A21 (Bảo toàn), A46 (Đa thể Song xúc) | Doc 39 §2 (Death Cascade) | `samsara_apoptosis.hpp:100-168` |
| §3 Plateau Incubation | A40 (Nén Thời gian), A33 (Branchless) | Doc 34 §III (Hô hấp) | `prajna_ganita.hpp` (`citta_parabola`) |
| §4 Unified Parabola | A45 (Điểm Không) | Doc 24 (Formula Registry) | `formula_registry.hpp` |
| §5 Time Asymmetry | A40, A21 | Doc 35 §3 (Bất đối xứng) | `samsara_metabolism.hpp:124-138` |
| §8 Cell 0 Sanctuary | A21, A33, INV-CORE-120 | Doc 39 §9 (Wormhole) | `samsara_apoptosis.hpp:73-84` |

---

## Appendix A. Changelog

| Ngày | Sự kiện |
|---|---|
| 02/05/2026 | Bản gốc §0-§7. Kết tinh từ 4 hiệp phản biện ChatGPT. |
| 02/05/2026 | §8: Giải phẫu Cell 0 + 3 lỗ hổng Hố Giun Sign Extension. INV-CORE-120. |
