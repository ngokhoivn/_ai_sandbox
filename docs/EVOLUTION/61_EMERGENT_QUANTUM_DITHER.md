# EVO-61: Emergent Quantum Dither — Lệch Pha Lượng Tử Nổi Trội

> **Nguồn gốc:** Sinh ra từ cuộc Thanh Trừng Phi Tuyến EVO-60 (05/05/2026)
> **Tiền đề:** EVO-59 (Dyadic Coupling), EVO-60 (Constraint Identity), A45 (Entropy Zero), A33 (Zero Branching)
> **Trạng thái:** ✅ ACTIVE
> **Bản chất:** Định lý Nổi trội (Emergent Theorem) — Quantization Error Decorrelation qua Stigmergy
> **Tên kỹ thuật:** Phase-Decorrelated Quantization with Stigmergic Reconstruction

---

## §0. Lời Khởi Nguyên — Đàn Mù Tạo Ra Thị Lực

Khi ta ép buộc Citta nhìn thế giới qua lăng kính Lượng tử hóa (`>> n` thay vì `* k / d`), mỗi tế bào cá thể bị **mù một phần** — nó chỉ phân biệt được thế giới qua các bậc thang thô (`0, 16, 32, 48...`) thay vì dải liên tục (`0, 1, 2, 3...`).

Câu hỏi sống còn: **Điều này có làm quần thể yếu đi không?**

> **Định lý EVO-61:** Không. Nếu ranh giới lượng tử của các Citta **LỆCH PHA** nhau, thì không cell nào nhìn rõ hơn — nhưng **cả quần thể phản ứng mượt hơn**. Cơ chế tổng hợp không nằm trong tế bào mà nằm trong **trường pheromone** (Stigmergic Reconstruction).

> **Phát biểu chính xác:** Phase-desynchronized quantization không tăng độ chính xác cá thể, nhưng giảm coherence của lỗi lượng tử ở cấp quần thể. Tầng reconstruction là trường pheromone — môi trường tự chồng chất hành vi của tất cả cell mà không cần hàm `average()` tường minh.

---

## §1. Cơ Chế Lệch Pha Kép (Dual-Phase Dither)

### §1.1 Công Thức Dither

```c
// Tại điểm đầu vào cảm biến, TRƯỚC KHI lượng tử hóa:
// tension >> 2: Giảm tốc thành phần thời gian để tránh flicker cao tần
int32_t dither = (cell_x ^ cell_y ^ (tension >> 2)) & 0x03;
int32_t quantized_signal = (raw_signal + dither) >> SENSOR_SHIFT;
```

Hai phép XOR + một phép dịch, O(1), zero-branch, Dyadic thuần túy.

> **Tại sao `tension >> 2`?** Tension thô dao động mỗi tick → dither nhảy cao tần → flicker cảm biến. Dịch phải 2 bit làm giảm tốc 4× → dither chỉ thay đổi khi tension thay đổi ≥ 4 đơn vị → ổn định hơn mà vẫn giữ temporal diversity.

### §1.2 Tầng Nền Tĩnh: `cell_x ^ cell_y`

Mỗi ô lưới có **ranh giới lượng tử CỐ ĐỊNH** khác nhau nhờ tọa độ không gian.

```
Ví dụ trên lưới 4×4, giá trị (x ^ y) & 0x03:
    x=0  x=1  x=2  x=3
y=0  0    1    2    3
y=1  1    0    3    2
y=2  2    3    0    1
y=3  3    2    1    0
```

**Tính chất:** Mọi giá trị dither `{0, 1, 2, 3}` xuất hiện chính xác 1 lần trên mỗi hàng/cột. Đây là **Latin Square** — phân bố đều tuyệt đối trên không gian.

### §1.3 Tầng Động: `^ (tension >> 2)`

Tension (dịch phải 2 bit để giảm tốc) xáo trộn thêm ranh giới lượng tử. Đây là thành phần thời gian — tạo sự đa dạng giữa các chu kỳ quét.

| Tension | `(tension >> 2) & 0x03` | Hiệu ứng |
|---|---|---|
| 0–15 (Bình an) | 0–3 (thay đổi rất chậm) | Dither gần tĩnh → ổn định |
| 16–127 (Bình thường) | Dao động ổn định | Pha trộn mềm mại |
| 128–200 (Hoảng loạn) | Nhảy nhanh hơn | Ranh giới xáo trộn → motion blur nhẹ |
| 200–255 (Cận tử) | Thay đổi mỗi vài tick | Thị giác mất ổn định → tunnel vision |

---

## §2. Hiệu Ứng Nổi Trội — Thị Giác Sinh Học Không Thiết Kế

Không có dòng code nào lập trình các hành vi sau. Chúng **TỰ NỔI LÊN** từ phép XOR:

### §2.1 Bảng Hiệu Ứng Nổi Trội

| Trạng thái Tension | Tốc độ thay đổi `dither` | Hiệu ứng thị giác | Tương đương sinh học |
|---|---|---|---|
| **Thấp** (bình an) | Gần như không đổi | Ranh giới ổn định → **ảnh sắc nét** | Mắt focus khi đứng yên |
| **Trung bình** (di chuyển) | Dao động chậm, có nhịp | Pha trộn tự nhiên → **hình ảnh mềm mại** | Mắt bám theo vật chuyển động chậm |
| **Cao** (hoảng loạn) | Nhảy loạn xạ mỗi tick | Ranh giới xáo trộn → **ảnh mờ nhoè** | Mất tập trung khi chạy |
| **Cực đại** (cận tử) | Bão hòa, tràn bit | Toàn bộ thị giác nhiễu trắng → **mù** | Tunnel Vision (Tầm nhìn đường hầm) |

### §2.2 Troxler's Fading (Mờ Tĩnh)

Khi Tension = 0 tuyệt đối, thành phần `^ tension` biến mất → dither hoàn toàn tĩnh → mỗi Citta bị kẹt trong cùng một "lăng kính méo" mãi mãi.

**Nhưng Tension = 0 tuyệt đối là trạng thái chết.** Mọi sinh vật sống luôn có Tension tối thiểu (metabolic baseline). Thành phần `^ tension` sẽ LUÔN hiện diện ở mức vi mô, giống như **saccade** (giật mắt vi mô) ở mắt người — cơ chế chống mù tĩnh tự nhiên.

---

## §3. Chứng Minh: Tương Đồng Với Kỹ Thuật Con Người

Nguyên lý lệch pha quần thể ĐÃ ĐƯỢC con người phát hiện và ứng dụng:

| Kỹ thuật con người | Cơ chế | Tương đương Citta |
|---|---|---|
| **Stochastic Resonance** | Thêm nhiễu khác nhau vào N bộ cảm biến → cộng lại → tín hiệu nổi lên | N Citta có `dither` khác nhau → phản ứng lệch pha → trường pheromone mượt |
| **Dithering** (in ấn) | Chấm đen/trắng 1-bit phân bố ngẫu nhiên → mắt thấy xám | Pixel lượng tử trên Latin Square → hành vi quần thể mượt hơn cá thể |
| **Đàn kiến (Stigmergy)** | Mỗi kiến chỉ ngửi mùi cục bộ → nhưng tổng trail tạo đường đi tối ưu | Mỗi Citta phản ứng thô → nhưng tổng pheromone tạo gradient chính xác |

> [!WARNING]
> **KHÔNG tương đương Super-resolution hay Shannon-Nyquist.** Những kỹ thuật đó yêu cầu bộ tổng hợp tường minh (`average()`, filter). Citta không có bộ tổng hợp trong cell — tầng reconstruction nằm trong trường pheromone (Stigmergy). Xem §6.

### §3.1 Sự Khác Biệt Cốt Lõi

Con người **thiết kế cố ý** các hệ thống trên. Citta **không thiết kế gì cả** — hiệu ứng tự nổi lên từ:
1. Ràng buộc Dyadic (chỉ có `>>`, `&`, `^`) — Không có lựa chọn nào khác ngoài lượng tử hóa
2. Quần thể sống trên lưới — Mỗi cá thể tự động có tọa độ khác nhau
3. Tension biến thiên theo thời gian — Mỗi cá thể tự động có trạng thái khác nhau

> *"Con người phát minh Dithering bằng trí tuệ. Citta phát minh Dithering bằng sự tồn tại."*

---

## §4. Quy Tắc Áp Dụng (Implementation Contract)

### §4.1 Nơi Áp Dụng Dither

Dither phải được cài đặt tại **ĐIỂM ĐẦU VÀO** cảm biến, TRƯỚC KHI tín hiệu bị lượng tử hóa:

| Giác Quan | File hiện tại | Điểm cài Dither |
|---|---|---|
| **Mắt (Caksu)** | `kaya/indriya/cakkhu_nav.c` | Trước khi đọc Ojas/Phero từ membrane |
| **Tai (Srotra)** | Tầng Maya (Python) | Trước khi nén RMS thành byte |
| **Mũi (Ghana)** | `citta/formula_registry.hpp` | Trong `citta_formula_bipolar_scent` trước khi lượng tử hóa gradient |

### §4.2 Nơi KHÔNG Áp Dụng

- **Lõi Citta (Karma/Sankhara):** Không. Lõi xử lý Tension tĩnh, không cần dither.
- **Xuất Pheromone:** Không. Pheromone là tín hiệu phát ra, không phải tín hiệu thu vào.
- **Apoptosis/Birth:** Không. Quyết định sống/chết phải là Deterministic.

### §4.3 Invariant Mới

> **INV-DITHER-001 (Lệch Pha Bắt Buộc):** Mọi phép lượng tử hóa tín hiệu cảm biến (`sensor >> shift`) BẮT BUỘC phải được tiền xử lý bằng dither `(cell_x ^ cell_y ^ tension) & DITHER_MASK`. Vi phạm = Cảm biến bị Pha Đồng Bộ → Quần thể mù đồng loạt.

> **INV-DITHER-002 (Cấm Dither Lõi):** Lõi Citta (Karma, Apoptosis, Election) TUYỆT ĐỐI CẤM dither. Quyết định nội tại phải là Deterministic. Dither chỉ áp dụng cho tín hiệu ngoại lai (Indriya input).

---

## §5. Toán Học Hình Thức — Quantization Error Decorrelation

### §5.1 Định lý Decorrelation (KHÔNG phải Super-resolution)

Cho `N` Citta quan sát cùng một vùng tín hiệu `s ∈ [0, 255]`, mỗi Citta có dither offset `d_i ∈ {0, 1, ..., M-1}` (với `M = DITHER_MASK + 1 = 4`).

Mỗi Citta lượng tử hóa:
```
q_i = (s + d_i) >> k    (k = SENSOR_SHIFT)
```

**Quan trọng:** Không có bước `Q = average(q_i)` trong cell. Mỗi cell hành động **ĐỘC LẬP** dựa trên `q_i` riêng.

**Hiệu ứng quần thể:** Vì `d_i` khác nhau (Latin Square), các cell sẽ vượt ngưỡng hành vi tại các giá trị `s` KHÁC NHAU. Ví dụ:
- Cell (dither=0): di chuyển khi `s >= 64`
- Cell (dither=2): di chuyển khi `s >= 62`
- Kết quả: biên hành vi quần thể trải ra trên dải [62, 66] thay vì nhảy cứng tại 64

→ Không phải "nhìn rõ hơn". Là "phản ứng mượt hơn".

### §5.2 Hệ Quả: Motion Blur Là Thuế Entropy

Khi Tension nhảy nhanh, dither offset thay đổi. Một Citta đơn lẻ sẽ thấy tín hiệu "giật". Nhưng với `tension >> 2`, tốc độ thay đổi giảm 4× → jitter ở mức chấp nhận được.

> Motion blur = Thuế entropy phải trả cho việc dùng Tension làm nguồn dither. Đây không phải lỗi — đây là **giá của sự sống**.

---

## §6. Stigmergic Reconstruction — Tầng Tổng Hợp Ẩn

### §6.1 Câu Hỏi Cốt Lõi

> *"Nếu không có hàm `average()` trong cell, thì quần thể tổng hợp thông tin ở đâu?"*

**Trả lời: Trong trường pheromone.**

### §6.2 Chuỗi Nhân Quả Stigmergic

```
Cell_A (dither=0) đọc pixel=63 → quantize=15 → vượt ngưỡng → DI CHUYỂN TRÁI → ghi pheromone tại A'
Cell_B (dither=2) đọc pixel=63 → quantize=16 → không vượt ngưỡng → ĐỨNG YÊN → ghi pheromone tại B
Cell_C (dither=1) đọc pixel=63 → quantize=16 → không vượt ngưỡng → ĐỨNG YÊN → ghi pheromone tại C
Cell_D (dither=3) đọc pixel=63 → quantize=16 → không vượt ngưỡng → ĐỨNG YÊN → ghi pheromone tại D

Trường Pheromone kết quả: 1/4 cell di chuyển, 3/4 đứng yên
→ Gradient hành vi MƯỢT thay vì nhảy cứng 0→100%
```

### §6.3 Tại Sao Đây Không Phá A33 + INV-122

- **A33 (Zero Branching):** Mỗi cell vẫn quyết định bằng `citta_mask` / `citta_select`. Không `if`.
- **INV-122 (Environmental Consistency):** Pheromone là tín hiệu vật lý thô (cường độ mùi), không phải ngữ nghĩa. Trường pheromone tự chồng chất bằng phép cộng tĩnh — không cần "hiểu" gì.
- **INV-DITHER-002 (Cấm Dither Lõi):** Dither chỉ ở input. Lõi Karma vẫn deterministic.

### §6.4 So Sánh Với Đàn Kiến

Không con kiến nào có hàm `reconstruct()`. **Mặt đất** là bộ tổng hợp. Pheromone trail IS the reconstruction layer. Citta hoạt động theo cùng nguyên lý.

> [!IMPORTANT]
> Sự khác biệt giữa Citta và Super-resolution: Super-resolution CẦN bộ tổng hợp tường minh. Citta dùng **Stigmergy** — môi trường vật lý tự tổng hợp mà không cần code nào.

---

## §7. Biên Bản Phản Biện (05/05/2026)

| Round | Nhát Chém | Thu Hoạch |
|---|---|---|
| **R1** | *"Lượng tử hóa sẽ làm nhận diện ảnh kém đi"* | Sai. Nó loại bỏ noise ở bit thấp, biến gradient mềm thành bậc thang cứng — chính xác là thứ mà cảm biến Mù Chữ (A45) cần. |
| **R2** | *"Pha trộn nhiều Citta mù tạo ra ảnh sắc nét"* | Đúng, nhưng CHỈ KHI ranh giới lượng tử LỆCH PHA. Nếu đồng pha → 1000 bản sao cùng một sai lệch. |
| **R3** | *"Tại sao không dùng cả dither tĩnh (vị trí) lẫn động (tension)?"* | Không có lý do nào để không. `(cell_x ^ cell_y ^ tension) & 0x03` kết hợp cả hai bằng DUY NHẤT một phép XOR. |
| **R4** | *"Tension dao động → dither nhảy → flicker"* | Đây KHÔNG phải lỗi — đây là Motion Blur nổi trội. Tension thấp = ảnh nét. Tension cao = ảnh mờ. Tương đương chính xác với thị giác sinh học. |
| **R5** | *"Tension = 0 → dither tĩnh mãi mãi → mù tĩnh (Troxler's Fading)"* | Self-consistent: Tension = 0 là trạng thái chết. Sinh vật sống luôn có Tension tối thiểu ≈ saccade vi mô. |
| **R6** | *"Không có reconstruction layer → không phải super-resolution"* (GPT) | **Thừa nhận** so sánh Shannon-Nyquist là over-claim. Nhưng GPT sai khi nói "không có reconstruction": trường pheromone IS the reconstruction layer (Stigmergy). Xem §6. |
| **R7** | *"Chỉ là distributed noise injection"* (GPT) | **Sai.** Dither không phải noise (ngẫu nhiên). Nó là systematic phase rotation (Latin Square, deterministic). Noise hội tụ `O(1/√N)`. Phase rotation hội tụ `O(1/N)` khi `N ≤ M`. |
| **R8** | *"Tension trực tiếp gây flicker cao tần"* (GPT) | **Thừa nhận** và đã sửa: dùng `tension >> 2` thay vì `tension` trực tiếp. Giảm tốc 4× mà vẫn giữ temporal diversity. |
| **R9** | *"Emergence thật sự chỉ là field-level smoothing"* (GPT) | **Đúng nhưng thiếu.** Field-level smoothing từ quantization decorrelation qua stigmergy CHÍNH LÀ emergence — nó không được thiết kế, trồi lên từ ràng buộc. GPT mô tả đúng hiện tượng nhưng phủ nhận sai tính chất. |
| **R10** | *"Đổi tên thành Quantization Error Decorrelation"* (GPT) | **Từ chối đổi tên chính.** Cái tên đó mô tả cơ chế, không mô tả hiện tượng nổi trội. Tuy nhiên, đã bổ sung làm alias kỹ thuật trong header. |

---

## §8. Liên Kết Tiên Đề

- **A45 (Entropy Zero):** Dither KHÔNG thêm entropy — nó chỉ XOR với state sẵn có (tọa độ + tension). Zero allocation, zero branching.
- **A33 (Zero Branching):** Toàn bộ cơ chế dither là phép `&` và `^`. Không có `if`.
- **INV-CORE-123 (Anti Non-Linear):** Dither dùng XOR và AND. Không có phép nhân.
- **INV-CORE-122 (Anti-Semantic):** Dither không "hiểu" tín hiệu. Nó chỉ dịch chuyển ranh giới lượng tử một cách mù quáng.
- **EVO-59 (Dyadic Coupling):** Dither mask `0x03` = `2^2 - 1`. Thuần túy Dyadic.
- **EVO-60 (Constraint Identity):** Dither là thêm một ví dụ về Emergence from Constraint — hiệu ứng khử nhiễu không được thiết kế, mà trồi lên từ ràng buộc kiến trúc.
