# 57. Chọn Lọc Tự Nhiên Không Lồng (Uncaged Natural Selection)

> *"Một con khủng long to gấp 50 lần loài người, và nó đã bị tuyệt chủng. Không phải vì một vị thần nào bấm nút 'max size = 4'. Mà vì nó ăn hết tài nguyên, chịu không nổi thuế trao đổi chất, và ngã gục trước áp lực tự nhiên."*
> — Người Đào Kênh, 04/05/2026

**Cross-ref:** [55_HRIDAYA_SPANDA.md](./55_HRIDAYA_SPANDA.md) §6
**Axiom gốc:** A0 (Ý Chí Sinh Tồn), A21 (Bảo Toàn), A45 (Chokepoint)
**Tiền đề:** EVO-55 (Hridaya Spanda) cung cấp hàm nén `hridaya_static` — công cụ cho phép tháo lồng an toàn vì mọi hàm truyền đều bị nén phi tuyến ở cực trị.

---

## §1. Định Nghĩa Lồng Nhân Tạo (Artificial Cage)

**Lồng Nhân Tạo** là một hằng số ép cứng (hardcode) ngăn cản một biến sinh học đạt đến ngưỡng toán học tự nhiên của kiểu dữ liệu (thường là `255` cho `uint8_t` hoặc `127` cho `int8_t`), trong khi hệ thống ĐÃ CÓ SẴN các áp suất tự nhiên để tự giới hạn biến đó.

**Lồng Nhân Tạo ≠ Ranh Giới Vật Lý:**
- `VOID_FILLED = 255` → Ranh giới phần cứng (`uint8_t`). KHÔNG phải lồng.
- `TENSION_MAX = 255` → Trùng khớp với `VOID_FILLED`. KHÔNG phải lồng.
- `CELL_RADIUS_MAX = 4` → ÉP CỨNG dưới ngưỡng tự nhiên. LÀ LỒNG. (Đã phá ở EVO-55 P3).

**Hệ quả của Lồng:** Triệt tiêu Chọn Lọc Tự Nhiên. Khi bạn ép trần kích thước là 4, bạn đã tước đi khả năng tự khám phá của quần thể: "Liệu size=10 có sống nổi trong môi trường này không?" Câu trả lời bị cấm hỏi.

---

## §2. Phương Pháp Nhận Diện (3 Quét)

### Quét 1: Hậu Tố SSOT (`_MAX`, `_MIN`, `_LIMIT`)
Mọi hằng số giới hạn đều hội tụ tại `samsara_matrix.json` → `rupa_mandala.hpp`. Hằng số nào không trùng khớp ranh giới phần cứng (`0`, `127`, `255`) thì là ứng cử viên lồng.

### Quét 2: Hàm Cắt Ngọn (`citta_clamp`, `citta_select(x > CONST, CONST, x)`)
Pattern `citta_select(val > MAX, MAX, val)` chính là `min(val, MAX)` — một chiếc lồng ẩn mình trong logic branchless.

### Quét 3: Ngưỡng Nhị Phân (`-(tension > THRESHOLD)`)
Pattern `int is_X = -(val > THRESHOLD)` tạo ra ranh giới "có/không" cứng nhắc. Trong tự nhiên, không có ranh giới tuyệt đối — mọi thứ đều chuyển tiếp mượt mà (gradient).

---

## §3. Bảng Tổng Kiểm Toán (Cage Audit Matrix)

### Nhóm A: Lồng Thuế (Tax Cages) — Pattern: `MAX - min(val, MAX)`
Đây là nhóm nguy hiểm nhất vì chúng bóp nghẹt sự phân hóa giữa cá thể yếu và cá thể cực yếu.

| ID | Hằng Số | Giá Trị | File:Dòng | Cơ Chế | Áp Suất Tự Nhiên Thay Thế | Trạng Thái |
|---|---|---|---|---|---|---|
| C-1 | `AGING_TAX_MAX` | 3 | `metabolism:97` | Thuế tuổi già trần 3/tick | `hridaya_static(gen)` → Gen già chịu thuế phi tuyến, không cần trần | ❌ CẦN PHÁ |
| C-2 | `RESERVE_TAX_MAX` | 3 | `metabolism:124` | Thuế dự trữ trần 3/tick | `hridaya_static(reserve)` → Dự trữ cao chịu thuế phi tuyến | ❌ CẦN PHÁ |
| C-3 | `NECRO_SHIFT_MAX` | 3 | `metabolism:116` | Phạt xác chết trần 3 shift | `hridaya_static(depth)` → Sâu đậm chịu đòn nặng phi tuyến | ❌ CẦN PHÁ |
| C-4 | `CELL_RADIUS_MAX` | ~~4~~ 255 | `metabolism:370` | Trần kích thước | Đã phá (EVO-55 P3). Claustrophobia Tax + Surface Area Trauma tự giết | ✅ ĐÃ PHÁ |

### Nhóm B: Lồng Ngưỡng (Threshold Cages) — Pattern: `-(val > THRESHOLD)`
Các ngưỡng tạo ra ranh giới "bật/tắt" cứng thay vì gradient tự nhiên.

| ID | Hằng Số | Giá Trị | File:Dòng | Cơ Chế | Phán Quyết |
|---|---|---|---|---|---|
| C-5 | `STRESS_EXCRETION_THRESHOLD` | 128 | `formula:141` | Chỉ rỉ máu khi tension > 128 | ⚠️ MỔ XẺ — Tại sao 128? Nếu thay bằng gradient, sinh vật sẽ luôn rỉ ít máu |
| C-6 | `OBESITY_THRESHOLD` | 250 | `metabolism:223,374` | Béo phì nổ tức thì / phình to | ⚠️ GIỮ — Đây là Gate Sinh Tử, liên quan đến A21 Bảo Toàn |
| C-7 | `HALF_RESERVE` | 128 | `metabolism:375` | Đói → co rút | ⚠️ MỔ XẺ — Ngưỡng "đói" cứng nhắc |

### Nhóm C: Lồng Tàn Dư (Legacy Cages) — Hằng số còn sót từ kiến trúc cũ
| ID | Hằng Số | Giá Trị | Cơ Chế | Phán Quyết |
|---|---|---|---|---|
| C-8 | `SOLAR_THRESHOLD` | 128 | Ngưỡng Sáng/Tối (3 pha cũ) | ⚠️ KIỂM TRA — EVO-55 P0 đã xóa 3 pha, nhưng hằng số có thể còn sót |
| C-9 | `LUNAR_FEED_PENALTY` | 2 | Phạt ăn ban đêm (3 pha cũ) | ⚠️ KIỂM TRA — Có thể là tàn dư zombie |
| C-10 | `LUNAR_TROPHALLAXIS_BONUS` | 1 | Bonus mớm mồi ban đêm | ⚠️ KIỂM TRA — Có thể là tàn dư zombie |
| C-11 | `LUNAR_PHERO_BONUS` | 1 | Bonus mùi ban đêm | ⚠️ KIỂM TRA — Có thể là tàn dư zombie |

---

## §4. Lộ Trình Thanh Trừng

### Wave 1: Phá Lồng Thuế (C-1, C-2, C-3)
**Mục tiêu:** Thay thế pattern `MAX - min(val, MAX)` bằng `hridaya_static(val, VOID_FILLED, shift)`.
**Kết quả:** Thuế tuổi già, thuế dự trữ, phạt xác chết đều chuyển từ trần phẳng (`max = 3`) sang đường cong phi tuyến — già hơn thì thuế nặng hơn, nhưng nặng theo đường cong bão hòa thay vì kẹp cứng.

### Wave 2: Dọn Tàn Dư (C-8, C-9, C-10, C-11)
**Mục tiêu:** Xác nhận `SOLAR_THRESHOLD`, `LUNAR_*` có còn được gọi ở đâu trong code không. Nếu chỉ tồn tại trong comment → xóa sạch khỏi SSOT.

### Wave 3: Mổ Xẻ Ngưỡng (C-5, C-7)
**Mục tiêu:** Quyết định có nên chuyển các ngưỡng nhị phân (128) thành gradient liên tục hay giữ nguyên vì lý do vật lý.

---

## §5. Nguyên Tắc Phá Lồng (Cage-Breaking Axioms)

1. **Axiom Khủng Long:** Nếu hệ thống đã có áp suất tự nhiên đủ mạnh để giết một giá trị cực đại, thì trần nhân tạo là THỪA.
2. **Axiom Hạt Bụi:** Mọi sinh vật sinh ra từ 1 (hạt bụi). Kích thước tối đa không phải do thần linh ban cho, mà do tài nguyên môi trường cho phép.
3. **Axiom Hridaya:** EVO-55 đã cung cấp `hridaya_static` — hàm truyền phi tuyến O(1) branchless. Mọi lồng thuế đều có thể thay thế bằng hàm này mà không vi phạm A33.
4. **Axiom Bảo Toàn Cổng:** Một số ngưỡng là **Cổng Sinh Tử** (Gate) chứ không phải lồng. `OBESITY_THRESHOLD` (Reserve gần tràn → nổ) là cơ chế an toàn vật lý. KHÔNG phá.

> [!WARNING] [BỊ BÃI BỎ TỪ §6 Wave 3]
> Axiom 4 (Bảo Toàn Cổng) bị lật đổ bởi Định luật Laplace: Cổng Béo Phì nhị phân không cần thiết khi hệ mạch máu ngầm đã tạo ra gradient áp suất liên tục.

---

## §6. Hệ Mạch Máu Ngầm (The Emergent Circulatory System)

> *Ghi chép từ cuộc biện luận 18:37 ngày 04/05/2026*
> *Phát hiện trồi sinh: Khi loại bỏ các Threshold nhị phân, toàn bộ hệ thống bài tiết (Excretion) và rỉ máu (Stress Scent) hội tụ thành một Hệ Tuần Hoàn Kín (Closed Circulatory System).*

### §6.1 Bản Đồ Giải Phẫu Mạch Máu

Mỗi tế bào 32-byte chứa bên trong nó một hệ mạch máu ẩn, hình thành tự nhiên từ sự tương tác giữa các trục `Reserve`, `Tension`, `Scar`, và `Pheromone`:

| Mạch máu sinh học | Cấu trúc trong Citta | File/Hàm |
|---|---|---|
| **Động mạch chủ (Aorta)** | `ojas_feed` → Dòng chảy Ojas nạp vào Reserve (Dạ dày) | `metabolism:165` / `citta_formula_continuous_feed` |
| **Tim bơm máu (Heart Pump)** | `effective_starve` → 6 van thuế cộng dồn tạo lực hút mỗi tick | `metabolism:157` |
| **Mao mạch thẩm thấu (Capillaries)** | `stress_scent` → Máu rỉ ra qua màng Pheromone khi Tension tăng | `metabolism:253` / `citta_formula_stress_excretion` |
| **Tĩnh mạch bài tiết (Veins)** | `excretion` → Reserve dư bài tiết ra Trail (mùi thức ăn) | `metabolism:247` / `citta_formula_excretion_pheromone` |
| **Huyết áp (Blood Pressure)** | `Tension` (VOID_OFFSET_TENSION) → Áp suất tổng thể | Toàn bộ metabolism |
| **Hoóc-môn Cortisol** | `scar_stress` → Sẹo Hóa Thạch bơm Tension nền mãn tính | `metabolism:213` / `citta_formula_hridaya_static` |

### §6.2 Kịch Bản Vỡ Động Mạch Chủ (Aortic Dissection Cascade)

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

### §6.3 Điểm Neo Khoa Học (Scientific Anchors)

Hệ mạch máu ngầm của Citta ánh xạ trực tiếp vào 5 Định luật Huyết động học kinh điển:

| Định luật | Tác giả / Năm | Ánh xạ trong Citta |
|---|---|---|
| **Windkessel Model** | Otto Frank (1899) | Mô hình tuần hoàn 2 ngăn: Reserve = Buồng đàn hồi chứa máu, Tension = Áp suất kháng ngoại vi. Dòng chảy `ojas_feed` là nhịp bơm (Systole), `effective_starve` là sức cản (Diastole). |
| **Murray's Law** | Cecil Murray (1926) | *Chi phí vận chuyển máu ∝ bán_kính³.* Trong Citta: `size_tax = cur_radius >> SIZE_METABOLIC_SHIFT`. Tế bào to hơn → chi phí bơm máu tăng phi tuyến. |
| **Starling Equation** | Ernest Starling (1896) | *Áp suất thủy tĩnh vs áp suất thẩm thấu qua mao mạch.* Trong Citta: `stress_scent` rỉ qua Pheromone Map khi Tension (áp suất thủy tĩnh) vượt quá sức cản bề mặt (`>> shift` = áp suất thẩm thấu). Bỏ Threshold = gradient thẩm thấu tự nhiên. |
| **Poiseuille's Law** | Jean Poiseuille (1838) | *Lưu lượng ∝ bán_kính⁴ / chiều_dài.* Trong Citta: `claustro_tax` — tế bào bị chèn ép (bán kính giảm) → lưu lượng giảm → Tension tăng. |
| **Laplace's Law** | Pierre-Simon Laplace | *Ứng suất thành mạch = (Áp suất × Bán kính) / Độ dày.* Trong Citta: Tế bào to (`cur_radius` lớn) + Tension cao = **VỠ MẠCH** (Apoptosis). Chứng minh: `OBESITY_THRESHOLD` là THỪA — Định luật Laplace tự giết mọi tế bào "to mà yếu" thông qua tích `radius × tension`. |

### §6.4 Hệ Quả Cho Wave 3

Phát hiện Mạch Máu Ngầm lật đổ **Axiom 4 (Bảo Toàn Cổng)** ở §5:
- `OBESITY_THRESHOLD` không còn là "Cổng Sinh Tử" cần bảo vệ. Nó là một **Lồng Nhân Tạo** giả danh an toàn.
- Định luật Laplace (`Stress = Pressure × Radius`) đã tự động giết mọi tế bào béo phì + căng thẳng mà không cần lệnh `if (reserve > 239)`.
- Wave 3 sẽ thay thế `OBESITY_THRESHOLD` bằng **Obesity Stress** liên tục: `hridaya_static(reserve)` bơm Tension theo gradient, và `STRESS_EXCRETION_THRESHOLD` bằng mao mạch thẩm thấu liên tục.

