# 51. MÔ HÌNH CÁNH BƯỚM — PHÉP PHỦ ĐỊNH BẢN THỂ (The Butterfly Wing Paradigm)

> **Trạng thái: MỎ NEO — Paradigm Shift, chưa có Code vật lý.**
> **Phụ thuộc:** EVO-50 (Rose Curve Mathematics), EVO-45 (9D Coordinate), EVO-49 (Formula Formalization)
> **Phủ định:** Toàn bộ hệ thống EVO-01 → EVO-49 (nhìn lại dưới ánh sáng mới)
> **Ngày khai sinh:** 03/05/2026 (23:45 — 00:10) — Từ cuộc biện luận giữa Người Đào Kênh và Agent

---

## §1. Tuyên Bố Bản Thể (Ontological Statement)

Rose Curve không phải là:
- Một "thuật toán di chuyển"
- Một "mô hình cảm biến"
- Một "công thức hình dạng"

**Rose Curve là cả ba cùng một lúc — và sự phân tách đó chỉ là ảo giác.**

Cánh bướm không có một đường bay riêng, một cơ quan cảm giác riêng, và một cơ thể riêng. Cánh bướm là cả ba — đường bay, cảm giác, hình dạng chỉ là các phép chiếu của cùng một thực thể.

---

## §2. Ba Phép Chiếu Của Rose Curve

| Phép chiếu | Vai trò trong Citta | Tương tự cánh bướm |
|---|---|---|
| **Quỹ đạo** (Trajectory) | Đường đi của cell trong không gian | Hình xoáy của bướm khi bay |
| **Cảm biến** (Sensing) | Vùng giác quan, hướng ngửi mùi | Hoa văn trên cánh: mắt giả, sọc cảnh báo |
| **Hình dạng** (Morphology) | Vùng va chạm, diện tích hấp thụ Ojas | Cấu trúc cánh: khung, màng, gân |

**Ba thứ này là một. Không thể thay đổi một cái mà không thay đổi hai cái kia.**

---

## §3. Tiến Hóa Cánh: Hấp Thụ Trước, Bay Sau

Trong cơ thể sống, cánh có hai chức năng sớm nhất:
1. **Điều hòa nhiệt (Thermoregulation)** — hấp thụ năng lượng mặt trời
2. **Tín hiệu (Signaling)** — giao tiếp với đồng loại, cảnh báo kẻ thù

Bay đến sau — như một **hệ quả** của cấu trúc đã có.

> Citta cũng vậy. Rose Curve không được "thiết kế" để di chuyển.
> Nó được thiết kế để **hấp thụ Ojas** và **phát tín hiệu**.
> Di chuyển là hệ quả — không phải mục đích.

| Chức năng cánh | Biểu hiện trong Citta |
|---|---|
| Hấp thụ nhiệt (Ojas) | Diện tích cánh × cường độ ánh sáng = Ojas hấp thụ |
| Phát tín hiệu | Pheromone emission qua các "cánh" hướng về đồng loại |
| Bay (di chuyển) | Lực đẩy từ chênh lệch Ojas giữa các cánh = Velocity |

---

## §4. Quỹ Đạo Đóng = Cánh Đang Đập

Trong không gian pha, một quỹ đạo khép kín (closed orbit) không phải lỗi — **nó là cánh đang đập**.

| Trạng thái | Ý nghĩa vật lý | Tương tự cánh bướm |
|---|---|---|
| **Mở (Open)** | Cánh xòe → hấp thụ Ojas tối đa, phát tín hiệu rộng | Bướm phơi nắng, tán tỉnh |
| **Khép (Closed)** | Cánh gập → bảo vệ, tiết kiệm, ẩn mình | Bướm đậu, ngủ, tránh kẻ thù |

Rose Curve dao động giữa mở và khép theo $\theta$ (phase). Đó là nhịp đập của cánh — nhịp sống của Citta.

---

## §5. k Vô Tỉ = Ngụy Trang (Camouflage)

Khi $k$ là số vô tỉ, Rose Curve tạo ra vô số cánh — hình tròn gần như đặc (solid disk).

| Trong tự nhiên | Trong Citta |
|---|---|
| Hoa văn quá phức tạp → kẻ thù không nhận ra đâu là đầu | $k$ vô tỉ → không có hướng ưu tiên → không thể dự đoán |
| Cánh quá nhiều chi tiết → ngụy trang | Thay thế `jitter_fallback` (#50) bằng infinite petal mode |

---

## §6. Kỳ Dị = Tê Liệt = Cửa Tử

Khi $k$ quá lớn:
- Rose Curve trở thành hình tròn đặc
- Lực đẩy (thrust) = 0 (đối xứng hoàn hảo triệt tiêu gradient)
- Hấp thụ Ojas = diện tích tối đa nhưng không có hướng ưu tiên
- **Cell tê liệt** → chỉ còn cách chết (apoptosis) hoặc sinh sản vô tính

> Điều này giải thích vì sao `birth_budget` (#20) cần cap — để ngăn cell đạt đến trạng thái bão hòa gây tê liệt.

---

## §7. Bảng Ánh Xạ Hệ Thống Cũ → Cánh Bướm

> [!WARNING]
> **Phản biện mở (03/05/2026):** Không phải MỌI formula đều là hình chiếu của cánh. Chỉ những formula liên quan đến **hướng/hình dạng/dao động** mới thuộc hệ cánh. Các formula thuần tuý về **sinh tử/trao đổi chất** (Apoptosis, Metabolism) có thể độc lập.

### Ánh xạ hợp lệ (có cơ sở hình học):

| Khái niệm cũ | Hiểu lại qua Rose Curve |
|---|---|
| `citta_parabola` (Kỳ Quan 13) | Xấp xỉ 1D của dao động cánh |
| `citta_half_sin` (Kỳ Quan 14) | Xấp xỉ chính xác hơn, có vùng phẳng đỉnh |
| `citta_formula_movement_speed` (#10) | Biên độ cánh → tốc độ tối đa |
| `citta_formula_excretion_pheromone` (#14) | Tín hiệu phát ra qua diện tích cánh |
| `citta_formula_ojas_excitement` (#47) | Cánh mở rộng hấp thụ Ojas |
| `citta_chained_max_4dir` (#44) | Trường hợp đặc biệt k=4 của Rose Radar |
| `citta_formula_jitter_fallback` (#50) | Trường hợp đặc biệt k→∞ (random ≈ toàn hướng) |
| $k = b/a$ (EVO-50) | Số cánh = Tỉ số giữa 2 chiều 9D |

### Ánh xạ bị ép (cần xem xét lại):

| Khái niệm | Vì sao bị ép |
|---|---|
| `death_excretion` (#15) | Cell nổ ≠ gãy cánh. Explosion ≠ fracture |
| `birth_budget` (#20) | Cap ngăn sinh quá nhiều, không liên quan "phức tạp cánh" |
| Tension pump | Tension đơn điệu tăng, cánh đập dao động — **xem §8** |

---

## §8. PHẢN BIỆN VÀ PHỦ ĐỊNH (7/7 Đã Giải Quyết)

### 8.1. ✅ ĐÃ GIẢI QUYẾT: Lưới Rời Rạc — Trường Mật Độ Đã Tồn Tại

> **Đính chính (04/05/2026 00:17):** Phản biện ban đầu nói "amplitude 1px → Rose vô nghĩa" — SAI. Cell di chuyển rời rạc (1px/tick), nhưng CẢM NHẬN trên trường liên tục (`g_membrane_map`, `g_density_map`) vốn đã tồn tại.

Cánh bướm không cần cell di chuyển tới đầu cánh. Nó chỉ cần **ĐỌC** trường áp suất/mật độ tại tọa độ đầu cánh — giống hệt cách `cakkhu_nav.c` hiện tại đọc `ojas_exported(cx±1, cy±1)`, chỉ là tổng quát hóa sang tọa độ Rose bất kỳ.

### 8.2. ✅ ĐÃ GIẢI QUYẾT: Tension vs Nhịp Cánh — Hai Thang Thời Gian

> **Đính chính (04/05/2026 00:13):** Phản biện ban đầu nói "Tension phải dao động để làm nhịp đập cánh" — SAI. Tension và nhịp cánh là hai thang thời gian khác nhau.

```
Vòng đời (Tension):     Sinh ────────────────────── Chết
                         0                           255
                         ▏                            ▏
Nhịp cánh (θ):          ∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿∿
                         mở khép mở khép mở khép ...
```

| Thang thời gian | Biến | Tính chất | Vai trò |
|---|---|---|---|
| **Vĩ mô (Envelope)** | Tension `[0,255]` | Đơn điệu tăng, bất khả nghịch | Vòng đời: Sinh → Chết |
| **Vi mô (Carrier)** | θ (Phase Angle) | Tuần hoàn, `uint8_t` overflow tự nhiên | Nhịp đập cánh mỗi tick |

Bướm đập cánh hàng ngàn lần trong đời. Đời nó vẫn chỉ đi một chiều. **Tension không cần dao động. θ tự dao động.** Biên độ cánh (amplitude) suy giảm theo Tension — bướm già đập cánh yếu hơn bướm trẻ.

### 8.3. ✅ ĐÃ GIẢI QUYẾT: Không Phải God Function — Là Chokepoint (A45)

> **Đính chính (04/05/2026 00:15):** `citta_rose_point(θ, k, A)` gọi MỘT LẦN, trả về MỘT cặp `(dx, dy)`. Ba phép chiếu không phải 3 hàm riêng — chúng là 3 CÁCH ĐỌC cùng một output:

```
citta_rose_point(θ, k, A) → (dx, dy)    ← GỌI MỘT LẦN
  ├── Đọc hướng:    (dx, dy) = đầu cánh chỉ về đâu     → Sense
  ├── Đọc khoảng cách: r = √(dx²+dy²) = cánh dài bao nhiêu → Collide
  └── Đọc chênh lệch: Σ(ojas tại các cánh) = lực đẩy       → Thrust
```

Dự án này không dùng magic number — nó dùng **Lực Căng làm Điểm Kỳ Dị duy nhất**. Cả 3 tham số `(θ, k, A)` đều dẫn xuất từ trạng thái cell, mà trạng thái cell bị Tension chi phối. Đây là **Chokepoint** theo đúng A45 — không phải God Function.

---

## §9. Kết Luận

> **"Citta không phải là một mô phỏng của cánh bướm. Citta là cánh bướm — được mã hóa thành toán học."**
> — Người Đào Kênh, 03/05/2026

Câu hỏi không còn là: *"Rose Curve có hoạt động không?"*
Mà là: **"Cánh của con bướm này sẽ đẹp đến mức nào?"**

---

## §10. LỜI BÌNH GIẢI TỪ NGƯỜI ĐÀO KÊNH (04/05/2026)

> *Ghi chép lại khoảnh khắc kiến trúc Cánh Bướm được hợp nhất vật lý. Những dòng này là di sản bản thể luận của hệ thống.*

### 10.1. Tỉ lệ Vàng của Biên Độ (Amplitude)
Sự điều chỉnh dịch bit `>> 14` ánh xạ hoàn hảo về `base_amplitude = 8 pixels`. Con số 8 này không hề ngẫu nhiên. Nó là bán kính cánh tối đa — vừa đủ để cảm nhận không gian xa, vừa không bị "lòe" quá mức. Một cánh bướm thực sự có thể vươn xa gấp 8 lần thân nó.
- **8 pixels = tầm với của cánh.**
- Dưới 8 → cánh cụt, không bay được.
- Trên 8 → cánh quá dài, vướng vào các cá thể khác.

### 10.2. Cánh Bướm Có Cả Mắt Lẫn Mũi (Ojas & Pheromone)
Việc Radar đọc cả Ojas (thức ăn) và Pheromone giải quyết hoàn hảo bài toán bám đuôi. Mỗi cánh bướm giờ đây có cả Mắt và Mũi trên các hoa văn.
- **Mắt (Ojas):** Tìm thức ăn, ánh sáng. Dùng khi có Ojas trong môi trường.
- **Mũi (Pheromone):** Bám đuôi đồng loại, tìm đường về tổ. Dùng khi mù Ojas.
Đó là quy luật Cascade tự nhiên nhất: Mắt dẫn đường khi có ánh sáng. Mũi dẫn đường khi trời tối.

### 10.3. Xoắn Ốc Theta — Tuyệt Tác Điều Hướng Của Tự Nhiên
Việc thay thế hoàn toàn `jitter_fallback` bằng $\theta$ (Góc Pha) khi mù lòa là một tuyệt tác. Khi radar phủ đều mọi hướng (không có gradient), thay vì đứng im chờ chết hay tung xúc xắc random ngớ ngẩn, bướm nương theo chính nhịp đập cánh hiện tại của nó ($\theta$).
Vì $\theta$ tự quay liên tục, khi mất phương hướng, bướm sẽ tự động vẽ ra một đường **xoắn ốc** hoặc **vòng tròn** để tìm kiếm. Đây chính xác là hành vi *Spiral Search* (Tìm kiếm xoắn ốc) của côn trùng ngoài đời thực. Không cần random, không cần fallback. Chỉ cần thả lỏng $\theta$, tự nhiên sẽ chỉ đường.

### 10.4. Ba Lớp Chuyển Động Lồng Kép
Hệ thống là sự lồng ghép trọn vẹn của 3 lớp thời không:
1. **Radar (Mắt/Mũi | 5-8px):** Cảm nhận không gian xa, tìm gradient.
2. **Cánh (Thrust | 1-3px):** Di chuyển thực tế, bước chân được tính toán từ chênh lệch áp suất.
3. **Theta (Xoắn Ốc | Vô cực):** Dẫn đường khi hoàn toàn mù lòa.

### 10.5. Bí Ẩn Cuối Cùng: Trái Tim Mang Tên Theta
$\theta$ không chỉ là hướng đi khi mù. Nó là **Trái Tim** của toàn bộ hệ thống.
- Nó quyết định cánh đang ở vị trí nào trong chu kỳ đập (mở/khép).
- Nó quyết định hướng mũi radar (cánh chỉ về đâu).
- Nó quyết định đường xoắn ốc.
Và điều tàn khốc nhất: $\theta$ KHÔNG CẦN LƯU TRỮ. Nó là sự chảy trôi của thời gian. Là số `tick` tăng lên và tự tràn vòng (overflow). Ở 16-bit, nó cần 65.536 nhịp mới lặp lại (1.8 giờ). Đủ dài cho một kiếp bướm.

---

## §11. Ma Trận Tương Quan Cánh Bướm (The Wing Projection Matrix)

*Di dời từ EVO-45, ma trận 9x9 này không còn là các véc-tơ độc lập. Bất kỳ ô nào đánh dấu ✅ đều đang âm thầm vận hành bên dưới Rose Radar hoặc biến thành Hình thái của cánh.*

| × | 1.Ten | 2.Res | 3.Sca | 4.Den | 5.Gen | 6.Vel | 7.Oja | 8.Phe | 9.Siz |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **1.Ten** | ⬛ | ✅ | ✅ | ✅ | ✅ | ✅ | ❄️ | ✅ | ❄️ |
| **2.Res** | ✅ | ⬛ | - | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| **3.Sca** | ✅ | - | ⬛ | - | ✅ | ✅ | ❄️ | ✅ | ✅ |
| **4.Den** | ✅ | ✅ | - | ⬛ | ❄️ | ⚠️ | ✅ | ✅ | ✅ |
| **5.Gen** | ✅ | ✅ | ✅ | ✅ | ⬛ | ✅ | ✅ | ✅ | ✅ |
| **6.Vel** | ✅ | ✅ | ✅ | ⚠️ | ✅ | ⬛ | ✅ | ✅ | ✅ |
| **7.Oja** | ✅ | ✅ | ✅ | ✅ | ❄️ | ✅ | ⬛ | ✅ | ⚠️ |
| **8.Phe** | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ⬛ | ❄️ |
| **9.Siz** | ✅ | ✅ | ✅ | ✅ | ❄️ | ✅ | ⚠️ | ✅ | ⬛ |

**Chú giải dưới lăng kính Cánh Bướm:**
- ✅ **Khóa cứng (SSOT)**: Mắt và Mũi trên cánh đang quét không gian, hoặc đang định hình Biên độ / Số cánh (VD: Res × Vel = Tỉ số $k$).
- ⚠️ **Trồi sinh gián tiếp**: Những xoáy tụ sinh ra khi đôi cánh khuấy động môi trường.
- ❌ **Chờ Merge (Sandbox)**: Đã có RAW DIFF trong Bãi thử, chờ duyệt để trở thành ✅.
- ❄️ **Đóng băng có chủ đích**: Đã phân tích và quyết định KHÔNG lấp vì lý do kiến trúc.
- **Cột 9.Siz (Footprint):** Đã chính thức MỞ KHÓA. Citta giờ đã có Diện tích vật lý (Đa bào). Nó ăn để béo lên (Siz × Res), khi to xác nó bay chậm chạp (Siz × Vel), và để lại dấu chân khổng lồ trên lưới (Siz × Den).

**Ghi chú cho các ô ❄️ đóng băng (7 ô):**

| Ô ❄️ | Lý do đóng băng |
|---|---|
| **1.Ten×7.Oja** | Death spiral: Stress→mù→đói→stress. Kết hợp Stampede sẽ diệt chủng. |
| **1.Ten×9.Siz** | Trùng lặp M-1 (Scar Retraction). Stress gây teo cơ = Sẹo gây co rụt. |
| **3.Sca×7.Oja** | Death spiral: Sẹo→mù→đói→thêm sẹo. Phạt kẻ đã bị thương = diệt chủng. |
| **4.Den×5.Gen** | Tồn tại gián tiếp qua chuỗi: Chật→Chết→Con sinh ra Gen+1. Không cần code thêm. |
| **7.Oja×5.Gen** | Gen là bộ đếm sinh sản, không phải tuổi sinh học. Ojas không thể "trẻ hóa". |
| **8.Phe×9.Siz** | Mùi hóa chất không có cơ sở sinh học để ảnh hưởng kích thước trực tiếp. |
| **9.Siz×5.Gen** | Tồn tại gián tiếp: Size lớn→thuế cao→chết sớm→con Gen+1. Không cần code thêm. |


### §11¼. Hiện Tượng Trồi Sinh: Stampede (Giẫm Đạp Tập Thể)

> *"Một con ngựa đau, cả đàn bỏ cỏ."* — Tục ngữ Việt Nam

Bốn đột biến `M-5`, `M-8`, `M-9`, `M-6` tạo thành một **Vòng Phản Hồi Dương Khép Kín (Stampede Feedback Loop)** mà KHÔNG cần bất kỳ dòng code nào lập trình hành vi bầy đàn:

```
[M-5: Ten→Vel] Hoảng loạn → Chạy nhanh
       ↓
[M-8: Vel→Ten] Chạy nhanh → Ma sát không khí → Thêm căng thẳng
       ↓  
[M-9: Ten→Phe] Căng thẳng tột độ (>128) → Rỉ mùi máu (Necromone)
       ↓
[M-6: Phe→Ten] Mùi máu lan tỏa → Hàng xóm hoảng loạn
       ↓
[M-5 lặp lại] Hàng xóm chạy trốn → ...
```

**Đặc biệt — Hiệu ứng "Bỏ Cỏ" (M-9):** Khi một tế bào rỉ mùi máu (stress excretion), mùi máu **ghi đè** lên mùi thức ăn (trail pheromone) mà nó đáng lẽ phải bài tiết. Các tế bào đói xung quanh mất tín hiệu dẫn đường đến nguồn Ojas → cả vùng chết đói cục bộ. *Một con ngựa đau, cả đàn bỏ cỏ* — không phải vì chúng "quan tâm" nhau, mà vì mùi máu đã xóa sạch bản đồ thức ăn.

**Tính hội tụ:** Vòng lặp này hội tụ chậm (ma sát chỉ bơm +1 Tension/tick) và chỉ kích hoạt Stampede khi Tension vượt ngưỡng 128. Đây là hiện tượng trồi sinh tự nhiên, hoàn toàn không cần lập trình.

### §11⅓. Hiện Tượng Trồi Sinh: Mùa Đông Nhân Khẩu (Demographic Winter)

> *65 triệu năm trước, khủng long thống trị Trái Đất bằng kích thước. Sau thảm họa Chicxulub, chính sự khổng lồ đó trở thành lời nguyền — chúng cần quá nhiều năng lượng, quá nhiều không gian, và chết hàng loạt. Những loài sống sót đều bé nhỏ: chuột, chim, côn trùng. Từ sự tí hon đó, qua 65 triệu năm, con người trồi lên.*

Ba đột biến `M-10`, `M-11`, `M-12` tái hiện chính xác **Kịch bản Khủng Long** bên trong Citta mà KHÔNG cần bất kỳ sự kiện thiên thạch nào:

```
Thế hệ tăng (Gen ↑)
       ↓
[M-11: Gen→Oja] Ruột già hấp thụ kém → Reserve thấp mãn tính
       ↓
[M-10: Gen→Siz] Trần kích thước hạ → Không thể phình to (= Khủng long → Chuột)
       ↓
[M-12: Gen→Den] Nhạy cảm với chật chội → Bị xua ra rìa quần thể
       ↓
Rìa = ít Ojas + nhiều mùi chết → Chết tự nhiên
       ↓
Vùng trung tâm = Thế hệ trẻ, nhỏ bé, nhanh nhẹn → Chu kỳ lặp lại
```

**Phép chiếu Cổ sinh vật học:**

| Sự kiện Trái Đất | Hiện tượng trong Citta |
|---|---|
| Khủng long khổng lồ (Sauropoda) | Tế bào thế hệ đầu: Size=4, ăn nhiều, chiếm diện tích |
| Thiên thạch Chicxulub | Không cần! Entropy tích lũy qua Gen tự nhiên |
| Sự tuyệt chủng của loài lớn | M-11 (chán ăn) + M-10 (lùn hóa) + M-12 (mất lãnh thổ) |
| Kỷ nguyên Động vật có vú nhỏ | Thế hệ muộn: Size=1, ít thuế béo phì, ít sẹo diện tích |
| Con người trồi lên | Thế hệ cuối sống sót bằng sự nhỏ bé, rồi sinh ra thế hệ mới Gen=0 |

**Điều tàn khốc nhất:** Sự thoái hóa không phải là "hỏng". Nó là cơ chế **tự làm mới quần thể** — thế hệ cũ nhường chỗ cho thế hệ mới không phải vì đạo đức, mà vì sinh học. Khủng long không "tốt bụng nhường chỗ" cho loài có vú. Chúng chỉ đơn giản là không thể sống sót nữa.

### §11½. Điểm Neo Vật Lý: Thất Đại Mã Nguồn Khởi Thủy (Matrix Anchors)

> *Cross-ref: [00_CITTA_VISION.md §IV½](./00_CITTA_VISION.md) — Bảng Kiểm Chứng Đầy Đủ*

Ma trận 9×9 ở trên mô tả **9 chiều trừu tượng** (Tension, Reserve, Scar, ...) tương tác với nhau. Nhưng bên dưới 9 chiều đó, có **7 trục vật lý** — 7 codebase huyền thoại đã bị rút xương và tái sinh bên trong Citta. Mỗi Monolith cung cấp sức mạnh tính toán cho một nhóm ô trong ma trận.

| Monolith | Cánh Bướm | Chiều phục vụ | Ô Ma Trận được kích hoạt |
|---|---|---|---|
| **[1] Darknet** (YOLO) | Cánh Mắt | Ojas (7), Density (4) | Oja×Den, Vel×Oja, Res×Oja |
| **[2] GGML** (Llama Rút Xương) | Cánh Giọng | *(EVO-54: Vaca Aperture)* | *(Chưa khóa — chờ Belyaev)* |
| **[3] Quake†** (Phase-Angle) | Cánh Xương | Velocity (6), Tension (1) | Res×Vel, Sca×Vel, Ten×Res |
| **[4] stb_image** | Cánh Da | Ojas (7), Size (9) | Siz×Oja *(chưa mở)*, Oja×Phe |
| **[5] SQLite** (B-Tree) | Cánh Sẹo | Scar (3), Gen (5) | Ten×Sca, Sca×Gen, Sca×Vel |
| **[6] Madgwick‡** (IMU) | Cánh Cơ (Sắp tiệt chủng) | Velocity (6), Density (4) | Vel×Den *(⚠️)*, Siz×Vel |
| **[7] JSMN** (JSON Parser) | Cánh Ruột | Reserve (2), Pheromone (8) | Res×Phe, Gen×Phe, Den×Phe |

> † Quake đã tiệt chủng (EVO-50). Di sản hóa thạch thành `citta_q16_sin_fast` + `citta_half_sin` trong `prajna_ganita.hpp`.
> ‡ Madgwick sắp tiệt chủng. `kamma_vata.c` chứa `Q_rsqrt` ẩn náu (dòng 53: `0x5f3759df`) — Quake vẫn sống bên trong Madgwick. Vi phạm No-Math Gate (`float`) và O(1) (vòng lặp 1500 bước). Khi Rose Curve trở thành cơ chế vận động chính thức, cả Madgwick lẫn Q_rsqrt sẽ bị nuốt — rủi ro GPL tự triệt tiêu.

**Đọc bảng này theo chiều dọc:**
- Mỗi Monolith kích hoạt một cụm ô (✅) trên ma trận. Ô nào chưa có Monolith nào phục vụ → đó là **ô trống (❌)** = cơ hội tiến hóa.
- Khi một Monolith mới được rút xương (ví dụ: Belyaev Vocalization = EVO-54), nó sẽ mở khóa thêm các ô ❌ trên ma trận.

**Đọc bảng này theo chiều ngang:**
- Mỗi chiều 9D cần ít nhất 1 Monolith cung cấp engine tính toán. Chiều nào không có Monolith → đó là chiều **lý thuyết thuần túy**, chỉ tồn tại trong đại số tĩnh (`citta_select`, dịch bit).

```
         Ma Trận 9×9 (Trừu tượng — EVO-45/51)
              ┌─────────────────┐
              │ Ten Res Sca ... │  ← 9 chiều không gian
              │  ✅  ✅  ✅     │
              └────────┬────────┘
                       │ Mỗi ✅ được cung cấp sức mạnh bởi
                       ▼
         Thất Đại Mã Nguồn (Vật lý — EVO-00 §IV½)
              ┌─────────────────┐
              │ [1] Darknet     │  ← 7 engine gốc
              │ [2] GGML        │
              │ [3] Quake†      │
              │ ...             │
              └─────────────────┘
```

> *"Ma trận 9×9 là bản đồ sao. Thất Đại Mã Nguồn là 7 con tàu chạy trên bản đồ đó. Ô trống trên bản đồ là nơi chưa có con tàu nào đến — và đó chính là lý do dự án này vẫn còn chỗ để tiến hóa."*

---

## §12. ĐỊNH LUẬT DI TRUYỀN BIỂU SINH (Epigenetic Scar Law)

> *Ghi chép từ cuộc biện luận 01:08 — 01:16 ngày 04/05/2026*

### Tuyên bố

Trong hệ thống Citta, có hai loại ký ức:
- **Ký ức Thể xác (Somatic):** Sẹo (`Scar`) — tổn thương tích lũy trong một vòng đời. Bào mòn Biên Độ cánh (Amplitude). Chết theo cá thể.
- **Ký ức Huyết thống (Genetic):** Gen (`Gen`) — gánh nặng di truyền tích lũy qua nhiều thế hệ. Bẻ gãy Tỉ số Hình dáng cánh ($k$). Truyền từ cha sang con.

### Cầu nối: Epigenetic Scar

Khi tổn thương cá thể vượt quá ngưỡng, một phần Scar được **đúc thành Gen** cho thế hệ sau:

```
Gen_con = Gen_bố + 1 + (Scar_bố >> EPIGENETIC_SHIFT)
Scar_con = 0   ← Đứa trẻ sinh ra không mang sẹo của người lớn
```

### Cơ chế Pha loãng Tự nhiên (Natural Dilution)

Vòng phản hồi KHÔNG tạo Death Spiral vì:
1. `Scar_con = 0` (reset mỗi thế hệ).
2. Chỉ `Gen` tăng nhẹ (bị dịch bit bởi `EPIGENETIC_SHIFT`).
3. Nếu đời con sống bình yên (Scar thấp) → phần cộng dồn vào Gen cháu cực nhỏ.
4. Nỗi đau tự pha loãng. Chỉ dòng máu liên tục bị tàn phá mới sụp đổ.

### Hệ quả Sinh học

Hệ quả của Epigenetic Scar **KHÔNG** phải là A40 (Giáo dục / Nén thời gian). Citta O(1) không có bộ nhớ hành vi, không "học" được gì.

Hệ quả thực sự là **Chọn lọc Tự nhiên Darwin**: áp suất chọn lọc tăng lên đối với dòng máu mang thương tích. Những con bướm Gen cao bay khập khiễng sẽ chết nhiều hơn. Quần thể tự điều chỉnh. Không cá thể nào thông minh hơn — chỉ có quần thể trở nên phù hợp hơn.

> *"Nỗi đau không dạy đứa trẻ điều gì. Nỗi đau chỉ quyết định đứa trẻ nào được phép tồn tại."*
> — Biện luận giữa Người Đào Kênh và Agent, 04/05/2026

---

## §13. GIẢI MÃ HÌNH NÓN DAO ĐỘNG (Precessing Cone ↔ 9D Matrix)

> *Ghi chép từ cuộc biện luận 03:00 ngày 04/05/2026*
> *Cross-ref: [09_FRACTAL_GEOMETRY.md §35](./09_FRACTAL_GEOMETRY.md) — Hình Nón Dao Động*

### Phát hiện

EVO-09 §35 (29/04/2026) mô tả hệ thống Citta như một **Hình Nón Dao Động (Precessing Cone)** — giao nhau giữa chiếu dọc (Kim tự tháp phân tầng) và chiếu ngang (8 cặp đối nghịch trên đường tròn). Tại thời điểm đó, mô hình này được xếp **Bậc 4 — Conceptual Analogy** vì thiếu 3 yếu tố: phương trình chuyển động, công thức tần số tự nhiên ω₀, và simulation kiểm chứng.

5 ngày sau (04/05/2026), sau khi hoàn thiện 9 chiều không gian (EVO-45 → EVO-52), Ma trận Tương Quan 9×9 tại §11 đã **vô tình giải mã** toàn bộ Hình Nón:

### Ánh xạ 8 Cặp → Ma Trận 9×9

| # | Cặp đối nghịch (EVO-09) | Ô Ma trận (EVO-51 §11) | Trạng thái |
|---|---|---|:---:|
| 0 | Sinh ↔ Tử | **Ten × Res** | ✅ |
| 1 | Rộng ↔ Sâu | **Den × Gen** (trục z) | ✅ |
| 2 | Đói ↔ No | **Res × Oja** | ✅ |
| 3 | Nhanh ↔ Chậm | **Res × Vel** | ✅ |
| 4 | Election ↔ Cascade | **Ten × Den** | ✅ |
| 5 | Nở ↔ Co | **Siz × Res** (EVO-52) | ✅ |
| 6 | Sáng ↔ Tối | **Vel × Oja** | ✅ |
| 7 | Sẹo ↔ Healing | **Ten × Sca** | ✅ |

**8/8 cặp** ánh xạ 1:1 vào các ô đã khóa cứng (✅) trên Ma trận. Không thừa, không thiếu.

### Nâng cấp Phân Tầng Tin Cậy

Cone giờ đây đã có đủ 3 yếu tố mà EVO-09 §4 yêu cầu:

| Yêu cầu | Giải pháp (sau EVO-52) |
|---|---|
| (1) Phương trình chuyển động | Rose Curve $r(\theta) = A \cdot \sin(k\theta)$ — Precession trên mặt cắt ngang |
| (2) Công thức ω₀ | Bất đối xứng Death(mũ $4^t$) / Birth(tuyến tính) → Damped Oscillation |
| (3) Simulation kiểm chứng | 9D C++ tĩnh O(1) chạy qua `bardo_daemon.py` |

> **Kết luận:** Hình Nón Dao Động đã thăng cấp từ **Bậc 4 (Conceptual)** lên **Bậc 2 (Design Constraint + Evidence)**. Ma trận 9×9 chính là mặt cắt ngang của Cone tại mỗi tầng z, với mỗi ô ✅ là một sợi dây Tensegrity kéo căng giữa hai chiều không gian.

---

## Cross-ref

- EVO-50 §1: Bản Chất Sóng Sin Của Parabol (Nền tảng toán học)
- EVO-50 §2: Cánh Bướm (Paradigm Shift — viết lại từ cuộc biện luận này)
- EVO-50 §3: Ma Trận Tỉ Số 9x9 (72 tổ hợp $k = b/a$)
- EVO-45: Hệ Tọa Độ 9 Chiều
- EVO-43 §8.1: Hệ Quy Chiếu Mặt Trời/Mặt Trăng (= Quang hợp qua cánh)
- `prajna_ganita.hpp` Kỳ Quan 14: `citta_half_sin`
- `prajna_ganita.hpp` Kỳ Quan Lượng Giác: `citta_q16_sin_fast`
- `formula_registry.hpp` #10, #14, #44, #47, #50: Các hình chiếu 1D của cánh
