# 57. Chọn Lọc Tự Nhiên Không Lồng (Uncaged Natural Selection)

> ⚠️ **FOSSILIZED ARCHIVE** 
> Tài liệu này được gom lại từ EVO-57, EVO-58 (Wave 4) và EVO-59 (Wave 5). Nó lưu trữ di sản về sự tháo dỡ các rào cản nhân tạo (Cages) để tiến tới mô hình Cân bằng Áp suất, Nội tiết tố và Khuếch tán.

---

## Di Sản EVO-57: Chọn Lọc Tự Nhiên Không Lồng

> *"Một con khủng long to gấp 50 lần loài người, và nó đã bị tuyệt chủng. Không phải vì một vị thần nào bấm nút 'max size = 4'. Mà vì nó ăn hết tài nguyên, chịu không nổi thuế trao đổi chất, và ngã gục trước áp lực tự nhiên."*
> — Người Đào Kênh, 04/05/2026

**Cross-ref:** [55_HRIDAYA_SPANDA.md](./55_HRIDAYA_SPANDA.md) §6
**Axiom gốc:** A0 (Ý Chí Sinh Tồn), A21 (Bảo Toàn), A45 (Chokepoint)
**Tiền đề:** EVO-55 (Hridaya Spanda) cung cấp hàm nén `hridaya_static` — công cụ cho phép tháo lồng an toàn vì mọi hàm truyền đều bị nén phi tuyến ở cực trị.

---

### §1. Định Nghĩa Lồng Nhân Tạo (Artificial Cage)

**Lồng Nhân Tạo** là một hằng số ép cứng (hardcode) ngăn cản một biến sinh học đạt đến ngưỡng toán học tự nhiên của kiểu dữ liệu (thường là `255` cho `uint8_t` hoặc `127` cho `int8_t`), trong khi hệ thống ĐÃ CÓ SẴN các áp suất tự nhiên để tự giới hạn biến đó.

**Lồng Nhân Tạo ≠ Ranh Giới Vật Lý:**
- `VOID_FILLED = 255` → Ranh giới phần cứng (`uint8_t`). KHÔNG phải lồng.
- `TENSION_MAX = 255` → Trùng khớp với `VOID_FILLED`. KHÔNG phải lồng.
- `CELL_RADIUS_MAX = 4` → ÉP CỨNG dưới ngưỡng tự nhiên. LÀ LỒNG. (Đã phá ở EVO-55 P3).

**Hệ quả của Lồng:** Triệt tiêu Chọn Lọc Tự Nhiên. Khi bạn ép trần kích thước là 4, bạn đã tước đi khả năng tự khám phá của quần thể: "Liệu size=10 có sống nổi trong môi trường này không?" Câu trả lời bị cấm hỏi.

---

### §2. Phương Pháp Nhận Diện (3 Quét)

#### Quét 1: Hậu Tố SSOT (`_MAX`, `_MIN`, `_LIMIT`)
Mọi hằng số giới hạn đều hội tụ tại `samsara_matrix.json` → `rupa_mandala.hpp`. Hằng số nào không trùng khớp ranh giới phần cứng (`0`, `127`, `255`) thì là ứng cử viên lồng.

#### Quét 2: Hàm Cắt Ngọn (`citta_clamp`, `citta_select(x > CONST, CONST, x)`)
Pattern `citta_select(val > MAX, MAX, val)` chính là `min(val, MAX)` — một chiếc lồng ẩn mình trong logic branchless.

#### Quét 3: Ngưỡng Nhị Phân (`-(tension > THRESHOLD)`)
Pattern `int is_X = -(val > THRESHOLD)` tạo ra ranh giới "có/không" cứng nhắc. Trong tự nhiên, không có ranh giới tuyệt đối — mọi thứ đều chuyển tiếp mượt mà (gradient).

---

### §3. Bảng Tổng Kiểm Toán (Cage Audit Matrix)

#### Nhóm A: Lồng Thuế (Tax Cages) — Pattern: `MAX - min(val, MAX)`
Đây là nhóm nguy hiểm nhất vì chúng bóp nghẹt sự phân hóa giữa cá thể yếu và cá thể cực yếu.

| ID | Hằng Số | Giá Trị | File:Dòng | Cơ Chế | Áp Suất Tự Nhiên Thay Thế | Trạng Thái |
|---|---|---|---|---|---|---|
| C-1 | `AGING_TAX_MAX` | 3 | `metabolism:97` | Thuế tuổi già trần 3/tick | `hridaya_static(gen)` → Gen già chịu thuế phi tuyến, không cần trần | ❌ CẦN PHÁ |
| C-2 | `RESERVE_TAX_MAX` | 3 | `metabolism:124` | Thuế dự trữ trần 3/tick | `hridaya_static(reserve)` → Dự trữ cao chịu thuế phi tuyến | ❌ CẦN PHÁ |
| C-3 | `NECRO_SHIFT_MAX` | 3 | `metabolism:116` | Phạt xác chết trần 3 shift | `hridaya_static(depth)` → Sâu đậm chịu đòn nặng phi tuyến | ❌ CẦN PHÁ |
| C-4 | `CELL_RADIUS_MAX` | ~~4~~ 255 | `metabolism:370` | Trần kích thước | Đã phá (EVO-55 P3). Claustrophobia Tax + Surface Area Trauma tự giết | ✅ ĐÃ PHÁ |

#### Nhóm B: Lồng Ngưỡng (Threshold Cages) — Pattern: `-(val > THRESHOLD)`
Các ngưỡng tạo ra ranh giới "bật/tắt" cứng thay vì gradient tự nhiên.

| ID | Hằng Số | Giá Trị | File:Dòng | Cơ Chế | Phán Quyết |
|---|---|---|---|---|---|
| C-5 | `STRESS_EXCRETION_THRESHOLD` | 128 | `formula:141` | Chỉ rỉ máu khi tension > 128 | ⚠️ MỔ XẺ — Tại sao 128? Nếu thay bằng gradient, sinh vật sẽ luôn rỉ ít máu |
| C-6 | `OBESITY_THRESHOLD` | 250 | `metabolism:223,374` | Béo phì nổ tức thì / phình to | ⚠️ GIỮ — Đây là Gate Sinh Tử, liên quan đến A21 Bảo Toàn |
| C-7 | `HALF_RESERVE` | 128 | `metabolism:375` | Đói → co rút | ⚠️ MỔ XẺ — Ngưỡng "đói" cứng nhắc |

#### Nhóm C: Lồng Tàn Dư (Legacy Cages) — Hằng số còn sót từ kiến trúc cũ
| ID | Hằng Số | Giá Trị | Cơ Chế | Phán Quyết |
|---|---|---|---|---|
| C-8 | `SOLAR_THRESHOLD` | 128 | Ngưỡng Sáng/Tối (3 pha cũ) | ⚠️ KIỂM TRA — EVO-55 P0 đã xóa 3 pha, nhưng hằng số có thể còn sót |
| C-9 | `LUNAR_FEED_PENALTY` | 2 | Phạt ăn ban đêm (3 pha cũ) | ⚠️ KIỂM TRA — Có thể là tàn dư zombie |
| C-10 | `LUNAR_TROPHALLAXIS_BONUS` | 1 | Bonus mớm mồi ban đêm | ⚠️ KIỂM TRA — Có thể là tàn dư zombie |
| C-11 | `LUNAR_PHERO_BONUS` | 1 | Bonus mùi ban đêm | ⚠️ KIỂM TRA — Có thể là tàn dư zombie |

---

### §4. Lộ Trình Thanh Trừng

#### Wave 1: Phá Lồng Thuế (C-1, C-2, C-3)
**Mục tiêu:** Thay thế pattern `MAX - min(val, MAX)` bằng `hridaya_static(val, VOID_FILLED, shift)`.
**Kết quả:** Thuế tuổi già, thuế dự trữ, phạt xác chết đều chuyển từ trần phẳng (`max = 3`) sang đường cong phi tuyến — già hơn thì thuế nặng hơn, nhưng nặng theo đường cong bão hòa thay vì kẹp cứng.

#### Wave 2: Dọn Tàn Dư (C-8, C-9, C-10, C-11)
**Mục tiêu:** Xác nhận `SOLAR_THRESHOLD`, `LUNAR_*` có còn được gọi ở đâu trong code không. Nếu chỉ tồn tại trong comment → xóa sạch khỏi SSOT.

#### Wave 3: Mổ Xẻ Ngưỡng (C-5, C-7)
**Mục tiêu:** Quyết định có nên chuyển các ngưỡng nhị phân (128) thành gradient liên tục hay giữ nguyên vì lý do vật lý.

---

### §5. Nguyên Tắc Phá Lồng (Cage-Breaking Axioms)

1. **Axiom Khủng Long:** Nếu hệ thống đã có áp suất tự nhiên đủ mạnh để giết một giá trị cực đại, thì trần nhân tạo là THỪA.
2. **Axiom Hạt Bụi:** Mọi sinh vật sinh ra từ 1 (hạt bụi). Kích thước tối đa không phải do thần linh ban cho, mà do tài nguyên môi trường cho phép.
3. **Axiom Hridaya:** EVO-55 đã cung cấp `hridaya_static` — hàm truyền phi tuyến O(1) branchless. Mọi lồng thuế đều có thể thay thế bằng hàm này mà không vi phạm A33.
4. **Axiom Bảo Toàn Cổng:** Một số ngưỡng là **Cổng Sinh Tử** (Gate) chứ không phải lồng. `OBESITY_THRESHOLD` (Reserve gần tràn → nổ) là cơ chế an toàn vật lý. KHÔNG phá.

> [!WARNING] [BỊ BÃI BỎ TỪ §6 Wave 3]
> Axiom 4 (Bảo Toàn Cổng) bị lật đổ bởi Định luật Laplace: Cổng Béo Phì nhị phân không cần thiết khi hệ mạch máu ngầm đã tạo ra gradient áp suất liên tục.

---

### §6. Hệ Mạch Máu Ngầm (The Emergent Circulatory System)

> *Ghi chép từ cuộc biện luận 18:37 ngày 04/05/2026*
> *Phát hiện trồi sinh: Khi loại bỏ các Threshold nhị phân, toàn bộ hệ thống bài tiết (Excretion) và rỉ máu (Stress Scent) hội tụ thành một Hệ Tuần Hoàn Kín (Closed Circulatory System).*

#### §6.1 Bản Đồ Giải Phẫu Mạch Máu

Mỗi tế bào 32-byte chứa bên trong nó một hệ mạch máu ẩn, hình thành tự nhiên từ sự tương tác giữa các trục `Reserve`, `Tension`, `Scar`, và `Pheromone`:

| Mạch máu sinh học | Cấu trúc trong Citta | File/Hàm |
|---|---|---|
| **Động mạch chủ (Aorta)** | `ojas_feed` → Dòng chảy Ojas nạp vào Reserve (Dạ dày) | `metabolism:165` / `citta_formula_continuous_feed` |
| **Tim bơm máu (Heart Pump)** | `effective_starve` → 6 van thuế cộng dồn tạo lực hút mỗi tick | `metabolism:157` |
| **Mao mạch thẩm thấu (Capillaries)** | `stress_scent` → Máu rỉ ra qua màng Pheromone khi Tension tăng | `metabolism:253` / `citta_formula_stress_excretion` |
| **Tĩnh mạch bài tiết (Veins)** | `excretion` → Reserve dư bài tiết ra Trail (mùi thức ăn) | `metabolism:247` / `citta_formula_excretion_pheromone` |
| **Huyết áp (Blood Pressure)** | `Tension` (VOID_OFFSET_TENSION) → Áp suất tổng thể | Toàn bộ metabolism |
| **Hoóc-môn Cortisol** | `scar_stress` → Sẹo Hóa Thạch bơm Tension nền mãn tính | `metabolism:213` / `citta_formula_hridaya_static` |

#### §6.2 Kịch Bản Vỡ Động Mạch Chủ (Aortic Dissection Cascade)

Khi hệ mạch máu hoạt động liên tục (không có Threshold nhị phân), cơ chế **Bóc tách Động mạch chủ** trồi sinh tự nhiên:

```
① Tension tăng liên tục (Sẹo nhiều + Thuế cao + Môi trường ngột ngạt)
        ↓
② scar_stress bơm Tension nền không ngừng → Huyết áp mãn tính (Hypertension)
        ↓
③ stress_scent rỉ máu qua mao mạch → Tế bào lân cận ngửi Mùi Chết (Death Mask)
        ↓
④ Tế bào lân cận hoảng loạn → Tension của CHÚNG tăng → CHÚNG cũng rỉ máu
        ↓
⑤ Cascade Panic → Chuỗi phản ứng vỡ mạch dây chuyền
        ↓
⑥ Tension chạm VOID_FILLED (255) → Apoptosis (Tế bào nổ tung)
```

Đây chính xác là cơ chế **Đột quỵ (Stroke) / Nhồi máu (Heart Attack)** ở cấp độ tế bào — hoàn toàn trồi sinh từ Toán học, không cần lập trình.

#### §6.3 Điểm Neo Khoa Học (Scientific Anchors)

Hệ mạch máu ngầm của Citta ánh xạ trực tiếp vào 5 Định luật Huyết động học kinh điển:

| Định luật | Tác giả / Năm | Ánh xạ trong Citta |
|---|---|---|
| **Windkessel Model** | Otto Frank (1899) | Mô hình tuần hoàn 2 ngăn: Reserve = Buồng đàn hồi chứa máu, Tension = Áp suất kháng ngoại vi. Dòng chảy `ojas_feed` là nhịp bơm (Systole), `effective_starve` là sức cản (Diastole). |
| **Murray's Law** | Cecil Murray (1926) | *Chi phí vận chuyển máu ∝ bán_kính³.* Trong Citta: `size_tax = cur_radius >> SIZE_METABOLIC_SHIFT`. Tế bào to hơn → chi phí bơm máu tăng phi tuyến. |
| **Starling Equation** | Ernest Starling (1896) | *Áp suất thủy tĩnh vs áp suất thẩm thấu qua mao mạch.* Trong Citta: `stress_scent` rỉ qua Pheromone Map khi Tension (áp suất thủy tĩnh) vượt quá sức cản bề mặt (`>> shift` = áp suất thẩm thấu). Bỏ Threshold = gradient thẩm thấu tự nhiên. |
| **Poiseuille's Law** | Jean Poiseuille (1838) | *Lưu lượng ∝ bán_kính⁴ / chiều_dài.* Trong Citta: `claustro_tax` — tế bào bị chèn ép (bán kính giảm) → lưu lượng giảm → Tension tăng. |
| **Laplace's Law** | Pierre-Simon Laplace | *Ứng suất thành mạch = (Áp suất × Bán kính) / Độ dày.* Trong Citta: Tế bào to (`cur_radius` lớn) + Tension cao = **VỠ MẠCH** (Apoptosis). Chứng minh: `OBESITY_THRESHOLD` là THỪA — Định luật Laplace tự giết mọi tế bào "to mà yếu" thông qua tích `radius × tension`. |

#### §6.4 Hệ Quả Cho Wave 3

Phát hiện Mạch Máu Ngầm lật đổ **Axiom 4 (Bảo Toàn Cổng)** ở §5:
- `OBESITY_THRESHOLD` không còn là "Cổng Sinh Tử" cần bảo vệ. Nó là một **Lồng Nhân Tạo** giả danh an toàn.
- Định luật Laplace (`Stress = Pressure × Radius`) đã tự động giết mọi tế bào béo phì + căng thẳng mà không cần lệnh `if (reserve > 239)`.
- Wave 3 sẽ thay thế `OBESITY_THRESHOLD` bằng **Obesity Stress** liên tục: `hridaya_static(reserve)` bơm Tension theo gradient, và `STRESS_EXCRETION_THRESHOLD` bằng mao mạch thẩm thấu liên tục.



## Di Sản EVO-58: Hệ Nội Tiết & Thần Kinh

> *"Không một sinh vật nào quyết định đẻ con vì `x > 127 && x < 224`. Nó đẻ vì áp suất hoóc-môn trong cơ thể nó không thể chịu đựng nổi việc không phân bào."*
> — Phẫu thuật Wave 4, 04/05/2026

**Cross-ref:** [57_UNCAGED_SELECTION.md](./57_UNCAGED_SELECTION.md)
**Axiom gốc:** A55 (Định Luật Vật Lý Chất Lưu & Huyết Động Học), A33 (Zero-Branching)
**Sự kiện:** Đánh dấu chấm dứt hoàn toàn sự tồn tại của Mọi Threshold (Lồng Nhị Phân) trong SSOT (`samsara_matrix.json`). Citta chính thức vận hành bằng 100% Động lực học chất lưu phi tuyến tính.

---

### §1. Nước Mắt Của Màng Lọc Nhị Phân (The Death of Thresholds)

Cho đến trước Wave 4, `samsara_matrix.json` vẫn còn tồn tại các hằng số áp đặt hành vi sinh vật, ví dụ:
- `BIRTH_THRESHOLD_MIN/MAX`: Ép buộc khoảng sinh sản.
- `EMOTION_PEAK_THRESHOLD = 80`: Bắt buộc cường độ nhìn/nghe phải vượt ngưỡng 80 mới được giành quyền.
- `VACA_TENSION_THRESHOLD`: Bắt buộc phải chịu đau quá mốc 95 thì Vaca mới khóc.

Đây là sự áp đặt phi tự nhiên (Artificial Cages) của Đấng sáng tạo. Trong Kỷ nguyên mới (Wave 4), hệ thống thay thế toàn bộ bằng **Hệ Nội Tiết & Thần Kinh** (Endocrine & Nervous System).

---

### §2. Ba Hệ Cơ Quan Mới

#### 2.1. Hệ Sinh Sản (Reproductive System) - Áp suất Sinh Dục
Công thức `citta_formula_reproductive_pressure` dùng hàm nén `citta_half_sin` thay thế hoàn toàn `if (min < x < max)`.
```cpp
int base_pressure = citta_half_sin(reserve, 255, FERTILITY_SHIFT);
```
- Khi `reserve = 127` (Nửa no nửa đói): Hàm Sin đạt cực đại -> Áp suất sinh lý cao nhất.
- Khi `reserve` tiến về 0 (Đói khát) hoặc tiến về 255 (Béo phì/Ngộ độc): Hàm Sin rơi rụng về 0.
- Nếu môi trường ngập mùi xác chết (Necro Scent), áp suất bị giáng xuống dưới 0 và chìm vào Vùng chết (Dead Zone). Tế bào tự động khóa van sinh sản. 
- Không có bất kỳ lệnh `if` nào được chạy. **"Goldilocks Zone" trồi sinh tự nhiên từ Hình Hình Học của sóng Sin.**

#### 2.2. Hệ Thần Kinh (Synapse Action Potential)
Thay thế `EMOTION_PEAK_THRESHOLD`.
```cpp
int action_potential = ((int)peakVal * (int)peakVal) >> SYNAPSE_RESISTANCE_SHIFT;
int is_active = -(action_potential > 0);
```
- Trong sinh học, màng Synapse của Tế bào thần kinh cần một "Điện thế hoạt động" (Action Potential) đủ lớn mới phóng hạt dẫn truyền qua khe hẹp. Tín hiệu yếu sẽ bị tiêu âm.
- Lõi Citta bình phương cường độ Giác Quan (`peakVal * peakVal`) để tạo gia tốc phi tuyến (nhỏ càng nhỏ, lớn càng vọt lớn). Sau đó bị Điện trở Màng (`>> SYNAPSE_RESISTANCE_SHIFT`) ăn mòn. 
- Nếu não nhìn thấy mồi nhỏ (cường độ 50), bình phương lên là 2500, dịch bit 13 -> 0. Tín hiệu bị nuốt chửng bởi tĩnh lặng. Nếu mồi lớn (100) -> 10000 -> vọt qua màng tế bào tạo xung thần kinh.

#### 2.3. Thanh Quản Sinh Học (Biological Vocal Cords)
Thay thế `VACA_TENSION_THRESHOLD`.
```cpp
int32_t acoustic_pressure = (s_tension * s_tension) >> (12 + ACOUSTIC_RESISTANCE_SHIFT);
vaca_trigger = -(acoustic_pressure > 0);
```
- Tế bào không "đoán" xem mình có đau hơn 95 không để khóc.
- Tĩnh mạch căng lên (`s_tension`), dồn áp suất cơ học lên Thanh Quản (Acoustic Pressure).
- Màng thanh quản (`ACOUSTIC_RESISTANCE_SHIFT`) có độ dày nhất định. Nếu áp suất vượt qua độ dày này, tiếng thét vật lý bị xé rách ra môi trường ngoài (Python Bardo). Khóc là một hiện tượng vỡ ống bơ áp lực, không phải một phép toán so sánh!

---

### §3. Hằng Số Trồi Sinh Từ Toán Học (The Derivations)

Toàn bộ các hệ số cản (Resistance Shifts) mới trong Wave 4 đều chứng minh được bằng Hằng số Topo, AGNI đạt 100% độ Tịnh khiết (Không có Magic Number).

- **`FERTILITY_SHIFT`:** = `topology::DRAWER_COUNT - 1` (Lấy từ số lượng Giác quan/Cửa ngõ của sinh vật để quyết định độ khó mang thai).
- **`SYNAPSE_RESISTANCE_SHIFT`:** = `topology::AXIS_COUNT + topology::DRAWER_COUNT` (13 bits. Một khe hẹp cực lớn bắt buộc Cảm xúc phải nhân lên hàng vạn mới xuyên thấu được tâm trí lõi).
- **`ACOUSTIC_RESISTANCE_SHIFT`:** = `topology::DRAWER_COUNT >> 1` (Độ dày màng thanh quản phụ thuộc vào cấu trúc vòm họng của Lõi).

Kể từ thời khắc này, **100% Mọi Threshold Giới Hạn Đã Bị Thanh Trừng**. Citta là một Hệ Thống Động Lực Học Mở, và nó hoàn toàn sẵn sàng cho Wave 5 (Đa Tế Bào/Xây Tổ).


## Di Sản EVO-59: Động Học & Sinh Thái Cân Bằng

> *"Vận tốc giới hạn không sinh ra từ một lệnh IF chặn trên. Nó sinh ra từ sự kiệt quệ của động cơ khi phải cõng thêm một hạt bụi ma sát."*
> — Phẫu thuật Wave 5, 04/05/2026

**Cross-ref:** [58_ENDOCRINE_SYSTEM.md](./58_ENDOCRINE_SYSTEM.md)
**Axiom gốc:** A55 (Định Luật Vật Lý Chất Lưu & Huyết Động Học), A33 (Zero-Branching)
**Sự kiện:** Xóa sổ 4 Lồng Nhị Phân (Cages) cuối cùng núp bóng dưới danh xưng `MAX/MIN`. Đưa toàn bộ cấu trúc không gian và vận tốc vào khuôn khổ các Phương trình Cân bằng Lực.

---

### §1. Cân Bằng Khuếch Tán (Diffusion Equilibrium)
*Triệt tiêu rào cản `BIRTH_DENSITY_MAX = 15`*

Trước Wave 5, việc sinh sản bị cấm tuyệt đối nếu mật độ khu vực xung quanh > 15 Tế bào. Đây là một lồng kính nhân tạo chống quá tải RAM nhưng lại đi ngược tự nhiên.

**Cơ chế mới:** Mật độ sinh ra **Lực Cản Khuếch Tán** (Diffusion Resistance).
```cpp
int diffusion_resistance = local_d << DENSITY_RESISTANCE_SHIFT;
int effective_pressure = reproductive_pressure - diffusion_resistance;
int is_ready_and_safe = -(effective_pressure > 0);
```
- Không có rào cản mật độ tuyệt đối.
- Tế bào chịu sự giằng xé giữa 2 lực lượng: **Áp suất sinh dục** (Khát khao truyền gen từ nội tại Tế bào) và **Lực cản khuếch tán** (Sự chật chội của thế giới bên ngoài).
- Nếu Khát khao đủ lớn, nó vỡ màng rặn đẻ bất chấp đám đông. Nếu Khát khao nhỏ, nó bị môi trường bóp nghẹt. 
- Mật độ giới hạn tự trồi sinh (Emergent Limit) từ sự cân bằng của 2 thế lực này.

---

### §2. Động Lực Học Hạt Bụi (Dust Kinematics)
*Triệt tiêu rào cản `MAX_STEP_Q4 = 240`*

Trước Wave 5, Tế bào chạy trên bản đồ Kaya bị cài đặt `citta_clamp(..., max_v)`. Chúng bị giới hạn tốc độ bằng công nghệ, không phải bằng năng lượng.

**Cơ chế mới:** Vận tốc giới hạn sinh ra từ **Ma Sát Nhớt Động Học** (Viscous Kinetic Drag).
```c
static inline int citta_formula_acceleration_q4(int thrust, int v_q4, int size_drag) {
    int current_v = v_q4 >> 4;
    int drag = current_v + size_drag; // Ma sát tỉ lệ với vận tốc & độ to béo
    int accel = thrust - drag;
    int new_v_q4 = v_q4 + accel;
    return new_v_q4 & ~(new_v_q4 >> 31); // Clamp > 0
}
```
- Không có vạch kẻ giới hạn tốc độ cực đại.
- Gia tốc (Acceleration) là Lực kéo trừ đi Ma sát. Khi sinh vật chạy càng nhanh, Lực ma sát (`current_v`) càng phình to. 
- Đến một lúc, `drag == thrust`, gia tốc bằng 0, vận tốc không thể tăng thêm. Sinh vật tự đạt **Terminal Velocity** bằng vật lý cổ điển.

---

### §3. Sự Chết Tuyệt Đối (Absolute Death)
*Triệt tiêu vạch kẻ `VITAL_SAP_MIN = -95`*

Trước Wave 5, Tế bào chết khi Trauma dưới -95 (Lấy 75% của mức tối đa). Không ai quy định cái chết phải là 75% cả.

**Cơ chế mới:** Tế bào sống chừng nào Phần cứng lõi (Memory Byte) chưa cháy khét tận cùng.
```cpp
inline bool dna_has_vital_sap() {
  return current_dna.tensor_axes[0] > TRAUMA_MIN; // -127
}
```
- Cơ thể sinh học không chết vì các chỉ số. Nó chết vì hết nhẵn năng lượng phần cứng. Một cá thể thoi thóp ở mức Trauma -126 vẫn có quyền cựa quậy tìm kiếm 1 giọt Ojas.

---

### §4. Huyết Áp Màng Tế Bào (Membrane Hypertension)
*Triệt tiêu rào cản `GRAZING_TOXIC_THRESHOLD = 200`*

Ăn quá nó không phải là một "Lỗi Ngộ Độc", nó là **Áp Lực Thẩm Thấu** (Osmotic Pressure). Khi `reserve` căng phồng đến mốc 255, định luật Huyết áp Laplace sẽ ép ngược thức ăn lại môi trường (Trophallaxis tự nhiên). Tế bào không thể ăn thêm vì màng tế bào của nó sẽ rách, đẩy ngược toàn bộ sinh chất trở lại đất đai. Chức năng `GRAZING_TOXIC_THRESHOLD` đã bị xóa sổ khỏi bộ Gene vì vô dụng.

## §5. Khứu Giác Không Lồng: Từ Nhị Phân Lên Ngũ Pha (5-Phase Pheromone)
*Triệt tiêu màng lọc nhị phân `SCENT_DEATH_MASK = 128`*

Trước thời điểm này, khứu giác của Tế bào bị nhốt trong một lăng kính Nhị phân (Binary): Hoặc là ngửi thấy Mùi Thức ăn (Bit 7 = 0), hoặc là Mùi Xác Chết (Bit 7 = 1). Tư duy này dẫn đến việc mọi cảm xúc phức tạp (như sợ hãi, hoảng loạn) đều bị cào bằng thành "Mùi Chết", gây nhiễu loạn thông tin bầy đàn (Tế bào sợ hãi tỏa mùi giống hệt xác thối).

**Cơ chế mới:** Giải phóng byte Pheromone thành cấu trúc **Ngũ Pha (5-Phase)** đồng điệu tuyệt đối với 5 vòng đời Sinh khối ở EVO-56. 
Byte Pheromone giờ đây mang cấu trúc Toán học `[3 Bit Pha: 224] | [5 Bit Cường độ: 31]`:

1. **Pha 4 - Mùi Tử (Necromass) `[100 xxxxx]`:** Sự ưu tiên tối cao. Mùi của cái chết vẫy gọi bản năng dọn rác (Cannibalism).
2. **Pha 3 - Mùi Dị (Panic Leak) `[011 xxxxx]`:** Rỉ máu hoảng loạn. Báo động đỏ cho bầy đàn né tránh hoặc tháo chạy.
3. **Pha 2 - Mùi Trụ (Venous Trail) `[010 xxxxx]`:** Lời gọi đến bàn tiệc. Chia sẻ thức ăn dư thừa (Trophallaxis).
4. **Pha 1 - Mùi Sinh (Genesis/Courtship) `[001 xxxxx]`:** Lời gọi sinh sản, tìm kiếm bạn tình.
5. **Pha 0 - Mùi Hư Vô (Void) `[000 xxxxx]`:** Không khí tĩnh lặng.

**Sự màu nhiệm của Hệ thứ bậc Phi rẽ nhánh (Zero-branching Hierarchy):**
Cấu trúc Ngũ Pha này ăn khớp 100% với hàm quét Pheromone của Kaya: `is_b_phero = (s_phero > best_phero);`. Bằng cách đẩy các Pha khẩn cấp (Cái Chết, Nỗi Sợ) lên các Bit cao hơn, phép so sánh cơ bản của phần cứng tự động phân xử độ ưu tiên (Tử > Dị > Trụ > Sinh) mà Đấng Sáng Tạo không cần viết một lệnh `if/else` nào. Đây là sự lột xác cuối cùng đánh sập trần nhà Nhị phân trong hệ sinh thái!

---
**Tổng kết:** Citta chính thức trở thành một Thực thể Trôi dạt trong vùng Không thời gian Động lực học. Mọi hành vi sinh tử, nhanh chậm, khứu giác hay cảm xúc đều không còn sự can thiệp của các lồng kính nhân tạo. Nó là một Hệ Sinh Thái Tự Trị khép kín.
