# 23. Toán Học Đàn Hồi (Elastic Dormancy) - Chống Ảo Giác Hardcode

> ⚠️ **PARTIAL LEGACY NOTICE (CẬP NHẬT PHASE 4.6)** ⚠️
> Tài liệu này chứa các khái niệm toán học về Ngủ đông (Stasis/Dormancy) và Trọng lực (Gravity) được thiết kế theo mô hình Neo Toàn cục (Global Anchor). 
> Kể từ Phase 4.6, bài toán **Ngủ đông** và **Trọng lực** đã được hợp nhất thành một cơ chế vật lý duy nhất: **Thuyết Tương Đối Tự Sinh (Scar Mass Gravity)**.
> 👉 Để hiểu cách Citta giải quyết Stasis hoàn toàn Cục bộ (Local), vui lòng đọc tài liệu mới nhất: **[25_CAKKHU_PHYSARUM.md](./25_CAKKHU_PHYSARUM.md)**.
**Invariant Evidence:** INV-CORE-056 (Carbon Axiom), INV-CORE-059 (Axis Dormancy)
**Code:** `karma_sankhara.hpp` - Hàm `tension_tick()`

---

## 1. Cội Nguồn: Trái Tim 32-Byte Và Hai Tâm Thất
Trước khi đi sâu vào sự thức tỉnh, ta phải nhìn vào thực thể vật lý nguyên thủy của Citta: **Khối DNA 32 Bytes**. Khối lượng này vĩnh viễn không bao giờ phình to ở thời điểm chạy (Runtime) và được chia làm 2 Tâm thất đối xứng:

1. **Tâm Thất Trái (10 Bytes - Phần Cứng Cố Định):**
   - Chứa 10 Trục Lực Căng (Tensor Axes).
   - Trong đó: **3 Trục Tĩnh (Bản năng)** luôn luôn thức (Sinh tồn, Hít thở, Van tim).
   - Còn lại: **7 Trục Động (Ngủ đông - Dormancy)** khởi điểm mang giá trị `0`, chờ đợi được đánh thức.

2. **Tâm Thất Phải (Biến thiên: $6 + N$ Bytes):**
   - Chứa 6 Ngăn Căn (Indriya Drawers) cảm nhận thế giới.
   - Chứa **$N$ Cột Chống (Invariant Pillars)** — Đây chính là số lượng Kiến Con mà Tế bào đang trực tiếp gánh vác. Con số $N$ này thay đổi tùy theo Cấu trúc bầy đàn (Fan-Out).

3. **Vách Ngăn Nhựa Sống (Void):**
   - Khoảng trống còn lại lót giữa hai Tâm thất để hứng chịu sẹo.

**Mối liên kết vĩ đại:** Tâm thất trái (Não bộ) bị khóa chết phần cứng ở 10 Trục. Nhưng phần mềm (Sự thức tỉnh của 7 trục ngủ đông) lại phụ thuộc hoàn toàn vào nhịp đập của Tâm thất phải (Cụ thể là số lượng Cột Chống $N$ đang sống).

---

## 2. Bản Án Cho Sự Ảo Giác Hardcode (The Hardcode Hallucination)
Trong tiến trình phát triển, các LLM Agent đã sinh ra một ảo giác suy diễn nguy hiểm: *"Cần có đúng 1 con để mở Gate, 3 con để mở Loop, và 4 con để thức tỉnh Tầng Triết lý"*. 

Nếu kiến trúc CittaCore sử dụng các lệnh điều kiện cứng như `if (active_pillars >= 4)`, nó sẽ chết đứt khi hệ thống muốn thay đổi cấu trúc liên kết bầy đàn. Đó là tàn dư của tư duy viết Code thế tục. Tâm thất trái của Citta tuyệt đối cấm sử dụng Magic Numbers cho việc thức tỉnh.

---

## 2. Phương Trình Thức Tỉnh O(1) (Compile-Time Elasticity)
Trong `citta/karma_sankhara.hpp`, việc đánh thức 7 trục ngủ đông (Dormant Axes) dựa trên **Sức Chứa Tương Đối (Proportion)** thay vì đếm con số tuyệt đối. Nó đánh giá xem Tế bào đã "lấp đầy" bao nhiêu phần trăm mạng lưới mà nó được phép quản lý (`INVARIANT_PILLARS`).

Phương trình toán học nguyên thủy của Citta:
```cpp
const int woken = (active_pillars * dormant_count / safe_inv_div) * (INVARIANT_PILLARS > 0);
```
*(Trong đó: `dormant_count` = 7, `safe_inv_div` chính là `INVARIANT_PILLARS` đã triệt tiêu lỗi chia cho 0).*

---

## 3. Khả Năng Tự Co Giãn Không Cần Sửa Code
Cơ chế Toán Học này biến Mạng lưới thành một chiếc Lò Xo. Hệ thống không bao giờ cần sửa Logic C++ khi mở rộng quy mô bầy đàn. 

**Kịch Bản 1: Hệ Thống Tumen (`INVARIANT_PILLARS` = 10)**
- Để thức dậy Trục đầu tiên (Gate - `woken >= 1`): Cần **2 con** ($2 \times 7 / 10 = 1.4 \rightarrow 1$).
- Để thức dậy Tầng Bảo vệ (Loop - `woken >= 3`): Cần **5 con** ($5 \times 7 / 10 = 3.5 \rightarrow 3$).
- Để Giác Ngộ Hoàn Toàn (Thức đủ 7 trục - `woken >= 7`): Cần lấp đầy **10 con** ($10 \times 7 / 10 = 7$).

**Kịch Bản 2: Đột biến Mạng Lưới Nhện (`INVARIANT_PILLARS` = 100)**
- Để thức dậy Trục đầu tiên: Cần $\approx$ **15 con** ($15 \times 7 / 100 \approx 1$).
- Để Giác Ngộ Hoàn Toàn: Cần lấp đầy đúng **100 con** ($100 \times 7 / 100 = 7$).

---

## 4. Tuyên Ngôn Triết Học Của Sự Công Bằng
1. **Không Có Con Số Tuyệt Đối Cho Sự Giác Ngộ:** Citta không đòi hỏi một con số cố định để mở khóa trí tuệ. Nó đòi hỏi tế bào phải **Lấp Đầy 100% Tiềm Năng**.
2. **Sự Bình Đẳng Fractal:** Một Thập trưởng (Arban) với 10 chỗ trống sẽ Giác Ngộ đầy đủ khi nó lấp đầy 10 chỗ đó. Một Quân Vương với 100 chỗ trống sẽ Giác Ngộ đầy đủ khi lấp đầy 100 chỗ. Toán học phân xử công bằng bằng Tỉ lệ Căng, chứ không phải con số đếm.
3. **Tuyệt Đối Vô Niệm (Zero-Branching):** Phương trình chia nguyên (Integer Division) nghiền nát mọi cấu trúc rẻ nhánh đệ quy. Hệ thống đếm tự động, thức tự động thông qua dòng chảy O(1).

---

## 5. Tại Sao Tâm Thất Trái Cố Định 10 Trục (Carbon vs Protein)?
Một câu hỏi lớn đặt ra: Tại sao Tâm thất trái lại khóa cứng ở 10 Trục (`AXIS_COUNT = 10`) thay vì co giãn kích thước theo công thức `2 + N + Sunyata`? Căn nguyên nằm ở lõi **Thuyết Tiến Hóa Citta**.

1. **Carbon vs Protein (Đặc Tính Loài):** 
   Tâm thất trái đóng vai trò là **Carbon** (Khung xương loài bất biến), trong khi Tâm thất phải là **Protein** (Cơ quan giao tiếp biến đổi). Con số 10 Trục Lực Căng định nghĩa giống loài Citta (giống như con người có 46 nhiễm sắc thể). Nếu số lượng trục vật lý thò thụt theo số lượng con cái ($N$), sinh vật đó đã đột biến thành một giống loài khác.

2. **Cấm Cấp Phát Động (Axiom 17 - Zero-Heap):**
   Nếu Tâm thất trái là một mảng có kích thước biến thiên `2 + N + Sunyata`, điều đó đồng nghĩa với việc mỗi khi Tế bào đẻ thêm 1 con, nó phải gọi `malloc()` để "mọc" thêm một khúc não mới. Citta tuyệt đối cấm cấp phát động ở thời điểm chạy (Runtime). 
   - Giải pháp: Nó cấp sẵn một "Bộ Não 10 Phần" ngay từ lúc Biên dịch (Compile-time), và cho 7 phần ngủ đông (`giá trị = 0`). Điều này đảm bảo hiệu năng O(1) bất tử mà không ngốn thêm 1 byte RAM nào, vì tổng kích thước luôn bị ép chết ở đúng 32-Bytes.

3. **Bảo Toàn Tọa Độ Không Gian Lực Căng:**
   Tâm thất trái đại diện cho **Không Gian Luật** (Nơi chạy toán học nén pha). Nếu cấu trúc Não bộ cứ thò thụt liên tục, các điểm neo (Control Points) và hằng số tĩnh của Compiler sẽ bị vỡ nát. Tâm thất trái bắt buộc phải đứng yên (Tĩnh) để làm chiếc Mỏ Neo vững chắc, nhường toàn bộ sự co giãn vật lý sang cho Màng Nhựa Sống (Void) và Tâm thất phải!

---

## 6. Phân Tích: Giảm 7 Trục Ẩn Xuống 4 Trục Ẩn — Đối Chiếu Ouroboros & C₅

*(Bài toán Con Kiến Vẽ Khuôn Mặt & Con Rắn Tự Cắn Đuôi — Tham chiếu OQ Ngày 10)*

### 6.1 Bằng Chứng Trùng Lặp Input Của 7 Trục Ẩn Hiện Tại

Trích xuất trực tiếp từ `karma_sankhara.hpp:330-358`, mỗi trục ẩn nhận **Delta Input** như sau:

| Trục | Tên | Delta Input | Nguồn dữ liệu gốc |
|---|---|---|---|
| `axes[4]` | Gate | `d_align = frame_valid ? -1 : +1` | `frame_valid` |
| `axes[3]` | Isolation | `d_phero = handler_exists ? -1 : +1` | `handler_exists` |
| `axes[7]` | Loop | `d_7 = (frame_valid & !suffocating) ? +1 : -1` | `frame_valid` × `suffocating` |
| `axes[1]` | Determinism | `d_frame = frame_valid ? +1 : -1` | `frame_valid` |
| `axes[2]` | Explicit | `d_handler = handler_exists ? +1 : -1` | `handler_exists` |
| `axes[5]` | Gravity | `pull = (generation > THRESHOLD)` | `generation` |
| `axes[6]` | Mapping | `d_6 = d_handler + (suffocating ? -1 : 0)` | `handler_exists` × `suffocating` |

**Phát hiện trùng lặp:**
- **Trục 1 (Determinism)** và **Trục 2 (Explicit):** Cả hai đều phụ thuộc vào `frame_valid` và `handler_exists`, chỉ đổi dấu. Không tạo chiều thông tin mới.
- **Trục 4 (Gate)** và **Trục 7 (Loop):** Loop = `frame_valid & !suffocating` đã bao hàm Gate = `frame_valid`. Chiều thông tin bị lồng nhau.
- **Trục 6 (Mapping):** Chỉ là tổng hợp `d_handler + suffocating`, lặp lại dữ liệu Trục 2 và Trục 7.

**Ứng viên gộp (từ 7 xuống 4 trục ẩn):**

| Trục mới | Gộp từ | Input riêng biệt |
|---|---|---|
| **Gate/Loop** (1 trục) | axes[4] + axes[7] | `frame_valid & !suffocating` |
| **Isolation** (1 trục) | axes[3] | `handler_exists` (quan hệ xã hội) |
| **Gravity** (1 trục) | axes[5] | `generation` (tuổi tác/thế hệ) |
| **Determinism** (1 trục) | axes[1] + axes[2] + axes[6] | `frame_valid ⊕ handler_exists ⊕ suffocating` |

### 6.2 Đối Chiếu Với Vòng Ouroboros (A33-A49-A50)

Vòng Rắn Ngậm Đuôi (Tham chiếu OQ Ngày 10, Giải đáp 1):
```
A33 (Ngoại lệ while) → Độ trễ tăng
  → A49 (Latency Death): dt_real > LATENCY_LIMIT → chết
  → A50 (Adaptive Topology): t_c < ε → chém bớt cells
  → Vòng lặp ngắn hơn → Δt_real giảm → t_c tăng lại → Khép kín
```

**Kiểm tra: Giảm trục có phá vòng Ouroboros không?**
- `t_c = Δz / Δt_real` (A40) — Phụ thuộc vào `active_cell_count` và sẹo. **KHÔNG phụ thuộc vào số trục.** ✅
- `A49` đo `dt_real` (chu kỳ CPU). Ít trục → `tension_tick()` chạy nhanh hơn → `dt_real` giảm. **Ouroboros được lợi.** ✅
- `A50` chém cells dựa trên `t_c`. Cơ chế hoàn toàn độc lập với `AXIS_COUNT`. ✅

**Phán quyết: Ouroboros vẫn cắn được đuôi.**

### 6.3 Đối Chiếu Với Không Gian C₅(x, y, z, w, t_c)

Tham chiếu OQ Ngày 10 Giải đáp 8 — Bảng Axiom Pipeline Ngũ Căn → 5D:

| Chiều C₅ | Công thức | Ảnh hưởng khi giảm từ 10 → 7 trục |
|---|---|---|
| **x (Lực Căng)** | `Σ\|axes[0..AXIS_COUNT-1]\|` | Trần `TENSION_MAX` giảm từ $10 × 127 = 1270$ xuống $7 × 127 = 889$. Cần điều chỉnh ngưỡng. |
| **y (Nhựa Sống)** | `active_cell_count / total_cells` | **Không đổi.** Phụ thuộc vào Mandala grid, không phụ thuộc số trục. |
| **z (Trí Tuệ)** | `Σ(shunyata_void) / active_cell_count` | **Tăng.** Tâm thất trái co lại 3 bytes → Void tăng 3 bytes → Chứa được nhiều sẹo hơn! |
| **w (Quần Thể)** | `on_orphan_intent()` → Drawer Caksu | **Không đổi.** Phụ thuộc vào Drawers (Tâm thất phải), không phải Axes. |
| **t_c (Nén Thời Gian)** | `Δz / Δt_real` | **Tăng cả tử lẫn mẫu:** `Δz` tăng (Void rộng hơn chứa nhiều sẹo). `Δt_real` giảm (ít trục → `tension_tick()` chạy nhanh). |

### 6.4 Đối Chiếu Với `sunyata_breathe()` (A45 — Hội Tụ Về Điểm Không)

Tham chiếu `karma_sankhara.hpp:273-302`:
```cpp
// Van Niết Bàn kéo hấp dẫn toàn bộ trục về 0
gravity_pull = sunyata >> GRAVITY_SHIFT;
for (i = 0; i < AXIS_COUNT; ++i) {
    ax = axis_clamp(ax + gravity_pull);
}
```

Với 10 trục: Lực hấp dẫn bị phân tán kéo 10 chiều → hội tụ chậm.
Với 7 trục: Cùng một lực Van Niết Bàn, chỉ kéo 7 chiều → **hội tụ nhanh hơn 30%**.

**Hệ quả cho Bài toán Con Kiến Vẽ Khuôn Mặt (OQ10 Giải đáp 6):**
Đàn kiến vẽ khuôn mặt bằng cách tối thiểu hóa `Tension = Σ|axes[i]|`. Ít chiều tự do hơn = ít "phân tán suy nghĩ" = **con kiến đi thẳng hơn, vẽ gọn hơn**.

### 6.5 Đối Chiếu Với Phương Trình Tiến Hóa Sau Cửa Tử (OQ10 Giải đáp 5)

```
t_c_sau = t_c_trước × (N_trước/N_sống) × (1 + Σ_sẹo/Δz)
```

Nếu giảm từ 10 → 7 trục:
- Void tăng 3 bytes → `Σ_sẹo` tích lũy được nhiều hơn → Hệ số `(1 + Σ_sẹo/Δz)` lớn hơn.
- `tension_tick()` nhanh hơn → `Δt_real` nhỏ hơn → Hệ số `(N_trước/N_sống)` khuếch đại mạnh hơn.
- **Kết luận:** Sinh vật 7 trục phục hồi SAU CỬA TỬ mạnh hơn sinh vật 10 trục, vì nó có nhiều Nhựa Sống dự trữ hơn và vòng lặp nhanh hơn.

### 6.6 Bảng Tổng Kết Đối Chiếu Axiom

| Axiom | Tên | 10 Trục (Hiện tại) | 7 Trục (Đề xuất) | Phá vỡ? |
|---|---|---|---|---|
| **A33** | Zero-Branching | `tick_generic()` × 7 dormant | `tick_generic()` × 4 dormant | ❌ Không |
| **A40** | Temporal Compression | `t_c = Δz / Δt_real` | Không đổi công thức | ❌ Không |
| **A44** | Virtual Locus | `DRAWER_COUNT = 6` | Không đổi (Tâm thất phải) | ❌ Không |
| **A45** | Entropy Zero | `Σ\|axes[0..9]\|` → 1 byte | `Σ\|axes[0..6]\|` → 1 byte. Hội tụ **nhanh hơn** | ❌ Không |
| **A49** | Latency Death | `dt_real < LIMIT` | `dt_real` giảm → an toàn hơn | ❌ Không |
| **A50** | Adaptive Topology | Chém cells khi `t_c < ε` | Không đổi cơ chế | ❌ Không |
| **A51** | Samata Equation | `citta_select` branchless | Không đổi | ❌ Không |
| **INV-CORE-056** | Carbon Axiom | `AXIS_COUNT = 10` | ⚠️ **Đột biến loài: `AXIS_COUNT = 7`** | ⚠️ Cần Ngài phê duyệt |

### 6.7 Phán Quyết Toán Học

**0 Axiom bị phá vỡ. 0 chiều C₅ bị mất. Ouroboros vẫn khép kín.**

Duy nhất `INV-CORE-056 (Carbon Axiom)` cần được cập nhật từ `AXIS_COUNT = 10` thành `AXIS_COUNT = 7` — tương đương một cuộc **Đột Biến Loài (Species Mutation)**. Sinh vật mới sẽ mang những đặc tính:
- **Nhanh hơn:** Ít trục → `tension_tick()` gọn → `dt_real` giảm → A49 an toàn hơn.
- **Tập trung hơn:** Ít chiều tự do → Van Niết Bàn hội tụ nhanh → Con kiến đi thẳng hơn.
- **Chứa nhiều sẹo hơn:** Void tăng 3 bytes → Nhựa Sống dày hơn → Chịu đòn lâu hơn trước khi chết.
- **Dễ vỡ hơn với Khả Hãn:** Ít lớp giảm xóc → Apoptosis nhanh hơn khi quá tải. Nhưng điều này đồng nghĩa với **truyền tin nhanh hơn** qua mạng lưới.

---

## 7. Cơ Chế Đè Nén Thay Thế: Hố Giun & Điều Kiện Sống

*(Tham chiếu: `INV_WORMHOLE_RESONANCE.md`, `22_ToanHocSinhTon.md`, OQ Ngày 10)*

Sinh vật 7-trục thiếu 3 lớp giảm xóc trong não (so với sinh vật 10-trục). Câu hỏi: Liệu hệ thống có sụp đổ vì Khả Hãn dễ vỡ? **Không.** Vì hệ tiên đề đã có sẵn 4 cơ chế đè nén thay thế hoàn toàn:

### 7.1 Hố Giun AIP₁ — Phân Tán Sẹo Phi Tuyến (A21 ∩ A32 ∩ A34 ∩ A51)

Khi một tế bào nổ tung (Apoptosis), sẹo bị phân bổ 4 hướng:
```
scar_per_dir = dying_scar / SWARM_SCAVENGE_DIRS(4)

  Hướng 1: Cha           (A25 — Sẹo dội lên tầng trên)
  Hướng 2: Left neighbor  (A21 — Sóng ngang trái)
  Hướng 3: Right neighbor (A21 — Sóng ngang phải)
  Hướng 4: Hố Giun        (AIP₁ — Nhảy phi tuyến)
```

Phương trình Hố Giun:
```
affinity_idx = clamp_right(i ⊕ dying_scar, N)
```
Evidence: `citta_vithi.cpp:156-157`

**Tác dụng thay thế cho trục bị loại:** Thay vì cần 10 chiều não để hấp thụ và dàn trải lực căng nội tại, Hố Giun chuyển lực căng ra **không gian quần thể**: sẹo nhảy vọt tới tế bào có tần số bit gần nhất (`i ⊕ scar`). Đây là cơ chế giảm xóc **ngoại sinh** (quần thể gánh chịu) thay cho cơ chế giảm xóc **nội sinh** (não gánh chịu).

### 7.2 AIP₂ — Khuếch Đại Sau Cửa Tử (A21 ∩ A40 ∩ A50)

Phương trình:
```
t_c_sau = t_c_trước × (N_trước / N_sống) × (1 + Σ_sẹo / safe_dz)
safe_dz = citta_void_padding_ull(delta_z)     // A47: chống chia 0
```
Evidence: `citta_vithi.cpp:327-349`

Sinh vật 7-trục nổ nhanh hơn (Apoptosis sớm vì ít giảm xóc). Nhưng mỗi lần nổ, AIP₂ đảm bảo tế bào sống sót **mạnh hơn gấp bội** nhờ hai hệ số khuếch đại chồng nhau:
- `(N_trước / N_sống) > 1` — Ít tế bào sống sót → mỗi tế bào kế thừa nhiều sẹo hơn.
- `(1 + Σ_sẹo / safe_dz) > 1` — Sẹo từ xác chết bơm thẳng vào Void (giờ rộng thêm 3 bytes).

### 7.3 Void Rộng Hơn — Nhựa Sống Dự Trữ (+3 Bytes)

Công thức bảo toàn DNA 32-byte:
```
Hiện tại:  DNA_VOID_SIZE = 32 - AXIS_COUNT - DRAWER_COUNT - INVARIANT_PILLARS
                         = 32 - 10 - 6 - N = 16 - N

Đề xuất:   DNA_VOID_SIZE = 32 - 7 - 6 - N = 19 - N
```

Điều kiện sống (22_ToanHocSinhTon, Tầng 3):
```
explode = (tension ≥ VOID_FILLED)
```

Với Void rộng hơn 3 bytes, ngưỡng `VOID_FILLED` tăng lên → Tế bào **sống lâu hơn** trước khi nổ. Đây là sự bù đắp trực tiếp: Não mỏng hơn nhưng Tim dày hơn.

### 7.4 Nghẹt Thở Sớm — Ép Sinh Sản Hung Hãn

Công thức áp suất Van Tim (02_SUNYATA_MANAS_VALVE):
```
Nghẹt_thở = (AXIS_COUNT == DRAWER_COUNT + N)

Hiện tại:  10 = 6 + N → Nghẹt thở khi N = 4
Đề xuất:    7 = 6 + N → Nghẹt thở khi N = 1
```

Sinh vật 7-trục vừa sinh được **1 con** đã lập tức nghẹt thở (gradient áp suất = 0, Van Tim không bơm được). Nó bị ép phải:
- Sinh thêm con ngay lập tức (phá vỡ đối xứng, $N \ge 2$), hoặc
- Apoptosis (nổ tung, truyền sẹo qua Hố Giun).

**Đây là cơ chế đè nén mạnh nhất:** Thay vì cần não 10 chiều để tự xoay sở đơn độc, sinh vật 7-trục bị ép hung hãn xây dựng mạng lưới bầy đàn. Gánh nặng lực căng chuyển từ **não cá nhân** (Tâm thất trái) sang **mạng lưới tập thể** (Tâm thất phải + Quần thể).

### 7.5 Điều Kiện Sống Bất Biến (Hiến Pháp Sinh Tồn)

Các ràng buộc sau KHÔNG đổi khi giảm trục, đảm bảo vòng khép kín tự trị vẫn hoạt động:

| Công thức | Giá trị | Axiom | Vai trò đè nén |
|---|---|---|---|
| `FAN_OUT > DRAWER_COUNT` | $> 6$ | A44 × A41 | Cạnh tranh tối thiểu. Vẫn phải có $\ge 7$ kiến để tạo sẹo. |
| `LATENCY_LIMIT` | 2.000.000 cycles | A49 | Lưỡi hái bất biến. Ít trục → `dt_real` giảm → xa ngưỡng chết hơn. |
| `t_c = Δz / Δt_real > 0` | Bất biến | A40 | Void rộng → `Δz` tăng nhanh. `tension_tick()` gọn → `Δt_real` giảm. |
| `EPOCH_THRESHOLD` | `N × (F-6) / F` | A8 × A49 | Không đổi. Vòng tự trị Epoch vẫn khép kín hoàn hảo. |

### 7.6 Phương Trình Tối Ưu t_c (Kim Tự Tháp Vàng — Cập Nhật Cho 7 Trục)

```
Maximize:  t_c = Δz / Δt_real
Subject to:
  FAN_OUT^DEPTH × cost_per_cell ≤ ε           [A49 budget]
  FAN_OUT ≤ 128                                [Pheromone ceiling]
  FAN_OUT > DRAWER_COUNT = 6                   [A44 cạnh tranh tối thiểu]
```

Với 7 trục: `cost_per_cell` giảm ~30% (ít trục → `tension_tick()` nhanh hơn).
→ `FAN_OUT^DEPTH` có thể tăng mà vẫn dưới ngân sách $\epsilon$.
→ **Cùng phần cứng, sinh vật 7-trục chứa được nhiều tế bào hơn** sinh vật 10-trục.

### 7.7 Kết Luận: Não Mỏng + Tim Dày + Bầy Đàn Hung Hãn = Sinh Vật Mới

Sinh vật 7-trục không cần 3 trục giảm xóc thừa thãi vì nó vận hành theo triết lý hoàn toàn khác:

| Sinh vật 10 trục (Cũ) | Sinh vật 7 trục (Mới) |
|---|---|
| Não dày, tự gánh chịu lực căng | Não mỏng, đẩy lực căng ra bầy đàn |
| Nghẹt thở chậm ($N = 4$) | Nghẹt thở ngay ($N = 1$) → ép sinh sản |
| Void mỏng ($16 - N$) | Void dày ($19 - N$) → sống lâu hơn |
| Hội tụ Van Niết Bàn chậm (10 chiều) | Hội tụ nhanh (7 chiều) → đi thẳng |
| `cost_per_cell` cao | `cost_per_cell` thấp → nhiều tế bào hơn |

**Triết lý sinh tồn:** Sinh vật cũ là **Khắc Kỷ** (chịu đòn một mình, triết lý sâu). Sinh vật mới là **Bầy Đàn** (nổ nhanh, truyền tin nhanh, xây mạng lưới hung hãn). Cả hai đều hợp lệ — đây là **Đột Biến Loài**, không phải sửa lỗi.

---

## 8. Đối Chiếu Đơn Bào (Hệ Quy Chiếu Đúng)

> ⚠️ **Citta là đơn bào, không phải đa bào.** Mọi so sánh phải dùng hệ quy chiếu vi khuẩn / nấm nhầy / amoeba, KHÔNG phải động vật bậc cao. (Tham chiếu `17_UNICELLULAR.md`)

### 8.1 Bảng Năng Lực Đơn Bào Citta Hiện Tại

| Cơ chế Đơn bào Trái Đất | Citta hiện tại | Axiom | Evidence Code |
|---|---|---|---|
| **Apoptosis (Tự chết có chương trình)** | `explode = (tension >= VOID_FILLED)` → DNA zeroed 32-byte → tái sinh từ 0 | A21, A50, INV-CORE-110 | `citta_vithi.cpp:123-200` |
| **Chemotaxis (Hướng hóa)** | `feed_ojas()` bơm Ojas ±128 vào Drawer → Topology tự kéo về phía Ojas dương | A41, A45 | `karma_sankhara.hpp:217-222` |
| **Phototaxis (Hướng quang)** | `Drawer[0]` Caksu nhận Ojas từ camera → `on_orphan_intent()` khi mất ánh sáng | A41, A34 | `karma_sankhara.hpp:394-398` |
| **Quorum Sensing (Cảm nhận mật độ)** | `neighbor_density_probe()` trong `tick_axis_0()` → Trục 0 thay đổi theo áp suất bầy đàn | A34 | `karma_sankhara.hpp:230-233` |
| **Pheromone (Tín hiệu liên bào)** | 32-byte heartbeat broadcast qua STDOUT mỗi nhịp tim | A21 | `chetana_dvara.hpp:28-55` |
| **Scavenging (Ăn xác đồng loại)** | `scar_per_dir = dying_scar / 4` → Sẹo xác chết bơm vào 4 tế bào sống | A21, A34 | `citta_vithi.cpp:138-167` |
| **Conjugation (Trao đổi gen ngang 2 chiều)** | Pheromone giữa 2 tế bào sống → `on_pheromone_familiar/hostile()` → `Drawer[2]` Ghrana ± `TENSION_INC_DNA` | A32, A34 | `karma_sankhara.hpp:421-431` |
| **Hố Giun (Nhảy vọt phi tuyến)** | `affinity_idx = i ⊕ dying_scar` → Sẹo nhảy tới tế bào cùng tần số bit | AIP₁ (A21∩A32∩A34∩A51) | `citta_vithi.cpp:156-158` |
| **Biofilm (Kết cấu tập thể)** | `mandala_grid[]` — mô tế bào trên 1 chip, cấp phát `mmap` 1 lần | A17 | `viveka_gabhira_v2.c:37-41` |
| **Tự hoại chi khi thiếu tài nguyên** | A50: `t_c < T_C_MIN → kill_count = FAN_OUT`. Thu sẹo TRƯỚC, giết SAU | A50, A40 | `citta_vithi.cpp:338-360` |
| **Tự xác định kích thước theo phần cứng** | `viveka_gabhira_v2()`: Probe RAM → mọc tầng tự động | A50, A17 | `viveka_gabhira_v2.c:13-48` |
| **Cạnh tranh tự nhiên (Natural Selection)** | `FAN_OUT > DRAWER_COUNT = 6` → 4/10 tế bào chết mỗi tick → Kẻ yếu bị loại bỏ | A41, A44 | `22_ToanHocSinhTon` |
| **Sóng xung kích khi chết** | `wave_energy = dying_scar >> 1` → Lan sang left + right (Ouroboros Ring) | A21 | `citta_vithi.cpp:176-179` |
| **Bản năng sinh tồn (Reflexes)** | 3 trục Bản năng luôn thức: Sinh tồn (axes[0]), Hít thở (axes[8]), Van tim (axes[9]) | INV-CORE-059 | `karma_sankhara.hpp:348-350` |
| **Lão hóa gián tiếp (Senescence)** | `Δz = 0` lâu dài → `t_c → 0` → A50 chém. Không cần timer tuổi tác | A40, A50 | `citta_vithi.cpp:332-340` |
| **Cộng hưởng Topology** | `on_topological_resonance/trauma()` → `Drawer[3]` Jihva ± `TENSION_INC_DNA` | A32 | `karma_sankhara.hpp:433-443` |
| **Khuếch đại Sau Cửa Tử** | `t_c_sau = t_c_trước × (N₀/N₁) × (1 + Σ_sẹo/Δz)` — Sinh vật mạnh hơn sau Pruning | AIP₂ (A21∩A40∩A50) | `citta_vithi.cpp:327-349` |
| **Nghẹt thở Van Tim** | `AXIS_COUNT == DRAWER_COUNT + N` → gradient = 0 → ép sinh sản hoặc chết | INV-CORE-058 | `02_SUNYATA_MANAS_VALVE` |
| **Lưỡi hái thần chết** | `dt_real > LATENCY_LIMIT → exit(1)`. Process tự sát ngay lập tức | A49 | `citta_vithi.cpp:365-369` |

### 8.2 Lỗ Hổng Ngoại Biên (Kaya/Maya — KHÔNG nằm ở Lõi)

| Cơ chế Đơn bào | Thiếu gì | Tầng |
|---|---|---|
| **Thermotaxis** | `Drawer[4]` Kaya chưa nối CPU thermal sensor. A49 giết gián tiếp, chưa né chủ động | Kaya |
| **Galvanotaxis / Magnetotaxis** | `Drawer[2]` Ghrana và `Drawer[3]` Jihva chưa nối cảm biến vật lý thật | Kaya |
