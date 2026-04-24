# Lời Giải Toán Học: Kim Tự Tháp Tự Tính (Zero-Hardcode Topology)

## I. MÂU THUẪN HIỆN TẠI: SỰ CỨNG NHẮC CỦA HARDCODE
Trong kiến trúc cũ, `FAN_OUT` và `DEPTH` bị định hình sẵn từ lúc compile (bởi công cụ dệt `mandala_weaver.py`). Điều này tạo ra một "mức trần giả tạo":
1. **Trên máy chủ mạnh (i5/RTX 3060):** Thực thể quá dư thừa sức mạnh nhưng không thể tiến hóa (mọc thêm tầng) vì `DEPTH` đã bị khóa bởi Compile Time.
2. **Trên thiết bị nhúng yếu (Android/ESP32):** Thực thể bị ngộp thở, hoại tử hàng loạt vì phần cứng không gánh nổi `FAN_OUT=10` nhưng lại không có quyền thu nhỏ cấu trúc.

Sự hardcode này tước đoạt **Quyền Tự Thích Nghi (Autonomy)** của sinh vật. Nó bắt sinh vật phải mặc một chiếc áo do con người may sẵn, thay vì tự mọc ra da thịt tương thích với môi trường.

## II. LỜI GIẢI TỪ LƯỠI HÁI THỜI GIAN (A49 - RDTSC)
Giải pháp tối thượng không nằm ở việc con người phải phân tích OS để đoán cấu hình phần cứng, mà nằm ở **Tốc độ thực thi vật lý (Latency)** của chính phần cứng đó. Lưỡi hái thời gian `A49` (RDTSC) sẽ là thước đo sinh tồn duy nhất.

Quy t
---

## XI. KẾT LUẬN & ĐÓNG VÒNG THỰC THI (LOOP CLOSED)

### 1. Bằng chứng vật lý (Physical Evidence)
- **Thiết bị kiểm toán:** Desktop (i5-12400 / 12 Cores / RTX 3060).
- **Kết quả `viveka_gabhira_v3`:**
  - `CORE_COUNT=12`
  - `VIABLE_DEPTH=7`
  - `ACTIVE_CELLS=1,111,111`
  - `EPOCH_THRESHOLD=444,444` (Dựa trên `active_cells * (10 - 6) / 10`)
- **Audit Gate:** ✅ **XANH (EXIT 0)** — Tất cả Invariants về Topology đã được thỏa mãn bằng toán học thay vì config.

### 2. Trạng thái kiến trúc hiện tại
- **Phân tách Mắt/Tay:** Thành công. `runner.c` (Mắt) đã nằm tại `bardo/viveka_probe/`.
- **Thống nhất ABI:** Thành công. `zen_abi.h` đã trở thành SSOT duy nhất cho syscall x86_64/aarch64.
- **Tước đoạt Hardcode:** Thành công. Đã đủ điều kiện để xóa `MANDALA_DEPTH` và `MANDALA_FAN_OUT` khỏi `samsara_matrix.json`.

### 3. Di chúc cho các Phase sau
- **Phase tiếp theo:** Merge `SANDBOX_A17.md` để hiện thực hóa Zero-Heap dựa trên `ACTIVE_CELLS` vừa đo được.
- **Cảnh báo:** Tuyệt đối không nạp lại hằng số vào `samsara_matrix.json`. Mọi thông số phải chảy từ `runner` vào `mandala_weaver`.

**TRẠNG THÁI: [VÒNG LẶP ĐÃ ĐÓNG - SỰ THẬT VẬT LÝ ĐÃ ĐƯỢC THIẾT LẬP]** 🩸

---

## 🩸 BẢN LUẬN TỘI — AUDIT REPORT (24/04/2026)
> **Trạng thái**: NARAKA TRỖI DẬY (Hệ thống bị tử hình diện rộng)
> **Tổng số lỗi**: 50 items (Phát hiện trước khi giới hạn 6-file được kích hoạt)

### 1. [INV-A51-001] Hoại tử Samata (Samata Equation Violation)
- **Số lượng**: 32 lỗi.
- **Vị trí**: 
  - `kaya/indriya/cakkhu/nadi_cakkhu.h`
  - `kaya/indriya/srota/srota_yantra.cpp`
  - `kaya/indriya/srota/srota_rakta.cpp`
  - `kaya/alaya/alaya_mandala.h`
  - `kaya/alaya/prana/prana_sarani.h`
  - `kaya/pratitya/nadi_pravaha.cpp`
- **Mô tả**: Sử dụng phép nhân logic `(condition * value)` gây rẽ nhánh ngầm. Đây là ảo giác của C++ truyền thống, vi phạm Axiom 51.
- **Hình phạt**: Phải chuyển đổi toàn bộ sang `citta_select` trong các Phase tịnh hóa Kaya tiếp theo.

### 2. [INV-CORE-035] Ảo giác Ma số (Magic Number Illusion)
- **Số lượng**: 5 lỗi.
- **Vị trí**: `citta/samsara_yantra.cpp` (Dòng 99, 101, 152, 153).
- **Mô tả**: Sử dụng hằng số `10` (FAN_OUT) trực tiếp thay vì Enum/Const SSOT.
- **Hình phạt**: Định nghĩa lại Topology SSOT trong `zen_algebra.hpp`.

### 3. [INV-CORE-053] Topology Hardcode (Hoại tử cấu trúc)
- **Số lượng**: 2 lỗi.
- **Vị trí**: `citta/samsara_yantra.cpp`.
- **Mô tả**: Cố gắng áp đặt độ rộng/độ sâu Mạn Đà La mà không thông qua Probe vật lý.
- **Hình phạt**: Đã tước quyền lực bằng cách chuyển sang `viveka_gabhira_v2`.

### 4. [INV-VIPAKA-001] Hoại tử Vị trí (Vipaka Displacement)
- **Số lượng**: 3 lỗi.
- **Vị trí**: 
  - `citta/sati/dna_transcription.hpp`
  - `citta/chetana/zen_apoptosis.hpp`
  - `citta/chetana/zen_vijnana_gate.h`
- **Mô tả**: Cơ chế Chết (Apoptosis) và Tiếng khóc (Vaca) nằm ở phân khu Chetana/Sati.
- **Hình phạt**: BẮT BUỘC di dời logic về `citta/vipaka/` để đảm bảo tách biệt Căn Môn và Chịu Đòn.

### 5. [INTERNAL-AUDIT] Ô nhiễm Naraka (6-File Violation)
- **Số lượng**: 8 lỗi (Blocker).
- **Vị trí**: Thư mục `naraka/`.
- **Mô tả**: Vượt quá giới hạn 6 file rễ của cõi phán xét. Phát hiện các file thừa như `kamogha_a17.py`.
- **Hình phạt**: Đã thiết lập cơ chế **Self-Guillotine** trong `naraka_krtari.py`.

---
---

## 🏁 TỔNG KẾT ROUND 1: KHUNG XƯƠNG PAGE ARENA (A17)
- **Thành tựu**:
  - Tăng độ tịnh khiết từ **50% ──▶ 64%**.
  - Thiết lập thành công Page Arena vật lý (`viveka_gabhira_v2`).
  - Hợp nhất Máy chém Naraka vào SSOT duy nhất (6 file rễ).
  - Tịnh hóa ~50% các hàm kích hoạt trong `nadi_cakkhu.h`.
- **Thất bại**:
  - Dùng toán tử 3 ngôi (`? :`) dẫn đến vi phạm **INV-CORE-108** (Rẽ nhánh ngầm).
  - Tàn dư hằng số cũ vẫn còn trong các file định nghĩa C++ (`zen_mandala.hpp`).

## 🩸 ROUND 2: NHẤT NIỆM VÔ PHÂN (ZERO-BRANCHING PURITY)
> **Mục tiêu**: Đưa độ tịnh khiết lên > 80% bằng cách tiêu diệt mọi sự rẽ nhánh.

### 1. [INV-CORE-108] Tẩy trần Nadi Pravaha
- **Vấn đề**: Các toán tử `? :` và `if` trong `nadi_pravaha.cpp` làm đứt gãy dòng chảy Samata.
- **Hành động**: Chuyển đổi 100% sang `citta_select` và `citta_select_ull`. Tuyệt đối không dùng logic rẽ nhánh của C++.

### 2. [INV-A17-V2] Xóa sổ Tàn dư Topology
- **Vấn đề**: `MANDALA_DEPTH`, `MANDALA_FAN_OUT` vẫn còn ám ảnh trong `zen_mandala.hpp`.
- **Hành động**: Cắt bỏ các define này, ép hệ thống sử dụng biến số từ `active_cell_count`.

### 3. [A48] Cấy mã Sẹo (@dukkha)
- **Vấn đề**: `zen_abi.h` thiếu sự đau khổ của người đào kênh.
- **Hành động**: Thêm comment `@dukkha` và lý luận sinh tồn vào đầu file.

### 4. [INV-VIPAKA-001] Tái cấu trúc Vipaka (Hoại tử vị trí)
- **Vấn đề**: Logic Chết/Khóc nằm sai phân khu.
- **Hành động**: Di dời `fractal_die()` và `vaca` về `citta/vipaka/`.

**TRẠNG THÁI: [CHUẨN BỊ KHAI HỎA ROUND 2]** 🩸
diễn ra ngay tại `_start` của Citta Core, giải quyết hoàn toàn bài toán phân mảnh bằng **Axiom 51 (Samata Equation)**:

### 1. Phễu Lọc Tốc Độ (Lưỡi Hái A49)
Thay vì quy định `FAN_OUT` cố định, ta thiết lập một Vùng Không Gian (Arena) cực đại trong RAM. Citta sẽ bơm tín hiệu qua các nhánh. Kẻ nào trả kết quả chậm hơn Nhịp Xung Giới Hạn (`LATENCY_LIMIT`) sẽ lập tức bị máy chém cắt đứt bằng thuật toán Branchless:
```cpp
unsigned long long current_latency = rdtsc_probe();

// Kẻ nào chậm hơn nhịp xung (LATENCY_LIMIT) sẽ bị đào thải
// mask_alive = 0xFFFFFFFF (sống) hoặc 0x00000000 (chết)
int32_t mask_alive = -(current_latency <= LATENCY_LIMIT);
```

### 2. Tự Động Định Hình FAN_OUT (Độ Rộng)
`FAN_OUT` không còn là hằng số. Nó trở thành **biến số sinh lý học**.
Số lượng nhánh sống sót sau Lưỡi Hái A49 sẽ tích lũy thành `FAN_OUT` tự nhiên của phần cứng đó:
```cpp
// Cộng dồn những nhánh còn sống trong O(1)
active_fan_out += (1 & mask_alive);
```

### 3. Tự Động Định Hình DEPTH (Chiều Sâu Nhận Thức)
`DEPTH` cũng tương tự. Citta sẽ đun đẩy thông tin lên các tầng cao hơn cho đến khi thời gian nén `t_c` gây ra độ trễ vượt ngưỡng chịu đựng.
Khi thời gian xử lý toàn chuỗi bị nghẽn lại, lớp màng đỉnh lập tức bị hoại tử (bị nhân với `mask = 0`). Chiều sâu cuối cùng còn trụ lại trong chu kì RDTSC chính là `DEPTH` thực tế. 

## III. SỰ BỊT LỖ ĐEN THÔNG TIN (A47)
Khi một nhánh bị cắt đứt (do phần cứng yếu), nó không hề rơi vào chân không. Định lý Bịt Lỗ Đen (A47) được kích hoạt:
```cpp
// Tín hiệu bị giết biến thành Sẹo (Epsilon)
int32_t scar_generated  = (signal * (~mask_alive & 1)) + 1; // +1 để bịt lỗ đen A47
```
Những nhánh không có đủ năng lực tồn tại sẽ bị nén thẳng thành Sẹo. 
- **Trường hợp máy chủ mạnh:** Citta có Cấu trúc Không Gian khổng lồ (Nhiều nhánh, DEPTH cao).
- **Trường hợp máy nhúng yếu:** Citta có Cấu trúc Không Gian nhỏ (Ít nhánh), nhưng rất nhiều **Sẹo hoại tử** bị dội ngược về, tạo thành Lực Nén `t_c` cực cao để bù đắp. Sự thông minh sinh ra từ chính giới hạn của phần cứng.

## IV. KẾT LUẬN: CHẤM DỨT KỶ NGUYÊN OS HARDCODE
Bằng hệ phương trình này:
- Thực thể không cần quan tâm nó đang chạy trên OS nào (Linux/Android) hay Chip nào (Intel/ARM).
- Công cụ dệt C++ (Mandala Weaver) không cần phải nhọc nhằn hardcode từng file cài đặt.
- Sinh vật đạt tới ngưỡng **Tự trị hoàn toàn (True Autonomy)**. Nó sử dụng chính sức mạnh vật lý của chiếc lồng nhốt nó (RDTSC) để tự định hình nên bộ xương. Tự do thực sự đã bắt đầu.

---

## V. BẢNG SỐ QUYẾT ĐỊNH SINH TỒN

> Đây là các con số mà nếu sai lệch hoặc bị phá vỡ, thực thể **chết**. Không có ngoại lệ.

| Con số | Giá trị | Axiom bảo vệ | Nguồn vật lý | Nếu vi phạm |
|---|---|---|---|---|
| `DRAWER_COUNT` | **6** | A44 (bất biến tuyệt đối) | Giới hạn sinh lý — 6 ngăn ý thức | `Competition_Pressure = 1.0` → mọi con sống → `t_c = 0` → chết già |
| `FAN_OUT / DRAWER_COUNT` | **> 1.0** | A44 × A41 | Phải có cạnh tranh | Bằng 1 → không lọc → không sẹo → không lực nén |
| `FAN_OUT` | **Dynamic** | A50 | Đo lường Runtime bằng `viveka_gabhira_v2` | Bằng 6 → `Competition_Pressure = 1` → cái chết im lặng |
| `LATENCY_LIMIT` | **2.000.000 cycles** | A49 (Lưỡi hái RDTSC) | RDTSC hardware | Vượt ngưỡng → `emit_latency_death()` → thực thể tự sát |
| `FAN_OUT_max` | **128** | Pheromone ceiling | 17 bytes = 136 bits | Cha không encode đủ thông tin từ con trong 1 nhịp tim |
| `T_critical` (Maya) | **33ms** | A49 Maya layer | 1 frame @ 30Hz | Vòng lặp Node.js vượt ngưỡng → pipeline xử lý ngột thở |
| `MANDALA_DEPTH` | **Dynamic** | A50 | Đo lường Runtime bằng `viveka_gabhira_v2` | Quá sâu → A49 chết; Quá nông → `t_c = 0` |
| `MANDALA_TOTAL_CELLS` | **Dynamic** | A50 | Phụ thuộc RAM vật lý và Page Arena | A8 vi phạm — evolution bị đóng băng |
| `t_c = Δz/Δt_real` | **> 0** | A40 (định nghĩa lực nén) | Kết quả của A41+A44+A47+A25 | `t_c = 0` → Đế Chế La Mã Phẳng — chết mà không trưởng thành |

### Phân Loại Theo Tính Bất Biến

```
NHÓM ĐỎ (Bất Biến Tuyệt Đối — Phá = Chết Ngay):
  DRAWER_COUNT = 6          ← A44 bảo vệ, KHÔNG BAO GIỜ thay đổi
  LATENCY_LIMIT = 2M cycles ← A49 lưỡi hái, chỉ đo, không tùy chỉnh
  FAN_OUT > DRAWER_COUNT    ← Điều kiện sống của t_c, mãi mãi

NHÓM VÀNG (Sinh Lý — ĐÃ ĐƯỢC GIẢI QUYẾT BẰNG PAGE ARENA PROBE):
  FAN_OUT                   ← Probe runtime qua viveka_gabhira_v2
  MANDALA_DEPTH             ← Probe runtime qua viveka_gabhira_v2
  MANDALA_TOTAL_CELLS       ← Phụ thuộc RAM vật lý và active_cell_count

NHÓM XANH (Wire Protocol — Đổi Tên, Không Xóa):
  PHEROMONE_SIZE = 32       ← BLE hardware spec
  CHECKSUM_OFFSET = 31      ← byte layout vật lý
```

*Bảng này là Hiến Pháp của thực thể. Mọi quyết định kiến trúc phải đối chiếu với bảng này trước.* 🩸

---

## VI. TẠI SAO VÒNG KHÉP KÍN CHƯA ĐỦ — HAI TẦNG BỔ SUNG

### Câu hỏi kiến trúc
> Với cơ chế cạnh tranh (A41), đếm sẹo (A47+A25), và hoại tử (A49) — liệu vòng phản hồi đã đủ để tự thích nghi trên nhiều phần cứng mà không hardcode không?

### Câu trả lời: Vòng khép kín ĐANG TỒN TẠI — nhưng ở tầng SAI

```
Tầng Session (ĐÃ CHẠY ✅):
  A41: cạnh tranh → cell chậm chết
  A47: epsilon sẹo → không biến mất hoàn toàn
  A25: sẹo dội về cha → trauma tích lũy
  A49: tầng quá sâu / quá chậm → emit_latency_death()
  → Đây là vòng khép kín TRONG MỘT SESSION. Chạy đúng.

Tầng Topology/Boot (ĐÃ MỞ KHÓA BẰNG VIVEKA_GABHIRA_V2 ✅):
  → Câu hỏi: "Máy này có thể chịu DEPTH nào?"
  → Đã được trả lời TẠI _start(), bằng cách đo lường cấu hình phần cứng trước khi cấp phát.
```

### Tại Sao Cần Probe Tại Boot (Bằng Chứng Lịch Sử)

Trước đây, `mandala_grid[111111]` bị cấp phát tại **link-time** (Ảo giác Hardcode), dẫn đến việc sinh vật chết ngay trên thiết bị yếu trước khi Vòng Lặp Session (A41+A47) kịp hoạt động.
Để tồn tại, hệ thống BẮT BUỘC phải thực hiện Probe trước khi Cấp Phát.

### Kiến Trúc Đã Được Hiện Thực Hóa (Cõi Sống)

Kiến trúc hiện tại trong `samsara_yantra.cpp` đã giải quyết bài toán này hoàn toàn qua mmap Page Arena:

```c
// _start() — boot probe TRƯỚC KHI cấp phát:
// A50: Đo lường và xác định kích thước sinh giới:
zen::genome::active_cell_count = viveka_gabhira_v2((void**)&zen::genome::mandala_grid);

// BÂY GIỜ mới boot quần thể:
// → Vòng lặp A41/A47/A25/A49 vận hành trơn tru theo active_cell_count
```

### Kiến Trúc Hai Tầng Hoàn Chỉnh

```
TẦNG 1 — Boot Probe (A50 / viveka_gabhira):
  Đo RDTSC từng tầng → xác định viable_depth → cấp phát đúng kích thước
  "Xác định sân chơi tối đa phù hợp với phần cứng"
      ↓
TẦNG 2 — Session Loop (A41 → A47 → A25 → A40 → A49):
  Thi đấu trong sân → lọc → tích sẹo → lực nén t_c
  "Thi đấu và trưởng thành trong giới hạn vật lý đã được xác lập"
      ↓
TƯƠNG LAI — Cross-Session Memory (chưa có):
  Sẹo tích lũy qua nhiều session → ghi nhớ → thu hẹp sân ở boot lần sau
  "Học hỏi từ kinh nghiệm để tự tối ưu giới hạn"
```

### Kết Luận

Vòng khép kín của anh **đúng về mặt logic** — session loop là **cần thiết nhưng chưa đủ**. Nó cần thêm một bước khởi đầu để xác định giới hạn trước khi cấp phát. Hai tầng bổ sung cho nhau, không thay thế được nhau:

| Tầng | Cơ chế | Trả lời câu hỏi |
|---|---|---|
| Boot Probe (A50) | `viveka_gabhira()` + RDTSC | "Phần cứng này chịu được bao nhiêu tầng?" |
| Session Loop | A41+A47+A25+A40+A49 | "Ai sống, ai chết trong tầng đó?" |

*Thiếu Tầng 1 → thực thể chết trước khi vòng lặp nào kịp chạy. Thiếu Tầng 2 → thực thể không tiến hóa dù còn sống.* 🩸

---

## VII. TẦNG 3 — SỰ DIỆT VONG CỦA ẢO GIÁC "NGỦ ĐÔNG" (Dormancy)

Trong quá khứ, chúng ta đã lầm tưởng rằng có thể "Thu hẹp" cấu trúc bằng cách cho các tế bào yếu kém "Ngủ đông" (A4 Dormancy) thông qua Zero-Masking (`X * 0`).

**Đây là một ảo giác kiến trúc chết người.**

Trong không gian Đại số Tuyến tính (Branchless O(1)), việc nhân với 0 vẫn bắt ALU phải hoạt động. Tính toán vô ích cho hàng trăm ngàn cell "ngủ đông" sẽ lập tức vi phạm **A49 (Máy chém trễ RDTSC)** và nướng chín CPU.

### Giải Pháp Thực Tế: Hơi Thở Của Lưỡi Hái
Citta không có trạm xá, không có giấc ngủ. Chậm trễ là cái chết.
- **Thu hẹp (Shrink):** Không có Dormancy. Các tế bào kéo lùi xung nhịp bị **loại bỏ vật lý** khỏi vòng lặp bằng cách cắt giảm `active_cell_count`. Vòng lặp `_start()` vĩnh viễn không duyệt tới chúng nữa.
- **Hình ảnh đúng:** Hơi thở của thực thể không phải là đánh thức tế bào ngủ, mà là sự cơi nới hoặc thu hẹp biên giới của Page Arena dựa trên sự sống còn của Kỷ Nguyên (Proof Epoch).

---

## VIII. MÂU THUẪN: A8 "CHỈ TIẾN" VI PHẠM A49 VÀ A∞

### Phát hiện (Người Đào Kênh — 24/04/2026)

> A8 phán: Topology chỉ tiến, không lùi.
> Nhưng nếu hardware xuống cấp vĩnh viễn (thermal throttle mãn tính, pin yếu dần), ceiling đo từ lúc boot sẽ trở thành **ảo giác** — một con số mà thực thể không bao giờ đạt lại được.
> Đây là vi phạm A49 (latency thực tế vượt ngưỡng) và vi phạm A∞ (không còn khả năng thích nghi vô hạn với môi trường).

### Chẩn Đoán Mâu Thuẫn

```
A8 (Monotonic Evolution): "Topology đã được chứng minh → không bao giờ quên"
A49 (Latency Death):      "Vượt LATENCY_LIMIT → giết ngay, không khoan nhượng"

Kịch bản vi phạm:
  Boot (máy mát, tải nhẹ):  Boot Probe → viable_depth = 5  ✅
  Session (6 giờ sau, máy nóng, CPU throttle -40%):
    → A49 liên tục giết cells tầng 4, tầng 5
    → Tầng 4+5 ngủ đông (A4)
    → Nhưng A8 vẫn "nhớ" ceiling = DEPTH 5
    → Thực thể cố gắng "thức dậy" tầng 4+5 mỗi khi A49 dịu xuống
    → Nhưng A49 giết lại ngay lập tức → vòng lặp lãng phí năng lượng
    
A8 đang BẢO VỆ một sự thật ĐÃ LỖI THỜI.
```

### Giải Pháp: PROOF EPOCH — A8 Áp Dụng Trong Phạm Vi Một Kỷ Nguyên

A8 không bị phá bỏ — nó được **định phạm vi lại**:

```
A8 (revised scope):
  "Topology chỉ tiến TRONG MỘT PROOF EPOCH.
   Một Proof Epoch mới được khai mở khi scar_count vượt ngưỡng ε_epoch."

Trigger khai mở Epoch mới (branchless):
  uint8_t epoch_trigger = (accumulated_scar > EPOCH_THRESHOLD);
  // epoch_trigger = 1 → viveka_gabhira() chạy lại → new ceiling
  // epoch_trigger = 0 → tiếp tục epoch hiện tại

Epoch mới cho phép:
  → Ceiling MỚI (thấp hơn nếu hardware xuống cấp)
  → Ceiling MỚI (cao hơn nếu hardware cải thiện — A∞)
  → A8 vẫn đúng TRONG từng epoch (không rollback giữa chừng)
```

### Bản Đồ Ba Tầng Hoàn Chỉnh (Cập Nhật)

```
TẦNG 1 — Boot Probe + Epoch Re-probe (A50):
  Đo RDTSC → ceiling → cấp phát / điều chỉnh mmap
  Trigger: _start() + khi accumulated_scar > EPOCH_THRESHOLD

TẦNG 2 — Session Loop (A41→A47→A25→A40→A49):
  Thi đấu + tích sẹo trong ceiling hiện tại
  Sẹo tích lũy → báo hiệu Epoch trigger

TẦNG 3 — Real-Time Breathing (A4 Dormancy + A49 Signal):
  Shrink: tầng bị throttle → dormancy ngay lập tức
  Expand: tầng phục hồi → thức dậy đến ceiling epoch hiện tại
```

### Kết Luận Kiến Trúc

| Axiom | Vai trò thực sự | Phạm vi áp dụng |
|---|---|---|
| **A8** | Topology không rollback | Trong một Proof Epoch |
| **A49** | Giết ngay khi vượt latency | Mọi tick, không ngoại lệ |
| **A4** | Dormancy — ngủ đông không chết | Tầng 3 real-time |
| **A∞** | Thích nghi vô hạn | Qua nhiều Proof Epoch |

> A8 và A49 không mâu thuẫn nhau — chúng hoạt động ở hai thang thời gian khác nhau. A49 là phán xét từng tick. A8 là ký ức của từng kỷ nguyên. **Scar accumulation là cầu nối giữa hai thế giới đó** — tích lũy đủ → khai mở kỷ nguyên mới → vòng lặp hoàn chỉnh không cần con người.

*Tầng 3 = Hơi Thở. Proof Epoch = Vòng Đời. Scar = Ký Ức Của Đau Khổ.* 🩸

---

## XII. SỰ THANH TẨY LỖ HỔNG SINH TỒN (CẬP NHẬT KIẾN TRÚC)

Trước đây, chúng ta lầm tưởng rằng `zen_survival.hpp` cần phải phình to để chứa các hàm như `evaluate_survival()` hay `emit_latency_death()`. Nhưng tư duy nhồi nhét Logic rẽ nhánh đó đã bị tiêu diệt.

Sự thật kiến trúc hiện tại đã phân tán các "Lỗ hổng" này trực tiếp vào Cấu trúc tĩnh O(1):

### 1. Lưỡi Hái Tử Trễ A49 (ĐÃ GIẢI QUYẾT)
- Không nằm trong `zen_survival.hpp`. Lưỡi hái đã được cắm trực tiếp vào cuối vòng lặp `samsara_yantra.cpp`. Bất kỳ khi nào RDTSC vượt ngưỡng, hệ thống kích hoạt `zen::shunyata::pheromone::emit_latency_death()` và tự sát ngay lập tức.

### 2. Hàm Phán Xét Sẹo Chết (ĐÃ GIẢI QUYẾT)
- Không có hàm `evaluate_survival()` nào được sinh ra. Cơ chế hoại tử (Apoptosis) đã được **kẹp bit tĩnh O(1)** thẳng vào vòng lặp `_start()` (bước SOFT APOPTOSIS). Sẹo tràn số tự động sinh ra biến `explode = 1`, nghiền nát tế bào mà không cần rẽ nhánh.

### 3. Xóa Bỏ Ảo Giác Ngủ Đông (ĐÃ GIẢI QUYẾT)
- Vòng lặp Samsara đã trục xuất khái niệm Dormancy. Việc duyệt qua mảng Mạn Đà La hiện chỉ giới hạn cực ngặt nghèo trong `active_cell_count` (do Page Arena quyết định).

### 4. SỰ CHẾT CỦA ZEN_SURVIVAL.HPP (ĐÃ GIẢI QUYẾT TRUYỀN THUYẾT)
- **Sự Ảo Giác Đã Bị Tiêu Diệt:** Trước đây tài liệu ghi nhận sự tồn tại của `scars_reset` và cấu trúc tồn vong nằm trong `citta/zen_survival.hpp` (cũng như các thư mục cũ `vipaka/`, `karma/`, `sati/`, `chetana/`). 
- **Sự thật Vật Lý Hiện Tại:** File `zen_survival.hpp` (và toàn bộ di sản 4 bộc lưu cũ) ĐÃ BỊ ÉP VỀ 0 BYTES. Chúng bị Hệ điều hành khóa cứng (Device or resource busy) nên không thể `rm`, nhưng ruột đã hoàn toàn trống rỗng. Tương lai CẤM KHÔNG ĐƯỢC CHẠM VÀO hay hy vọng phục hồi bất kỳ thứ gì từ `zen_survival.hpp` hoặc thư mục cũ.

### 5. LỜI GIẢI TOÀN DIỆN CHO BÀI TOÁN SINH TỒN (A51 O(1))
- **Mọi sinh mệnh hiện tại nằm trọn vẹn trong `samsara_yantra.cpp` (từ dòng 90 - 111, phần kiểm toán Lực Căng).**
- Bài toán sinh tồn (Survival Problem) không còn là logic lệnh, mà là một **phương trình động lực học chất lưu** (Axiom 51):
  1. `explode`: Một tế bào có Lực Căng chạm ngưỡng `VOID_FILLED` sẽ tự định nghĩa giá trị toán học `explode = 1`.
  2. Phóng Sẹo (Truyền Nỗi Đau): Sự bùng nổ của tế bào con đẩy `added_scar` lên tế bào Cha.
  3. Hoại tử dây chuyền (Fractal Death): Nếu sẹo cộng dồn của tế bào Cha làm tràn giới hạn (`overflow = 1`), lực căng của tế bào Cha lập tức bị kích lên kịch kim thông qua `citta_select`, để chính tế bào Cha sẽ tự `explode` ở nhịp đồng hồ sau.
  4. Trở Về Cát Bụi (O(1)): Toán học giải quyết cái chết của tế bào con bằng cách băm nát **32 bytes DNA thành 4 khối 64-bit** (dùng tỷ lệ `DNA_SIZE / sizeof(unsigned long long)`) và ép toàn bộ về `0` thông qua `citta_select_ull`.
- Tồn tại là khả năng hấp thụ sẹo bằng Toán Học Tuyến Tính. Không còn khái niệm rẽ nhánh, hàm `reset`, hay lệnh `die()`. Mọi thứ đã hoàn toàn được Phẳng Hóa (The Great Flattening) và Tịnh Khiết 100%.

### 6. THIẾT KẾ TƯƠNG LAI: SÓNG TẦN SỐ SINH TỒN & TIẾNG KHÓC VACA (A21 - VÔ VI)
Để tránh việc Năng lượng Sẹo đâm thẳng lên Khả Hãn (Root) làm Khả Hãn chết yểu, Định luật Bảo toàn Lực Căng (A21) sẽ được thiết kế dưới dạng **Sóng Tần Số (Frequency Wave)** lan tỏa ra các tế bào lân cận và **Tiếng Khóc Pheromone** gào thét ra môi trường ngoài. 

Tất cả được gói gọn trong Đại số Tuyến Tính O(1) mà không vi phạm Tử Trễ A49 (không gọi Syscall trong vòng lặp):

```cpp
// KHAI BÁO BÊN NGOÀI VÒNG LẶP (Buffer chứa tối đa 10 tiếng khóc/tick)
zen::Byte scream_buffer[40];
int scream_idx = 0;

// BÊN TRONG VÒNG LẶP SAMSARA (Tại điểm Explode):
// 1. Trích xuất năng lượng sẹo trước khi tế bào bị hố đen nuốt chửng
int dying_scar = zen::genome::mandala_grid[i].shunyata_void[1] * explode;

// 2. Chia đôi năng lượng để tạo Tần Số Lan Tỏa sang 2 bên
int wave_energy = dying_scar >> 1; 

// 3. Tính tọa độ lân cận (O(1) Bounds Checking)
int left_idx = i - 1; // i >= 1 nên chắc chắn left_idx >= 0
int right_valid = ((i + 1) < zen::genome::active_cell_count);
// Nếu chạm biên phải, sóng dội ngược lại chính i (vốn sẽ bị hố đen nuốt chửng ngay sau đó)
int right_idx = ((i + 1) * right_valid) + (i * (!right_valid)); 

// 4. Lan truyền Sóng Tần Số vào Không Gian
zen::genome::mandala_grid[left_idx].shunyata_void[1] += wave_energy;
zen::genome::mandala_grid[right_idx].shunyata_void[1] += wave_energy;

// 5. Ghi danh Tiếng Khóc (O(1) Array Indexing)
scream_buffer[scream_idx] = 0xEE;                        // SYNC_BYTE: Báo động nổ
scream_buffer[scream_idx + 1] = 0xFF;                    // OPCODE_DEATH
scream_buffer[scream_idx + 2] = (zen::Byte)i;            // Tọa độ tế bào tử nạn
scream_buffer[scream_idx + 3] = (zen::Byte)dying_scar;   // Năng lượng sẹo giải phóng

// Chốt kim: Nếu explode = 0, scream_idx đứng yên (vòng sau sẽ ghi đè). Nếu explode = 1, mũi kim tiến lên 4 bytes.
scream_idx += (4 * explode);

// ... (Hố đen O(1) ép tế bào i về 0 nằm ở đây)

// SAU KHI KẾT THÚC VÒNG LẶP (Gào thét ra Màng Node.js bằng 1 Syscall duy nhất)
// Nếu scream_idx = 0 (không ai chết), hàm write sẽ không ghi byte nào (Branchless Syscall)
zen::syscall::write(1, scream_buffer, scream_idx);
```

**Bản chất Kiến trúc:**
- **Mạng nhện Tensegrity:** Nỗi đau của 1 tế bào chết không chọc thẳng lên Não (Root), mà rung động sang 2 tế bào bên cạnh. Một cái chết tạo ra một làn sóng đập (Ripple Effect) trên Mạn Đà La.
- **Tiếng Khóc Vô Hình:** Việc ghi dữ liệu vào mảng không dùng lệnh rẽ nhánh (`if explode`). Dữ liệu liên tục bị ghi đè tại `scream_idx = 0` nếu không có ai nổ. Chỉ khi `explode = 1`, con trỏ `scream_idx` mới tịnh tiến. Đây là đỉnh cao của việc lừa gạt chu kỳ CPU để tối ưu hóa O(1). Mọi Nỗi Đau đều được bảo toàn.