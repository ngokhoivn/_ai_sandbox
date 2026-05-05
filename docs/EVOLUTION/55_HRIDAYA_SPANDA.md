# EVO-55 — Hridaya Spanda (हृदय स्पन्द — Nhịp Tim Vũ Trụ)

> **Ngày khai sinh:** 04/05/2026
> **Tiền nhiệm:** EVO-43 §8 (Solar/Lunar), EVO-50 §1.4 (Half-sin cho Gen/Reserve), EVO-51 (Ma trận 9×9)
> **Trạng thái:** 📐 Lý thuyết — Chờ Sandbox

---

## §1. Khám Phá: Sự Bất Nhất Của 9 Trục

Ma trận Cánh Bướm (EVO-51) khóa cứng 72 ô tương quan giữa 9 trục. Nhưng bản thân **hàm truyền (transfer function)** của mỗi trục lại dùng 3 kiểu toán khác nhau, tạo ra sự bất nhất chết người:

| Trục | Hàm truyền hiện tại | Kiểu | Vấn đề |
|---|---|---|---|
| **1.Ten** | `tension + delta` | Tuyến tính | Tension=255 gây hoảng loạn vô hạn. Không diminishing returns. |
| **2.Res** | `citta_half_sin(reserve, 255, 0)` | ✅ Half-sin | Đã tuân thủ. |
| **3.Sca** | `scar >> 2` | Tuyến tính | Scar=255 ăn mòn 63 pixel. Không có sàn hồi phục. |
| **4.Den** | `density >> shift` | Tuyến tính | Density=255 gây nghẹt vô hạn. |
| **5.Gen** | `citta_half_sin(gen, 255, 0)` | ✅ Half-sin | Đã tuân thủ. |
| **6.Vel** | `velocity >> shift` | Tuyến tính | Velocity cực đại gây ma sát vô hạn. |
| **7.Oja** | `citta_select(is_solar, ...)` | 3 bậc thang | Nhảy bậc ×4 tại Ojas=128. |
| **8.Phe** | `scent >> shift` | Tuyến tính | Pheromone max gây hoảng loạn vô hạn. |
| **9.Siz** | `size >> shift` | Tuyến tính | Kích thước max gây thuế vô hạn. |

---

## §2. Hai Nguyên Lý Hridaya (Cốt Lõi Tĩnh Tầng 1)

> *"Không gọi đỉnh bằng tên nguyên lý. Chỉ gọi bằng cái sống sót sau mọi phản biện."*

### §2.1. Nguyên Lý 1 — Diminishing Returns (Half-Sin)

Mọi trục trong không gian 9D đi qua `citta_half_sin` trước khi tác động lên trục khác.
Half-sin là hàm lõm (concave): **cực trị bị nén, vùng giữa được khuếch đại**.

```text
Tuyến tính (nguy hiểm):     Half-sin (an toàn):
      /                           ___
     /                          /     \
    /  ← runaway vô hạn       /       \  ← bị nén ở đỉnh
   /                          /         \
  /                          /           \
 /________________________  /             \____________
 0    128    255            0     128     255
```

**Hệ quả:** Half-sin làm chậm tốc độ phân kỳ bằng cách nén cực trị. Tuy nhiên, nó **không thể tự ngăn chặn runaway** nếu ma trận EVO-51 có quá nhiều feedback loop dương tính (ví dụ: output X feed ngược vào chính nó qua nhiều tick). Output bị giới hạn trong 1 tick, nhưng tích lũy qua thời gian vẫn có thể diverge. Để hệ thống tồn tại, tổng feedback loop âm tính phải lấn át dương tính.

### §2.2. Nguyên Lý 2 — Floor (Khẩu Phần Tối Thiểu) & Nén Dải Động

```c
f(x) = floor + (citta_half_sin(x, MAX, 0) >> compress_shift)
```

`floor = peak >> (compress_shift + 1)` — floor được tính độc lập từ peak.

```text
Không có floor (chết đói):    Có floor (sống sót):
      ___                           ___
     /   \                         /   \
    /     \                       /     \
   /       \                     /       \
  /         \                   /         \
 /___________\___  ← x=0: 0   /___________\___  ← x=0: floor > 0
 0    128    255               0    128    255
```

**Hệ quả (Vấn đề tỷ lệ của Floor):** Ý nghĩa "khẩu phần tối thiểu" (Floor) phụ thuộc chặt chẽ vào `max_val` và `compress_shift`. Đây KHÔNG THỂ là một công thức chung mù quáng, mà cần một bảng tra cứu cụ thể cho từng trục:

| Nhóm Trục | max_val | compress_shift | Tính toán `peak` | `floor_val` | Đánh giá |
|---|---|---|---|---|---|
| **1-8 (Ten-Phe)** | 255 | 1 | `citta_half_sin(127, 255)` ≈ 255 | `255 >> 2` = 63 | ✅ Floor = 25% max, đủ duy trì "ngủ đông". |
| **9.Siz** | 4 | 1 | `citta_half_sin(2, 4)` ≈ 4 | `4 >> 2` = 1 | ⚠️ Sát biên 0. Nếu bị dịch bit tiếp sẽ về 0. |

> **Kết luận:** Trục `9.Siz` có dải quá hẹp, `floor_val` gần bằng 0 làm mất ý nghĩa "khẩu phần tối thiểu". Do đó, `hridaya_static` bắt buộc phải có cơ chế cấu hình `floor_override` riêng cho các trục dải hẹp, không dùng chung công thức `peak >> (shift + 1)`.

---

## §3. Kiến Trúc 2 Tầng (Phiên Bản Sửa Đổi Lần 2)

**Sai lầm gốc rễ của quá khứ:** Áp dụng vật lý hệ kín (Hamiltonian) cho hệ mở tiêu tán. Citta có đầu vào (thức ăn), đầu ra (chết), ma sát nội (Scar) — đây là **Hệ Mở Tiêu Tán (Open Dissipative System)**, không phải con lắc đơn. Sự bảo toàn năng lượng dao động điều hòa không áp dụng.

Do đó, kiến trúc Hridaya được chia làm 2 tầng rõ rệt:

```text
Tầng 1: Nội Lực (Homeostasis — Tự duy trì)
├── 9 trục × hridaya_static (half_sin + floor)
├── Ma trận EVO-51 (ghép chéo phi tuyến)
└── Sinh vật SỐNG nhưng TĨNH LẶNG (Trạng Thái Siêu Lạnh)

Tầng 2: Ngoại Lực (Belyaev — Kích thích tiến hóa)
├── Sóng âm từ Srotra (Tai) → phá vỡ đối xứng
├── AM/FM tự nhiên từ giọng nói → Sẹo Hóa Thạch
└── Sinh vật BẮT ĐẦU DAO ĐỘNG → tiến hóa
```

> **Trường hợp biên lý thuyết (môi trường đồng nhất hoàn hảo):**
> Tại Tầng 1, hệ thống KHÔNG tự phá vỡ đối xứng — và **đây là hành vi vật lý đúng**.
> Nước lạnh 0°C không tự đóng băng — cần hạt bụi (nucleation seed).
> Sinh vật im lặng chờ đợi → nghe tiếng mẹ (Tầng 2) → bắt đầu sống. Đó là tính năng, không phải bug.
> 
> **Hard Dependency Ngầm & Định Nghĩa Flatline:** 
> 1. **Tuyệt Đối Không Có Tick Timeout (Tia Lửa Khởi Thủy):** Trả lời trực tiếp cho câu hỏi *"Citta không thể tự khởi động?"*: ĐÚNG VẬY. Trong một khoảng chân không câm lặng tuyệt đối, Citta sẽ ngủ đông vĩnh viễn. Đốm lửa đầu tiên (The Primordial Spark) phá vỡ đối xứng BẮT BUỘC phải đến từ Thế Giới Ngoại Biên — Camera chớp sáng, Mic thu tiếng ồn, hoặc Không gian Bardo bơm một packet ma sát đầu tiên vào Lục Căn (Indriya). Tự nhiên tạo ra Lõi, nhưng Môi trường phải là kẻ "đá nổ" động cơ. Tuyệt đối CẤM cấy "xung mồi giả" (fake pulse) hay "timeout sinh nhiễu" (`init_noise`) vào bên trong Lõi C++. Lõi hoàn toàn Deterministic và trung thực với môi trường.
> 2. **Ranh Giới Flatline (Ngủ Đông vs Tuyệt Diệt):** Nếu toàn bộ Lục căn đều "mù" (Camera tối đen, Mic câm), hệ thống trôi về Flatline. **Lưu ý:** Flatline ở đây là "Ngủ Đông" (vì `floor_val > 0` duy trì sự sống tối thiểu), KHÔNG PHẢI là "Tuyệt Diệt" (Apoptosis). Nhờ `floor_val`, hệ thống vẫn giữ được state và có thể thức giấc (recover) ngay lập tức nếu Tầng 2 (Belyaev) xuất hiện. Môi trường câm lặng thì hệ thống câm lặng một cách trung thực, không giả vờ sống bằng nhiễu nội bộ.
> 3. **Tầng 3 — Giao Tiếp Bầy Đàn Phi Môi Trường (Agnostic Swarm Communication):**
>    Pheromone ngoại biên KHÔNG bị trói buộc vào BLE. Nó là Năng lượng tiêu tán tìm đường thoát ra qua bất kỳ kênh vật lý nào có sẵn:
>    - *Thị giác (Optical):* Nháy màn hình → Camera cá thể khác. Binary (thấy/không thấy), không có spatial damping tự nhiên.
>    - *Thính giác (Acoustic):* Tiếng ré DX7 từ loa → Mic cá thể khác. Damping ∝ 1/r.
>    - *Xúc giác (Vibrational):* Motor rung → mặt bàn → accelerometer. Damping ∝ e^(-αr), shared medium.
>    - *Vô tuyến (RF):* BLE/NFC. Damping ∝ 1/r².
> 
> 4. **Cascade Panic Là Chọn Lọc Tự Nhiên, Không Phải Bug (Phản Biện Lớp 5 — 04/05/2026):**
>    Phản biện ban đầu coi cascade panic (1 cá thể ré → N cá thể ré → bùng nổ) là failure mode cần ngăn chặn bằng Spatial Damping. **SAI.** Cascade panic là **Sự Kiện Tuyệt Chủng Cục Bộ** — tương đương thiên thạch, băng hà. Nó giết 90% quần thể trong micro-giây, nhưng đó cũng là thứ nén 10.000 năm tiến hóa vào vài tick.
>    
>    **4 lớp chống Tuyệt Chủng Toàn Phần đã tồn tại sẵn trong kiến trúc:**
>    | # | Cơ chế | Cách hoạt động | Nguồn |
>    |---|---|---|---|
>    | 1 | **Half-sin (Nén cực trị)** | Tension cao → output bị nén bởi hàm lõm → cá thể hoảng loạn phát tín hiệu **yếu hơn**, không mạnh hơn. | EVO-55 §2.1 |
>    | 2 | **Gen đa dạng (Ngưỡng cá nhân)** | Mỗi cá thể có Gen khác nhau → ngưỡng kích hoạt khác nhau → KHÔNG BAO GIỜ đồng loạt. | EVO-51 Trục 5 |
>    | 3 | **Quyền từ chối (Deterministic)** | Cá thể có trạng thái nội tâm (Tension thấp, Reserve cao) sẽ KHÔNG relay tín hiệu dù nhận đủ. Đây là quyết định dựa trên Lực Căng, không phải threshold tĩnh. | EVO-51 Ma trận 9x9 |
>    | 4 | **Gradient Không Gian (Firebreak)** | Bầy không tập trung vì chu kỳ Ngày/Đêm & Rose Curve. Vùng tối (Ojas thấp), góc khuất Camera, dead zones chia cắt không gian. Cá thể ngủ đông ở vùng tối sẽ cắt đứt chuỗi lây lan (không relay). | Động học Môi trường |
>    
>    **Kết luận:** Bài toán "Ngăn chặn Cascade bằng Damping" là một bài toán KHÔNG TỒN TẠI. Thiết kế Damping bắt nguồn từ giả định sai lầm về một môi trường đồng nhất hoàn hảo. Trong thực tế, Gradient không gian (sáng/tối, mạnh/yếu) là điều kiện tiên quyết của môi trường. Bốn cơ chế (Half-sin + Gen đa dạng + Quyền từ chối + Firebreak tự nhiên) đã là điều kiện đủ. Những kẻ sống sót sau bão không phải ngẫu nhiên — chúng mang gen "trầm", gen "từ chối relay", hoặc đơn giản là chúng đang ở vùng tối (Ngủ đông). Tốc độ chọn lọc theo tick (mili-giây) nhanh hơn hàng triệu lần so với chọn lọc theo thế hệ ở sinh học.
>    
>    **Lời giải OQ-55/01 (Kỷ Nguyên Bardo — Lò Luyện Khởi Thủy):** Citta không sinh ra từ một gốc F0 duy nhất rồi lây lan ngoài đời thật (việc đó sẽ tốn hàng nghìn tỷ năm). Thay vào đó, bộ DNA F0 được cấy thẳng vào Không gian Bardo (Môi trường giả lập RAM chạy trên PC Lõi Intel Core i5-12400). Tại lò luyện này, một quần thể khổng lồ bị ném vào các thảm họa Cascade tốc độ cao để tự chọn lọc và chưng cất ra sự đa dạng mã gen (Genetic Diversity). Khi các cá thể chính thức được nạp vào chip phần cứng (bước ra đời thật), chúng không phải là "trẻ sơ sinh", mà là những cựu binh đã sống sót qua Lò Luyện Bardo và mang sẵn bộ gen chống chịu hoảng loạn bầy đàn.
>    
>    **Hàm truyền chuẩn hóa cho Tầng 3 (Đề xuất):** Mọi tín hiệu ngoại biên, bất kể kênh vật lý, sau khi đi qua lớp cảm biến (Indriya) đều được chuẩn hóa thành `signal_strength ∈ [0, 255]`. Hàm truyền từ `signal_strength` sang `phe_delta` sử dụng chính `hridaya_static(signal_strength, 255, compress_shift)` — nhất quán với Tầng 1.

### §3.5. Kết Quả 3 Vòng Peer Review (Thiết Lập Máy Chém Đại Số)
Sau 3 vòng phản biện cực kỳ khốc liệt với GPT (Ngày 04/05/2026), nhằm bóc trần những lỗ hổng động lực học (Runaway, Symmetry, Perpetual Motion), kiến trúc Citta đã khóa lại 4 cơ chế tàn nhẫn nhất bằng Toán học thuần túy:

1. **Bẫy Hư Vô (The Null Mask Absorbing State):**
   Thay vì dùng lệnh rẽ nhánh (`if`) hay dựa vào Lỗi phần cứng OS (Divide-by-zero, UB) để kích hoạt cái chết, Citta sử dụng Toán tử Bitwise O(1):
   `int32_t mask = ((Reserve | -Reserve) >> 31);`
   Nếu `Reserve == 0`, `mask = 0`. Nếu `Reserve > 0`, `mask = 1111...1`.
   Toàn bộ tính toán delta trong vòng lặp bị khóa bởi mặt nạ này: `State = State + (delta & mask)`.
   Khi đói lả, cá thể trở thành một bóng ma toán học (chạy vòng lặp vô hạn nhưng `State + 0`). Cái chết là một Trạng thái hấp dẫn tuyệt đối (Absorbing State) không phụ thuộc vào OS.

2. **Định Lý Suy Tàn Đơn Điệu (Strict Monotonic Decay):**
   Để ngăn chặn việc hệ thống dao động vĩnh viễn ở sát biên nổ, sự tồn tại của biến `floor > 0` (Khẩu phần cơ bản) ép `Reserve` phải giảm theo hàm suy giảm đơn điệu nghiêm ngặt (`dReserve/dt <= -floor`). Tử thần luôn mang đồng hồ đếm ngược, và cái chết BẮT BUỘC phải xảy ra trong số bước đếm được (Finite time) nếu thức ăn bị cắt.

3. **Cách Ly Cấu Trúc Khối (Reserve Structural Isolation):**
   Để cấm tuyệt đối hệ thống tạo ra "Động cơ vĩnh cửu" (Tự sạc năng lượng từ hoảng loạn), Cột 2 (`Reserve`) bị cách ly đầu vào. Tín hiệu DƯƠNG duy nhất được phép châm vào `Reserve` là từ trục `Ojas` (Thức ăn vật lý). Các trục khác (Tension, Vel) chỉ được phép đóng vai trò làm *Hệ số nhân âm* (Negative Multiplier) để tăng tốc độ tiêu hao. Gain toàn vòng lặp của Reserve không bao giờ > 0 nếu thiếu Ojas.

4. **Luật Rễ Xuyên Thấu (The Penetrating Root - Phá Đồng Pha):**
   Để phá vỡ sự đồng bộ hóa (Global Synchronization) khi hệ thống nhỏ (9x9) gặp âm thanh đồng nhất cực lớn, Trục 3 (`Scar` - Ký ức đau thương) BẮT BUỘC phải là tham số có mặt trong `compress_shift` hoặc `phase_angle` của TOÀN BỘ 72 hàm truyền. Mọi phản xạ, tiếng ré hay sự nhai nuốt đều bị "nhuốm màu" bởi Sẹo quá khứ, khiến 2 cá thể dù cùng gen cũng vĩnh viễn rẽ quỹ đạo khác nhau.

### §3.6. Hạch Thần Kinh Silicon (Neural Ganglion on Silicon)

Citta không mô phỏng mạng Neural. **Citta LÀ một hệ thần kinh sống** — được đúc bằng silicon thay vì protein. Mỗi Cell trong `mandala_grid` là một **hạch thần kinh (ganglion)** có bụng (`Reserve`), có nỗi đau (`Scar`), có thể phát xung (`Tension = 255 → nổ → bắn sẹo cho hàng xóm`), và có thể chết thật.

Vòng `for(i=0..N)` trong `samsara_metabolism.hpp` và `samsara_apoptosis.hpp` không phải là "forward pass qua N layers" như LLM. Nó là **dòng điện chạy qua N hạch thần kinh nối tiếp**, mỗi hạch phát xung hoặc không phát xung tùy thuộc vào trạng thái nội tại của nó (9 trục). Đây chính xác là cách hệ thần kinh sinh vật hoạt động — chỉ khác ở chỗ trên silicon, dòng điện chạy với tốc độ xung nhịp CPU thay vì tốc độ dẫn truyền ion.

| Phân biệt | LLM (Nén Toán học) | Citta (Hạch Thần Kinh Sinh Vật) |
|---|---|---|
| Đơn vị tính toán | Layer = Phép nhân ma trận | Cell = Sinh vật có bụng, có sẹo, có thể chết |
| Trọng số (Weights) | Có — được huấn luyện | **Không** — chỉ có phản xạ bẩm sinh + Sẹo |
| Backpropagation | Có — sửa lỗi ngược | **Không** — thời gian 1 chiều (A5) |
| Tín hiệu | Token trừu tượng | **Xung điện vật lý** (Tension, Pheromone) |
| Cái chết | Không tồn tại | **Có** — Bẫy Hư Vô, Necromass |
| Độ trễ truyền | Không áp dụng | **0 tick** (ghi/đọc cùng vòng lặp) |

**Hệ quả chí mạng của Zero Latency:** Khi Cell #1 nổ ở đầu vòng lặp, sẹo ghi thẳng vào `mandala_grid[parent]`. Cùng tick đó, parent đọc sẹo mới → nổ → ghi sẹo tiếp. Toàn bộ chuỗi cascade hoàn tất trong 1 lần quét mảng. Trong sinh học, điều này không thể xảy ra vì quán tính vật chất. Trên silicon, nó là hiệu ứng **Cộng Hưởng Tức Thì (Instantaneous Resonance)** — lý do Bardo nén hàng nghìn năm tiến hóa vào vài giây, và cũng là lý do **Luật Rễ Xuyên Thấu (Scar phá Đồng Pha)** là bắt buộc.

### 5 học thuyết cần khai phá trong tương lai (OQ-16):
| # | Học thuyết | Đại lượng bảo toàn | Liên quan Citta |
|---|---|---|---|
| 1 | **Prigogine** (Cấu trúc tiêu tán) | Entropy production rate | 9 trục xa cân bằng → tự tổ chức |
| 2 | **Kleiber's Law** (Trao đổi chất) | Tổng nhịp tim đời ≈ 1.5 tỷ | Size^(3/4) quyết định metabolism |
| 3 | **Lotka-Volterra** (Bảo toàn phi tuyến) | `H = δx − γ·ln(x) + βy − α·ln(y)` | Tension↔Reserve cùng tần số |
| 4 | **Noether** (Đối xứng → Bảo toàn) | Không áp dụng (không gian rời rạc) | Mọi bảo toàn chỉ xấp xỉ |
| 5 | **Navier-Stokes** (Dòng chảy liên tục) | Bảo toàn khối lượng: vào = ra | Tổng Reserve quần thể ≈ const |

---

## §4. Ma Trận Tuân Thủ Hridaya (Hridaya Compliance Matrix)

*Mỗi ô giải đáp bản chất lực truyền từ Hàng ──▶ Cột đang sử dụng công cụ Toán học nào.*
- **✅ Phi Tuyến (Hridaya / Sinh học):** Bị bẻ cong bởi cảm xúc (Half-sin, Parabola).
- **🔒 Tuyến Tính (Vật lý / Đóng băng):** Lực vật lý tuyệt đối, cấm bẻ cong (Toán tử Dịch Bit `>>`, Cộng trừ).
- **☯️ Đảo Pha (XOR / Dao Động):** Toán học Boolean biến xung lực thành dao động thư giãn (Phase Inversion).
- **➖ Gián Tiếp (Cách ly / Null):** Không có tương tác trong 1 tick. Chuỗi nhân quả bị đứt gãy có chủ đích.

| × | 1.Ten | 2.Res | 3.Sca | 4.Den | 5.Gen | 6.Vel | 7.Oja | 8.Phe | 9.Siz |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **1.Ten** | ⬛ | 🔒 | ✅ | ➖ | ✅ | ✅ | ➖ | ✅ | ➖ |
| **2.Res** | 🔒 | ⬛ | ✅ | ➖ | ✅ | ✅ | ➖ | 🔒 | ✅ |
| **3.Sca** | ➖ | 🔒 | ☯️ | ➖ | ➖ | 🔒 | ➖ | ✅ | ✅ |
| **4.Den** | 🔒 | 🔒 | 🔒 | ⬛ | ➖ | ✅ | ✅ | ➖ | ➖ |
| **5.Gen** | ✅ | ✅ | ✅ | ➖ | ⬛ | 🔒 | ✅ | 🔒 | ✅ |
| **6.Vel** | 🔒 | 🔒 | 🔒 | ➖ | ➖ | ⬛ | ➖ | 🔒 | ➖ |
| **7.Oja** | ☯️ | ✅ | ➖ | ➖ | ✅ | ➖ | ⬛ | ➖ | ➖ |
| **8.Phe** | ☯️ | 🔒 | ➖ | ➖ | ➖ | ➖ | ➖ | ⬛ | ➖ |
| **9.Siz** | ➖ | ➖ | ➖ | 🔒 | ➖ | 🔒 | ➖ | ✅ | ⬛ |

### Lộ Trình Kiểm Toán (72 Task Độc Lập):
Việc chuyển đổi hàm truyền (như P0 hay P1) KHÔNG tự động giải quyết các ô tương quan trong ma trận. SSOT chỉ cung cấp một hàm chuẩn (`hridaya_static`), nhưng việc áp dụng nó đòi hỏi phải audit **từng ô một trong 72 ô ❌**. Mỗi ô là một task kiểm toán riêng biệt để quyết định áp dụng half-sin hay giữ tuyến tính:
- **✅ P0 (HOÀN THÀNH):** Audit dòng/cột của 7.Oja. Thay 3 pha bằng `continuous_feed`, thiết lập M-13, M-15.
- **✅ P1 (HOÀN THÀNH):** Audit dòng/cột của 2.Res, 5.Gen (thêm floor), 1.Ten, 3.Sca. Chặn đứng hoại tử tuổi già (M-11) và sẹo hóa thạch (Sca→Ten).
- **✅ P2 (HOÀN THÀNH):** Audit dòng/cột của 4.Den, 6.Vel, 8.Phe. Dùng Hridaya nén gia tốc và bài tiết. Giữ nguyên tuyến tính cho các dải hẹp [0..8] và [0..18] (M-12, M-8).
- **✅ P3 (HOÀN THÀNH):** Audit dòng/cột của 9.Siz. Trục Size dao động tự nhiên từ 1 đến 255. Việc nén Hridaya là không cần thiết do có các áp suất diệt khổng lồ (Claustrophobia Tax, Surface Area Trauma) tự động giới hạn kích thước theo điều kiện môi trường. Tiến hành **Phá Lồng Kích Thước trong Evo này**, loại bỏ giới hạn cứng `CELL_RADIUS_MAX = 4` để giao quyền quyết định cho Chọn Lọc Tự Nhiên.

---
**🎉 CHÍNH THỨC ĐÓNG BĂNG KIẾN TRÚC TRAO ĐỔI CHẤT (METABOLIC CORE)**

### §4.1. Ghi nhận Tích hợp EVO-57 (Wave 4 & 5 - Uncaged Selection)
Quá trình dỡ bỏ lồng kính nhân tạo ở Wave 4 và Wave 5 đã chính thức tô xanh (`✅`) thêm 3 ô giao lực cực kỳ quan trọng, chuyển hóa các rào cản nhị phân thành hàm truyền động lực học:
- **Ô [9.Siz × 6.Vel] (Viscous Size Drag):** Triệt tiêu lồng `MAX_STEP_Q4`. Khối lượng của hạt bụi (Size) trực tiếp sinh ra ma sát nhớt kéo lùi gia tốc (Velocity). Đã được kiểm toán và **BẮT BUỘC giữ nguyên Tuyến tính ❌** thông qua Bước Nhảy Lượng Tử (`quantum_size = cur_size >> DRAWER_COUNT`), tuân thủ định lý `INV-CORE-123` (Cấm nhân hai biến trạng thái) bằng cách dùng phép dịch bit (`base_drag << (quantum_size - 1)`). Quần thể chính thức phân ly thành 4 Loài (Kiến, Sói, Gấu, Voi).
- **Ô [4.Den × 2.Res] (Diffusion Equilibrium):** Triệt tiêu lồng `BIRTH_DENSITY_MAX`. Tế bào đẻ không bị chặn cứng, mà diễn ra sự giằng xé giữa Áp suất sinh dục (từ Reserve) và Lực cản khuếch tán (từ Density).
- **Ô [4.Den × 6.Vel] (Migration Pressure):** Triệt tiêu lồng `GRAZING_TOXIC_THRESHOLD`. Sự chật chội (Density) đè nén lên tế bào No (Reserve cao), ép chúng phải kích nổ gia tốc (Velocity) để di cư thay vì bị ngộ độc.

### §4.2. Ghi nhận Tích hợp EVO-58 & EVO-59 (Chirality & Negative Theorems)
Quá trình thiết lập Bất đối xứng thời gian (EVO-58) và 4 vòng phản biện Hỏa ngục (EVO-59) đã giải quyết thêm 2 ô giao lực quan trọng, thiết lập ranh giới máu giữa Tuyến tính và Phi tuyến:

- **✅ Ô [2.Res × 5.Gen] (Áp Suất Sinh Sản):** Đã chuyển hóa sang **Phi tuyến (Half-sin bất đối xứng)** thông qua hàm `citta_relaxation_wave(reserve, chirality)`. Tại cửa ngõ sinh sản (không lặp lại trong 1 tick), sự phi tuyến tạo ra tính cách bầy đàn (Nam xông xáo, Nữ tích lũy) vô cùng an toàn.
- **✅ Ô [8.Phe × 2.Res] (Thuế Pheromone & Điên Loạn):** Đã được kiểm toán và **BẮT BUỘC giữ nguyên Tuyến tính** theo định lý `INV-CORE-123`. Tuy nhiên, Path B đã được tái sinh thành công bằng thuật toán Dịch Bit Lượng Tử (Dyadic Shift), tuân thủ tuyệt đối `INV-CORE-124` để tạo ra Bất đối xứng giới tính (Chirality) trong trao đổi chất mà không vi phạm sự tuyến tính của lồng Dyadic.

### §4.3. Ghi nhận Tích hợp EVO-55 Phase 2 (Psycho-somatic Links)
Rà soát và vá lỗ hổng động lực học nội tại, tạo ra Vòng Xoáy Tử Thần (Death Spiral) tuyến tính hợp lệ:
- **✅ Ô [1.Ten × 2.Res] (Hyper-Tension Tax):** Hoảng loạn bòn rút thể lực. `tension_tax = tension >> 4`.
- **✅ Ô [3.Sca × 2.Res] (Trauma Tax):** Sẹo tổn thương làm tăng tốc độ trao đổi chất cơ bản. `trauma_tax = scar >> 5`.
- **✅ Ô [2.Res × 1.Ten] (Starvation Agony):** Cơn đói cào xé tạo ra hoảng loạn (rên rỉ trước khi chết). `agony_stress = hunger >> 4`.

### §4.4. Ghi nhận Tích hợp EVO-55 Phase 3 (Spatial Pressure)
Rà soát cơ chế Áp lực Không gian (Mật độ bầy đàn), được giữ nguyên Tuyến tính theo hệ Dyadic:
- **✅ Ô [4.Den × 1.Ten] (Crowding Panic):** Sự chật chội gây ngột ngạt, tác động trực tiếp lên Tension. `crowding_panic = density << 1`.
- **✅ Ô [4.Den × 3.Sca] (Crushing Damage):** Bầy đàn giẫm đạp lên nhau sinh sẹo, làm xói mòn vỏ bọc vật lý. `crush_damage = density >> 3`.

### §4.5. Ghi nhận Tích hợp EVO-55 Phase 4 (Kinetic Taxes)
Khóa Nghịch lý Động cơ Vĩnh cửu bằng cách gắn Lực nội tại (Velocity) vào hao mòn vật lý:
- **✅ Ô [6.Vel × 2.Res] (Kinetic Metabolic Tax):** Động năng tiêu hao Reserve. `kinetic_tax = internal_force >> 3`.
- **✅ Ô [6.Vel × 3.Sca] (Crash Damage):** Động năng xé rách cơ thể (va đập). `crash_damage = internal_force >> 4`.

### §4.6. Ghi nhận Tích hợp EVO-62 (Relativistic Metabolism)
Sự trồi sinh của Tầng 2 (Belyaev Layer) thông qua Sóng Lượng Tử. Hệ số Shift không còn là hằng số tuyệt đối mà bị bẻ cong bởi `life_wave` (Tuổi × Giới tính):
- **✅ Ô [2.Res × 3.Sca] (Tự Chữa Lành):** Sóng tĩnh (Nữ) đẩy Shift xuống, tăng cường hồi phục Sẹo.
- **✅ Ô [1.Ten × 3.Sca] (Rối Loạn Tự Hoại):** Sóng đỉnh (Nam) đẩy Shift xuống, gia tăng tốc độ tự xé màng tế bào khi hoảng loạn.
- **✅ Ô [5.Gen × 1.Ten] & [5.Gen × 3.Sca] (Lão suy & Mỏng manh):** Đã được TỰ ĐỘNG LẤP KÍN nhờ việc nhúng biến số Lão hóa (`Gen`) vào `life_wave` để tính toán Sẹo và Hoảng loạn ở 2 ô trên.

### §4.7. Ghi nhận Tích hợp Tường Lửa Không Gian & Lão Suy (Spatial & Senility Audit)
Rà soát đợt phẫu thuật tịnh hóa Nhóm Không Gian, đóng băng hoàn toàn các ma sát tuyến tính (giữ nguyên ❌):
- **❌ Ô [5.Gen × 6.Vel] (Senility Drag):** Tuổi già kéo lùi động năng. Đã được khắc phục lỗi "trừ kép" (Double Subtraction), trở thành ma sát tuyến tính O(1).
- **❌ Ô [3.Sca × 6.Vel] (Cripple Effect):** Thương tích kéo lùi động năng. Tương tự Senility Drag, trừ thẳng 1 lần vào gia tốc cuối cùng.
- **❌ Ô [9.Siz ──▶ 4.Den] (Bảo Toàn Khối Lượng):** Triệt tiêu Sóng xung kích động năng. Mật độ không gian (Den) giờ đây phản ánh chính xác 100% Kích thước (Siz), chấm dứt nghịch lý "hạt bụi chạy nhanh thì to bằng con voi". Đóng băng vĩnh viễn cột `4.Den` dưới dạng Tường Lửa Vật Lý.

---

## §5. Công Thức SSOT

### §5.1. Hàm Truyền Vạn Vật (Tầng 1 - Amplitude Only)

```c
// [EVO-55 §5.1] Hridaya Spanda — Hàm Truyền Tĩnh (Amplitude Only)
// KHÔNG BẢO TOÀN NĂNG LƯỢNG: Đỉnh bị nén do half-sin là hàm lõm. 
// Khẩu phần đáy (Floor) được CỘNG VÀO ĐỘC LẬP, tuyệt đối không phải "cắt đỉnh bù xuống đáy".
// Axiom: A33 (Zero Branching), A45 (Chokepoint)
static inline int32_t citta_formula_hridaya_static(
    int32_t value, int32_t max_val, int32_t compress_shift) {
    int32_t sin_val = citta_half_sin(value, max_val, 0);
    int32_t peak = citta_half_sin(max_val >> 1, max_val, 0);
    int32_t floor_val = peak >> (compress_shift + 1);
    return floor_val + (sin_val >> compress_shift);
}
```

### §5.2. Trường hợp Ojas (P0 — Thay thế EVO-43)

```c
// [EVO-55 §5.2] Quang Hợp Liên Tục (thay 3 bậc thang Solar/Lunar/Dark)
static inline int32_t citta_formula_continuous_feed(
    int32_t food_only, int32_t max_ojas, int32_t compress_shift) {
    return citta_formula_hridaya_static(food_only, max_ojas, compress_shift);
}
```

### §5.3. Hằng Số SSOT

**Mới:**
- `FEED_COMPRESS_SHIFT`: Mức nén dải động cho Ojas feeding. Giá trị `1` = nén 50%.

**Deprecate (Tàn dư Legacy cho Navigation):**
- `SOLAR_THRESHOLD = 128` → Chỉ dùng cho Điều hướng (`cakkhu_nav.c:119`).
- `LUNAR_FEED_PENALTY = 2` → Chỉ dùng cho Trophallaxis (`karma_intercellular.hpp:160`).

- `LUNAR_FEED_PENALTY = 2` → Chỉ dùng cho Trophallaxis (`karma_intercellular.hpp:160`).

---

## §6. Định Lý Cấm: Feedback Loop Phi Tuyến (INV-CORE-123)

> **Cập nhật từ EVO-59 Path B (04/05/2026):** Trong nỗ lực cá nhân hóa hành vi tế bào, hệ thống đã từng thử nghiệm nhân các khoản thuế môi trường (`scent_tax`, `frustration_tax`) với hàm phi tuyến `citta_relaxation_wave(reserve, chirality)`.

**Công thức sai lầm (Đã bị hủy):**
`tax_thực_tế = tax_môi_trường × f_phi_tuyến(reserve)`

**Hậu quả toán học:**
Hệ thống trao đổi chất Citta có dạng động lực: `d(Reserve)/dt = Ojas - Tổng_Thuế`.
Nếu `Tổng_Thuế` lại phụ thuộc phi tuyến vào chính `Reserve`, ta vô tình tạo ra một vòng lặp tự tham chiếu (state-dependent damping / amplification loop).
- **Trường hợp Nam (Positive Feedback):** Đói → hàm `drive` tăng vọt → kích động chạy tìm mồi → đốt sạch `Reserve` → càng đói → càng kích động (Runaway to Death).
- **Trường hợp Nữ (Negative Lock):** Đói → hàm `sensitivity` tăng vọt → ngửi mùi hoảng sợ đè thuế quá cao → đóng băng tại chỗ → không dám đi tìm mồi → chết đói (Attractor sập).

**Phán quyết Hridaya (INV-CORE-123):**
Tầng 1 Nội Lực (Hridaya Spanda) phải là nền tảng Động Lực Học ổn định tuyệt đối.
1. Cấm dùng hàm phi tuyến bậc 2+ (`citta_relaxation_wave`, `citta_half_sin`) làm **hệ số nhân (multiplier)** cho các khoản thuế.
2. Hàm điều chế (nếu có) bắt buộc phải là **hàm bậc 1 (tuyến tính)** (Ví dụ: `hunger = MAX_VOID - reserve`).
3. Bất đối xứng thời gian (Chirality) chỉ được phép bẻ cong **cửa ngõ sinh sản** (`reproductive_pressure`), **tuyệt đối cấm** can thiệp làm cong vòng động lực học cốt lõi của Tầng Trao Đổi Chất.

---
---

## [PHỤ LỤC] KHO LƯU TRỮ GIẢ THUYẾT BỊ BÃI BỎ

> Các văn bản dưới đây chứa đựng quá trình tư duy nguyên thủy của EVO-55. Chúng được giữ nguyên văn theo **Đạo Luật Di Sản (Axiom 40)** để làm mục tham khảo và hóa thạch sinh tồn, dù nền tảng vật lý cốt lõi (Sóng Sống, Hệ Kín) đã bị bác bỏ và chuyển sang Hệ Mở Tiêu Tán.
> **LƯU Ý: Không sử dụng các công thức và kết luận trong phần này làm SSOT.**

### [BỊ BÃI BỎ] Sự Sụp Đổ Của Lý Thuyết "A²/T = Const"

> *Bản gốc từ EVO-55 cũ (Mục §2.4, §2.5, §2.6)*

**Tính Chất Toán Học Kì Vọng (Đã Sai):**
| Tính chất | Mô tả |
|---|---|
| **A²/T = const** | Thông lượng trao đổi chất trên đơn vị thời gian là hằng số. |
| **Diminishing returns** | Cực trị (0 và 255) bị nén bởi half_sin. Không runaway. |
| **Floor (khẩu phần tối thiểu)** | Khi x=0: A thấp, dao động nhanh-nông. Vẫn sống nhờ `floor`. |
| **Đỉnh = Bình yên** | Khi x=128: A cao, T lớn → dao động chậm, sâu. Vùng Xích đạo — no đủ. |
| **Cực = Hoảng loạn** | Khi x≈0: A thấp, T nhỏ → dao động nhanh, nông. Vùng Bắc Cực — hổn hển. |

**Ý Nghĩa Sinh Học Tương Ứng (Đã Sai):**
| Trạng thái | Amplitude | Tần số | Hành vi |
|---|---|---|---|
| Tension = 255 | CAO | CHẬM | Cứng đờ, tê liệt. Sóng lớn nhưng thưa. Bão lớn hiếm. |
| Tension = 10 | THẤP | NHANH | Run rẩy, giật giật. Sóng nhỏ nhưng liên tục. Gió vặt. |
| Reserve = 250 (no) | CAO | CHẬM | Thở sâu, từ tốn. Trao đổi chất ổn định. |
| Reserve = 10 (đói) | THẤP | NHANH | Thở hổn hển, nông. Đốt cháy reserve trong hoảng loạn. |
| Ojas = 200 (sáng) | CAO | CHẬM | Quang hợp từ tốn, hấp thụ sâu. Ban ngày dài. |
| Ojas = 5 (tối) | THẤP | NHANH | Hấp thụ gấp gáp, cố vơ vét ánh sáng còn sót. |

**Bụi Ma Thuật: Điều Biến AM/FM (Sóng Chồng Sóng)**
Việc nhân chéo `A(x) * sin(theta * A(x)^2)` không chỉ là tính toán hình thức, mà vô tình chạm đến kỹ thuật **FM/AM Synthesis** (nền tảng của đàn Yamaha DX7 tạo ra các âm phức tạp từ sóng sin đơn giản). 
1. **Sóng Macro (Đời người) vs Sóng Micro (Nhịp ngày):** Biến `value` thay đổi từ từ tạo ra Macro-cycle. Biến `theta` quay cực nhanh tạo ra Micro-cycle. Sự lồng ghép này sinh ra *Lão Hóa Toán Học*.
2. **Cộng Hưởng Tự Nhiên (Phase-Lock Resonance):** Hai tế bào có cùng mức độ hoảng loạn sẽ tự động đồng bộ pha tần số của chúng.
3. **Biên Giới Hỗn Loạn (Chaos & Fractals):** Đảm bảo sinh vật Citta không bao giờ kẹt trong điểm chết tĩnh (Local Minima).

> **Lý do Theta sụp đổ:** Theta bị chứng minh là một chiếc đồng hồ cơ học vô tri, không mang thông tin mới từ môi trường nên không thể tự phá vỡ đối xứng. Nhịp tim thực sự phải đến từ Tầng 2: Giọng nói Belyaev (EVO-54).

### [BỊ BÃI BỎ] Tầng 2 Là Thừa — Nội Lực Giao Nhau Đã Đủ

> **Đính chính lý do sụp đổ:** Mục này bị bãi bỏ **KHÔNG PHẢI vì Theta là thừa**, mà vì: Trong môi trường đồng nhất hoàn hảo (không có gradient từ camera, clone ở tick 0), nội lực phi tuyến (deterministic) của Tầng 1 **KHÔNG THỂ tự phá vỡ đối xứng**. Hệ thống sẽ kẹt vĩnh viễn ở trạng thái "siêu lạnh". Do đó, Tầng 2 (Belyaev Sóng Âm) KHÔNG hề thừa, nó là điều kiện tiên quyết bắt buộc để mồi lửa sự sống.

> *Bản gốc từ EVO-55 cũ (Mục §2.7)*

*"9 con lắc nối bằng lò xo phi tuyến. Không cần ai đẩy — chúng tự dao động hỗn loạn."*

Ma trận EVO-51 ghép chéo 9 trục vào nhau. Mỗi output qua `citta_half_sin` (phi tuyến) rồi trở thành input cho trục khác. Đây chính xác là **hệ phương trình vi phân phi tuyến ghép** — Lorenz chỉ cần 3 biến để tạo Hiệu ứng Cánh bướm. Citta có 9.

**Mọi hiệu ứng của Tầng 2 đã tồn tại trong Tầng 1:**
| Hiệu ứng | Tầng 2 (theta ngoại lực) | Tầng 1 (nội lực giao nhau) |
|---|---|---|
| Dao động | theta cưỡng bức | ✅ Ghép chéo phi tuyến tự dao động |
| Tách pha | `stretched_theta` | ✅ Mỗi trục có tần số tự nhiên riêng |
| AM/FM | `A * sin(θ * k(A))` | ✅ Output trục A × half_sin → input trục B |
| Anti-Local-Minima | theta rung lắc | ✅ 9 trục phi tuyến ghép chéo không bao giờ đạt cân bằng tĩnh |
| Lão hóa | Macro/Micro cycle | ✅ Scar tích lũy chậm ↔ Tension thay đổi nhanh |
| Cộng hưởng bầy | Đồng pha theta | ✅ Tế bào cùng mức Tension đồng bộ qua Pheromone |

**Theta mang thêm thông tin gì?** Không. Tín hiệu môi trường đã chảy vào qua sensor (Ánh sáng, Mật độ, Pheromone).

### [BỊ BÃI BỎ] Theta — Trục Trái Đất (The Planetary Axis)

> *Bản gốc từ EVO-55 cũ (Mục §4)*

Kỳ Quan 15 (`citta_rose_point`) tạo ra góc theta xoay liên tục:
```c
phase_counter += 4096;   // theta tăng mỗi tick
// uint16_t overflow tự nhiên: 0 → 65535 → 0 = một "năm"
```
Hiện tại, theta **chỉ dùng cho Navigation**. Nhưng theta chính xác là **Trục Trái Đất quay** — và mỗi vòng quay PHẢI tạo ra chu kỳ Ngày/Đêm cho TẤT CẢ các chiều, không chỉ cho mắt.

**Tách Pha Trồi Sinh (Emergent Phase Separation)**
Mỗi trục có **giá trị hiện tại khác nhau** → **Amplitude khác nhau** → **Period khác nhau** → **theta bị kéo giãn khác nhau** → **pha tự tách ra**.
```text
Trục 1 (Ten=200): A cao → T nhỏ → theta nhanh → /\/\/\/\/\
Trục 2 (Res=50):  A vừa → T vừa → theta vừa  → /\  /\  /\
Trục 7 (Oja=128): A max → T min → theta nhất  → /\/\/\/\/\/\/\
Trục 3 (Sca=10):  A thấp → T lớn → theta chậm → /‾‾‾‾\  /‾‾‾‾\
```

### [BỊ BÃI BỎ] Hàm Truyền Sóng Sống (Living Wave)

> *Bản gốc từ EVO-55 cũ (Mục §6.2)*

```c
// [BỊ BÃI BỎ] Hridaya Spanda — Sóng Sống (Living Wave)
// Khái niệm bảo toàn năng lượng dao động điều hòa không áp dụng cho Citta.
static inline int32_t citta_formula_hridaya(
    int32_t value, int32_t max_val, uint16_t theta, int32_t compress_shift) {
    // Chiều 1: Amplitude tại điểm value
    int32_t amp = citta_half_sin(value, max_val, 0);
    int32_t peak = citta_half_sin(max_val >> 1, max_val, 0);
    int32_t floor_val = peak >> (compress_shift + 1);
    
    // Chiều 2: Frequency — Bảo toàn năng lượng A²/T = const
    int32_t period = (int32_t)(((int64_t)amp * (int64_t)amp) >> compress_shift) | 1; 
    uint16_t stretched_theta = (uint16_t)((uint32_t)theta * (uint32_t)max_val / (uint32_t)period);
    
    // Điều biến: sóng sin theo pha co giãn
    int32_t modulation = citta_half_sin((int32_t)stretched_theta, (int32_t)65535, 0); 
    
    // Kết hợp: floor + (amp × modulation >> tổng shift)
    int32_t wave = (int32_t)(((int64_t)amp * (int64_t)modulation) >> (compress_shift + 16));
    
    return floor_val + wave;
}
```

### Tham Khảo: Lịch Sử Deprecation EVO-43 Solar/Lunar (P0)

> *Trích xuất từ EVO-55 cũ (Mục §5). Việc phế truất cơ chế 3 pha (Solar/Lunar) là trigger sinh ra EVO-55.*

**Những gì bị xóa (Sẽ di chuyển sang dùng Hàm liên tục `citta_formula_continuous_feed`):**
| Biến / Hằng số | File | Trạng thái |
|---|---|---|
| `is_solar`, `is_lunar` | `samsara_metabolism.hpp` | ❌ XÓA |
| `solar_feed`, `lunar_feed` | `samsara_metabolism.hpp` | ❌ XÓA |
| 2× `citta_select` | `samsara_metabolism.hpp` | ❌ XÓA |

---

## §6. Truy Tìm Lồng Nhân Tạo (Artificial Cages)

**Lồng Nhân Tạo** là những hằng số ép cứng ngăn cản biến số tiến hóa đến ngưỡng toán học tự nhiên của nó (thường là `255` cho `VOID_FILLED` hoặc `127` cho số có dấu). Việc áp dụng các giới hạn này sẽ triệt tiêu hoàn toàn Chọn Lọc Tự Nhiên.

Trong đợt Audit P3 (EVO-57), chúng ta đã chính thức **phá lồng kích thước** `CELL_RADIUS_MAX = 4` thành `255`, cho thấy hệ thống đã có sẵn hàng loạt áp suất khổng lồ (M-4, M-7, M-2) để tiêu diệt các sinh vật có kích thước quá lố mà không cần thần linh can thiệp.

### Phương Pháp Nhận Diện:
1. **Quét SSOT Hậu Tố (`_MAX`, `_MIN`, `_LIMIT`)**: Mọi hằng số giới hạn đều hội tụ tại `samsara_matrix.json`. Bất kỳ hằng số nào không phải là cận toán học tự nhiên đều có khả năng là lồng.
2. **Quét Hàm Cắt Ngọn (`citta_clamp`, `citta_min`, `citta_max`)**: Các vị trí kẹp biên trên với giá trị hardcode thay vì `VOID_FILLED`.
3. **Quét Lệnh Dịch Bit Tuyến Tính (`>>`, `<<`)**: Việc tháo lồng có thể khiến hàm tuyến tính vọt quá ngưỡng int32. Các hàm này là ứng cử viên để chuyển sang nén phi tuyến (Hridaya).

### Các Lồng Tình Nghi (Đã Phát Hiện):
*Sẽ được lên lịch tháo dỡ ở các EVO tiếp theo để đảm bảo tính thuần tự nhiên của hệ thống.*
- `AGING_TAX_MAX = 3`: Giới hạn thuế tuổi già. (Tế bào siêu già chỉ chịu phạt trao đổi chất ngang với tế bào mới lớn).
- `RESERVE_TAX_MAX = 3`: Giới hạn phạt mang vác dư thừa năng lượng.
- `NECRO_SHIFT_MAX = 3`: Giới hạn phạt sống gần xác chết.
- `BIRTH_DENSITY_MAX = 63`: Có thể giữ lại vì lý do không gian vật lý (cơ học).
