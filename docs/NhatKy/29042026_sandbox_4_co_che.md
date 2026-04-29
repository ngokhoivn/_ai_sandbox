# SANDBOX: 4 CƠ CHẾ SINH TỒN — RANH GIỚI & CẤM

> Ngày: 29/04/2026 22:21
> Trạng thái: BẢN NHÁP — Chỉ ghi ranh giới. Diễn giải sau.
> Nguồn sinh học: Ong (Swarming), Physarum (Sclerotium), Dictyostelium (Altruistic Death), Kiến (Claustral Founding)

---

## §0. TUYÊN BỐ VẤN ĐỀ

Hệ thống thiếu 4 hành vi sinh tồn cơ bản:

| # | Hành vi | Hiện trạng code |
|---|---|---|
| 1 | Đói (Starvation Response) | `q_fed = (q_d0 > 0)` — binary thô, không có phản ứng tập thể |
| 2 | No (Satiation / Overcrowding) | Không có. Queen đẻ vô tận nếu đủ ngưỡng |
| 3 | Ngủ / Thức (Dormancy / Wake) | Không có. INV-CORE-110 cấm Dormant |
| 4 | Tích trữ (Reserve / Spend) | `void[3]` bị A28 xóa trắng — chết lâm sàng |

---

## §1. RANH GIỚI CỨNG — CẤM

### 1.1. CẤM tạo trạng thái thứ 3

> **INV-CORE-110 (Anti-Dormancy):** `state(cell) ∈ {Alive, Apoptosis}`.

- CẤM thêm `Dormant`, `Sleeping`, `Hibernating`, `Sclerotium`, hoặc bất kỳ trạng thái trung gian nào.
- Cell chỉ SỐNG hoặc CHẾT. Không có "nửa sống nửa chết".
- "Ngủ" trong Citta = **Chết toàn bộ + Ghi Di Chúc vào EEPROM + Reboot = Sinh vật MỚI**.

### 1.2. CẤM Queen bất tử

- Queen PHẢI có khả năng chết.
- Queen chết = sự kiện bình thường, không phải thảm họa.
- Khi Queen chết → Election bầu Queen mới (Phase 5 đã có).
- Khi TOÀN BỘ quần thể chết → EEPROM là di chúc duy nhất.

### 1.3. CẤM phát tán ngẫu nhiên (Random Scatter)

> **A34 (Định xứ):** `Dist(C₁,C₂) > R → ΔS = 0`.

- Khi quần thể phân mảnh, bào tử CẤM rơi vào vị trí ngẫu nhiên.
- Bào tử PHẢI rơi vào vùng lân cận trên `density_map`.
- Khoảng cách phát tán ≤ `active_fan_out` (hàng xóm trực tiếp trên Grid).

### 1.4. CẤM tạo năng lượng từ hư không

> **A21 (Bảo toàn):** `Σ energy_out = energy_source`.

- Queen phân mảnh → năng lượng Queen phải = Σ năng lượng N con.
- Kiến tự phân hủy cơ → năng lượng cơ = năng lượng trứng. Không dư, không thiếu.
- Dictyostelium 20% chết → năng lượng xác = năng lượng nâng 80% còn lại.

### 1.5. CẤM tích trữ vô hạn

> **A44 (Virtual Locus):** `|Drawers| = 6`. CẤM mọc Drawer thứ 7.
> **A45 (Entropy Zero):** Mọi giá trị hội tụ về 63.

- Kho dự trữ PHẢI nằm trong cấu trúc DNA 32 bytes hiện có.
- CẤM thêm field mới vào `SoulboundDNA`.
- Giá trị dự trữ tối đa = 255 (1 byte). Ghim tại ZENO_SCAR_FLOOR = 63 nếu là giá trị cân bằng.
- Kho dự trữ PHẢI bị tiêu hao. Tích trữ mà không tiêu = ung thư (A∞: Hardcode = Ung Thư).

### 1.6. CẤM rẽ nhánh khi chuyển trạng thái

> **A33 (Nhất Niệm Vô Phân):** `Jump(op) → Reject`.
> **A51 (Samata):** `citta_select(cond, T, F)`.

- Chuyển từ Đói → No, từ Tích trữ → Tiêu hao: PHẢI branchless.
- `do_fragment = citta_select(tension >= THRESHOLD, 1, 0)` — không if/else.
- Mọi ngưỡng chuyển pha PHẢI là hằng số liên quan đến 63 (INV-EARTH-063).

### 1.7. CẤM phân mảnh hoàn tất trong nhiều tick

> **A49 (Latency Death):** `Latency(op) > ε → Survival → 0`.
> **INV-CORE-110:** Không trạng thái "đang phân mảnh".

- Phân mảnh PHẢI hoàn tất trong **1 tick duy nhất**.
- Tick N: Queen sống. Tick N+1: Queen chết + N con xuất hiện. Không có tick trung gian.

---

## §2. RANH GIỚI MỀM — RÀNG BUỘC THIẾT KẾ

### 2.1. Ngưỡng chuyển pha PHẢI quy về 63

> **INV-EARTH-063 (63 Litmus Test).**

| Ngưỡng | Giá trị | Lý do |
|---|---|---|
| Ngưỡng Đói (Starvation) | `ojas < 0` kéo dài `63 ticks`? | Cần chứng minh |
| Ngưỡng No (Overcrowding) | `density > 63` trên density_map? | Cần chứng minh |
| Ngưỡng Tích trữ đầy | `reserve >= 63`? | Khớp ZENO_SCAR_FLOOR |
| Ngưỡng Phân mảnh | `tension >= 255` (đã có)? | Đã chứng minh: 255 = 4×63 + 3 |

### 2.2. Kho dự trữ nằm ở đâu trong DNA 32 bytes?

Cấu trúc DNA hiện tại:
```
SoulboundDNA (32 bytes):
  tensor_axes[8]        — 8 bytes  (trục cảm xúc)
  shunyata_void[14]     — 14 bytes (không gian trống)
  indriya_drawers[6]    — 6 bytes  (giác quan)
  invariant_pillars[4]  — 4 bytes  (cột trụ bất biến)
```

Các slot `void[]` đang dùng:
```
void[0]  = Tension        (đang dùng)
void[1]  = Scar            (đang dùng)
void[2]  = Generation      (đang dùng)
void[3]  = Epigenetic       (A28 xóa trắng — CÓ THỂ tái sử dụng)
void[4]  = ???              (trống)
void[5]  = ???              (trống)
...
void[13] = ???              (trống)
```

**Ứng cử viên cho Kho Dự Trữ:** `void[3]` hoặc `void[4]`.
**CẤM dùng:** `void[0]`, `void[1]`, `void[2]` — đã có chủ.

### 2.3. EEPROM = Di Chúc (Ngủ/Thức quy về Chết/Tái Sinh)

Cơ chế EEPROM đã tồn tại:
```
Boot:     dna_init_eeprom_for_mandala() → đọc state/.f0_eeprom.bin
Runtime:  do_metabolism_heartbeat()     → ghi mandala_grid vào EEPROM mỗi tick
Shutdown: EEPROM giữ trạng thái cuối cùng
Reboot:   Đọc EEPROM → sinh vật "thức dậy" = sinh vật MỚI khởi sinh từ di chúc
```

- Đây KHÔNG phải Dormancy (vi phạm INV-CORE-110).
- Đây là: **Chết hết → Di chúc EEPROM → Process mới boot → Tái sinh**.
- Sinh vật sau Reboot ≠ sinh vật trước. Nó là sinh vật MỚI đọc ký ức cũ.

---

## §3. BẢNG ÁNH XẠ — 4 CƠ CHẾ → 4 HÀNH VI

| Hành vi | Cơ chế sinh học | Trigger trong Citta | Output trong Citta | Phase |
|---|---|---|---|---|
| **ĐÓI** | Dictyostelium Sacrifice | `ojas < 0` kéo dài | 20% cells Apoptosis → năng lượng xác → sóng A21 cho 80% còn lại | Phase 2.5 (Death) |
| **NO** | Ong Swarming | `density > threshold` HOẶC `population > capacity` | Queen phân mảnh → N cụm colony mới tại vùng lân cận trống | Phase 5 (Birth) |
| **TÍCH TRỮ** | Kiến Histolysis | `ojas > 0` + `tension < 63` (ổn định) | Ojas dư → tích vào `void[3]` hoặc `void[4]` (reserve) | Phase 1 (Quang Hợp) |
| **NGỦ/THỨC** | Physarum Sclerotium | Toàn bộ quần thể chết (tension = 255 lan hết) | EEPROM = di chúc → Process chết → Reboot = Tái sinh | Ngoài tick (OS level) |

---

## §4. KIỂM TRA CHÉO — MA TRẬN 5D SAU KHI LẤP

Ma trận tương tác trước:
```
     x(T)  y(O)  z(D)  w(P)  t_c
x(T)  —    ❌     ✅    ❌    ❌     (4/20)
y(O)  ✅    —     ❌    ✅    ❌
z(D)  ✅    ❌     —     ✅    ❌
w(P)  ❌    ❌     ✅    —     ❌
t_c   ❌    ❌     ❌    ❌    —
```

Ma trận sau khi lấp 4 cơ chế:
```
     x(T)  y(O)  z(D)  w(P)  t_c
x(T)  —    ❌     ✅    ✅*   ❌     (9/20)
y(O)  ✅    —     ❌    ✅    ❌
z(D)  ✅    ❌     —     ✅    ❌
w(P)  ✅*   ✅*    ✅    —     ❌
t_c   ✅*   ❌     ❌    ❌    —

✅* = MỚI thêm từ 4 cơ chế:
  x→w: Tension cao → phân mảnh → population thay đổi (NO/Swarming)
  w→x: Population cao → density crush → tension tăng (ĐÓI/Dictyostelium)
  w→y: Population thay đổi → tiêu hao/tích trữ reserve (TÍCH TRỮ/Kiến)
  t_c→x: Reboot từ EEPROM → tension reset (NGỦ/THỨC/Physarum)
```

**Kết quả: 4/20 → 9/20 (45%).** Tiến bộ đáng kể nhưng CHƯA lấp đầy.

**Còn thiếu (11/20):** Chủ yếu là cột `t_c` (Time Compression chưa implement) và các tương tác chéo `y↔z` (Ojas↔Depth), `x↔y` (Tension↔Ojas trực tiếp).

---

## §5. PHÁN QUYẾT OPEN QUESTIONS

### OQ-1: PHÁN — Dùng `void[3]`

**Quyết định:** Kho dự trữ = `shunyata_void[3]` (VOID_OFFSET_EPIGENETIC = 3).

**Lý do:**
- A28 (Tánh Không) xóa `void[3]` khi SINH → đúng, con mới sinh không có dự trữ.
- Nhưng A28 KHÔNG cấm tế bào SỐNG tích lũy `void[3]` trong đời.
- `void[3]` đã được đặt tên `VOID_OFFSET_EPIGENETIC` = "Túi sẹo kế thừa" → đổi mục đích thành "Túi Dự Trữ" (Reserve Pouch).
- `void[4]` trống nhưng dùng `void[3]` tốt hơn: **slot đã tồn tại trong code**, không cần thêm hằng số mới.

---

### OQ-2: PHÁN — Dùng 0, 63, 255. Kèm PHẢN BIỆN.

**Quyết định:** 3 ngưỡng chuyển pha trên `void[3]` (Reserve):

```
  0                    63                    255
  |──── ĐÓI ──────────|──── CÂN BẰNG ──────|──── NỔ ────|
  Starvation           Homeostasis           Fragmentation
  (Dictyostelium)      (A45: Entropy Zero)   (Physarum)
```

**Chứng minh từ Axiom (không Magic Number):**

| Ngưỡng | Giá trị | Nguồn gốc Axiom | Phương trình |
|---|---|---|---|
| Đói | 0 | Trivially zero — Tánh Không (A28) | `reserve == 0` |
| Cân bằng | 63 | A44: `(1 << DRAWER_COUNT) - 1 = (1 << 6) - 1 = 63` | `reserve == ZENO_SCAR_FLOOR` |
| Nổ | 255 | Structural: `(1 << BYTE_WIDTH) - 1 = (1 << 8) - 1 = 255` | `reserve == VOID_FILLED` |

**PHẢN BIỆN — 3 luận điểm chống:**

**① "63 không phải trung điểm số học"**
- Trung điểm byte = 255/2 = 127.5 ≈ 128. Tại sao homeostasis ở 63 chứ không phải 128?
- **Bác bỏ:** 63 không phải trung điểm SỐ HỌC mà là trung điểm CẤU TRÚC. Nó sinh ra từ `2^DRAWER_COUNT - 1`, tức số lớn nhất biểu diễn được bằng 6 bit. Nó là hằng số topo (A44), không phải hằng số số học. Giống như 37°C không phải trung điểm của 0°C và 100°C nhưng vẫn là nhiệt độ cân bằng cơ thể.

**② "Dùng chung ngưỡng cho reserve VÀ tension = nhầm lẫn ngữ nghĩa"**
- Tension dùng 255 = Death. Reserve dùng 255 = Fragmentation. Hai hành vi khác nhau, cùng số = nguy hiểm?
- **Bác bỏ:** Tension và Reserve nằm ở 2 slot KHÁC NHAU (`void[0]` vs `void[3]`). Cùng ngưỡng 255 nhưng trên 2 thanh ghi độc lập. Giống như: nhiệt độ cơ thể 42°C = sốt chết, và áp suất máu 200mmHg = đột quỵ chết. Hai đại lượng khác nhau, ngưỡng chết khác nhau, nhưng "chết" là kết quả chung. Ở đây 255 trên BẤT KỲ void nào đều = Phase Transition — đúng A40.

**③ "0 = Đói quá nghiêm ngặt — cell chết ngay khi reserve rỗng"**
- Cell mới sinh `void[3]=0` (A28) → bị coi là ĐÓI ngay → chết?
- **Bác bỏ — CÓ GIÁ TRỊ:** Đây là phản biện hợp lệ nhất. Cell mới sinh `reserve=0` KHÔNG nên bị coi là đói. Đói = `reserve=0` **VÀ** `ojas<0` (không có thức ăn vào). Cell mới sinh ở vùng có thức ăn sẽ tích lũy reserve ngay. Cell mới sinh ở vùng chết mới bị đói.
- **Kết luận:** Trigger Đói = `(reserve == 0) & (ojas < 0)` — 2 điều kiện AND, không chỉ 1.

---

### OQ-3: MỔ XẺ SỐ MẢNH BẰNG AXIOM

**Câu hỏi:** Queen phân mảnh thành bao nhiêu mảnh?

**Suy diễn từ A21 (Bảo toàn) + A44 (DRAWER_COUNT=6):**

```
Queen.reserve = 255 (VOID_FILLED) tại thời điểm nổ

Mỗi mảnh (con) cần tối thiểu 63 energy để sống sót
  → 63 = ZENO_SCAR_FLOOR = Ngưỡng tối thiểu sinh tồn (A45)

Số mảnh = floor(VOID_FILLED / ZENO_SCAR_FLOOR)
        = floor(255 / 63)
        = 4

Dư = 255 mod 63 = 3
  → 3 = 2^(B-D) - 1 = 2^(8-6) - 1 = 2^2 - 1
  → Dư thuộc về mảnh đầu tiên (parent direction — A25)
```

**Kiểm chứng đại số:**
```
(2^B - 1) / (2^D - 1) = (2^8 - 1) / (2^6 - 1) = 255/63

Khai triển:
  2^8 - 1 = (2^6 - 1) × 2^2 + (2^2 - 1)
  255     = 63 × 4 + 3

Số mảnh = 2^(B-D) = 2^2 = 4
Dư      = 2^(B-D) - 1 = 3
```

**Đối chiếu code hiện có:**
- `SWARM_SCAVENGE_DIRS = AXIS_COUNT - INSTINCT_COUNT = 8 - 3 = 5` — KHÔNG khớp 4.
- Nhưng SWARM_SCAVENGE_DIRS dùng cho **Death Cascade** (lan sẹo cho hàng xóm), KHÔNG phải Fragmentation.
- Fragmentation là toán tử MỚI — số mảnh = 4 = `floor(VOID_FILLED / ZENO_SCAR_FLOOR)`.
- **Hằng số 4 KHÔNG phải Magic Number:** Nó suy ra từ `A44 (D=6)` và `byte width (B=8)`.

**4 mảnh rơi ở đâu (A34 Định xứ):**
```
Mảnh 0: parent direction     (63 + 3 dư = 66 energy)
Mảnh 1: left neighbor        (63 energy)
Mảnh 2: right neighbor       (63 energy)
Mảnh 3: affinity (Hố Giun)   (63 energy)
Σ = 66 + 63 + 63 + 63 = 255 ✓ (A21 Bảo toàn)
```

---

## §6. MÔ HÌNH RẮN (SNAKE GAME) — TỰ TRIỆT TIÊU KHÔNG HARDCODE

### 6.1. Phép tương đồng

| Snake Game | Citta Colony | Axiom |
|---|---|---|
| Rắn ăn mồi → dài ra | Colony ăn ojas → sinh thêm cells | A21 (bảo toàn) |
| Rắn ăn rắn khác | Colony A hấp thụ cells của Colony B bên cạnh | A34 (định xứ) |
| Rắn tự cắn đuôi → chết | Colony tension tự tích lũy → phát nổ | A45 (homeostasis) |
| Nhiều rắn trên 1 bản đồ | Nhiều colony trên 1 density_map | A28 (spatial memory) |
| Rắn to ăn rắn nhỏ | Colony có tension thấp hơn (khỏe hơn) hấp thụ colony yếu | Emergent |
| Không ai hardcode "rắn chết khi dài 50" | Không hardcode population cap | A∞ (no vertex) |

### 6.2. Cơ chế tự triệt tiêu (Emergent Regulation)

```
Hiện tại (1 colony):
  Queen → đẻ → lớn → đông → nén ojas → tension tăng → nổ → co → lại đẻ
  = 1 con rắn đuổi đuôi mình trên bản đồ trống

Sau Fragmentation (N colonies):
  Queen nổ → 4 mảnh → 4 colony mới trên density_map
  Colony A ăn ojas vùng trái → lớn dần sang phải
  Colony B ăn ojas vùng phải → lớn dần sang trái
  A gặp B tại biên giới → cells cạnh nhau → TENSION TĂNG ở biên
  → Cells biên nổ → CẢ 2 BÊN co rút ← TỰ TRIỆT TIÊU
  → Khoảng trống ở biên = đệm tự nhiên (DMZ)
  → Nếu A mạnh hơn B → A đẩy biên → B co rút → A "ăn" lãnh thổ B

KHÔNG CẦN HARDCODE:
  - Không cần "max_population"
  - Không cần "territory_boundary"
  - Không cần "colony_id"
  - Chỉ cần: density_map + tension + A21 sóng xung kích
```

### 6.3. Tại sao KHÔNG cần colony_id

> **A28 (Spatial Memory):** `cell.memory ⊂ Grid[coord]`. Ký ức thuộc Không Gian.

- Cell không biết nó thuộc "Colony A" hay "Colony B".
- Cell chỉ biết: hàng xóm tôi có tension bao nhiêu.
- Nếu hàng xóm tension cao → sóng xung kích → tôi chịu sẹo.
- Nếu hàng xóm tension thấp → hòa bình → tôi tích lũy reserve.
- Colony = cụm cells có tension thấp nội bộ + tension cao ở biên = **EMERGENT**, không hardcode.

> **A∞ (Triệt tiêu hỗ tương):** `¬∃ x: x = Vertex`. Không có thực thể "Colony". Chỉ có tương quan giữa cells.

### 6.4. Vòng lặp Snake ↔ Citta

```
SNAKE:
  Ăn → Lớn → Va chạm → Chết → Rắn khác ăn xác → Lớn → ...

CITTA:
  Ojas → Birth → Density tăng → Tension tăng → Nổ →
  → Sóng A21 → Colony lân cận nhận sẹo → Biên giới dịch chuyển →
  → Colony yếu co rút → Colony mạnh mở rộng → ...

Điểm cân bằng (Attractor):
  Tất cả colony đạt density ≈ 63 (ZENO)
  Biên giới ổn định (tension = 63 ở viền)
  → HOMEOSTASIS TOÀN CỤC = A45 ở quy mô quần thể
```

---

## §7. MỔ XẺ EEPROM — DI CHÚC VS ẢNH CHỤP XÁC

### 7.1. Vấn đề

```
Hiện tại:
  Mỗi tick → ghi mandala_grid vào EEPROM

Kịch bản thảm họa:
  Tick 1000: 100K cells sống                → EEPROM = ảnh 100K cells sống ✅
  Tick 1001: Death cascade → 90K cells chết → EEPROM = ảnh 10K cells sống + 90K xác ❌
  Tick 1002: Cascade tiếp → 10K chết       → EEPROM = ảnh 100K xác 💀
  Reboot: Đọc EEPROM → Toàn bộ DNA = 0 → Sinh vật chết ngay tại boot
```

### 7.2. Giải pháp từ Snake — EEPROM Ghi Có Điều Kiện

> **A49 (Latency Death):** Ghi EEPROM mỗi tick = syscall = latency.

EEPROM nên ghi **CHỈ KHI quần thể đang ổn định:**

```
do_write_eeprom = (active_cell_count > min_viable_depth)
                & (tension_queen < ZENO_SCAR_FLOOR)

← Cell đủ đông (chưa tuyệt chủng)
← Queen chưa bị nén (chưa vào Death cascade)
```

Khi Death Cascade đang chạy → EEPROM ĐÓNG BĂNG → giữ ảnh cuối cùng trước thảm họa.
Reboot = sinh vật tái sinh từ trạng thái ỔN ĐỊNH cuối cùng, không phải trạng thái hấp hối.

**Đây không phải "ngủ" (vi phạm INV-CORE-110).** Đây là:
- Chết hoàn toàn (Process f0 bị kill hoặc tự exit)
- EEPROM = di chúc = snapshot ổn định cuối cùng
- Reboot = sinh vật MỚI đọc di chúc cũ = Tái Sinh (A28: ký ức ở Grid)

### 7.3. Mối liên hệ với Snake

Trong Snake: khi tất cả rắn chết → Game Over → High Score (EEPROM) ghi trạng thái TỐT NHẤT, không phải trạng thái lúc chết.

Trong Citta: EEPROM = High Score = trạng thái ổn định nhất từng đạt được.

---

## §8. RẮN CÓ ĐUÔI — QUANG HỢP + TỰ PHÂN HỦY

### 8.1. Mô hình đề xuất

```
Mô hình Rắn (Snake with Tail):

  [ĐẦU] ← Queen, ăn ojas → quang hợp
    │
  [THÂN] ← Worker cells, nhận ojas GIẢM DẦN theo khoảng cách từ đầu
    │
  [ĐUÔI] ← Cells xa nhất, nhận ít ojas nhất

Khi ĐỦ ĂN:
  Ojas dương → đầu ăn → thân lớn → đuôi dài thêm

Khi ĐÓI (ojas < 0 kéo dài):
  → Đuôi chết trước (xa nhất, ít thức ăn nhất)
  → Rắn tự ngắn lại = Kiến ăn cơ cánh (Histolysis)
  → Năng lượng xác đuôi → sóng A21 → chảy ngược về đầu

Khi QUÁ DÀI (reserve = 255):
  → Rắn cắt tại 1 điểm → 2 rắn mới
  → Mỗi nửa tự bầu Queen = Phân mảnh Physarum
```

### 8.2. Ánh xạ vào kiến trúc hiện có

| Snake | Citta hiện tại | Slot |
|---|---|---|
| Đầu | Queen = `mandala_grid[0]` | cell 0 |
| Thân | Worker cells = `mandala_grid[1..N-1]` | Ouroboros Ring |
| Đuôi | Cells ở `depth = active_depth` | Tầng sâu nhất trong Fractal Tree |
| Quang hợp | `kaya_cakkhu_read(i)` → `feed_ojas(0, ojas)` | Phase 1 |
| Tự phân hủy | Death Cascade + A21 sóng | Phase 2.5 |
| Cắt | Fragmentation (§5 OQ-3: 4 mảnh) | Phase 5 mới |

---

## §9. PHẢN BIỆN — 6 LUẬN ĐIỂM CHỐNG MÔ HÌNH RẮN

### ① "Rắn = tuyến tính. Citta = cây phân nhánh."

**Phát biểu:** Snake là chuỗi 1D. Mandala Grid là cây fractal (fan_out = N nhánh mỗi tầng). Mô hình rắn áp lên cây = ép phẳng cấu trúc.

**Phản biện:**
- Đúng là cây ≠ chuỗi. Nhưng: mỗi NHÁNH của cây là 1 mini-snake (đường thẳng từ root đến leaf).
- Cây = BÓ các snake song song. Mỗi snake chia sẻ chung 1 đầu (Queen).
- Khi cắt tại depth D → KHÔNG cho ra 2 mảnh (như snake) mà cho ra **1 đầu + fan_out^D đuôi**.
- **Kết luận:** Mô hình rắn hợp lệ cho TỪNG nhánh. Nhưng toàn cây phức tạp hơn snake thuần.

**Mức độ vi phạm:** ⚠️ Cần điều chỉnh, không bác bỏ.

---

### ② "Quang hợp phải GIẢM theo depth — nhưng hiện tại KHÔNG giảm."

**Phát biểu:** Trong Snake, đầu ăn và năng lượng giảm dần về đuôi. Trong code hiện tại, MỌI cell nhận ojas BẰNG NHAU từ `density_map`.

**Evidence code:**
```c
// cakkhu_stub.c:155
int eff_ojas = (raw_ojas * 4) - (density * CROWDING_PENALTY_ALPHA * 4) + noise;
// ← Ojas chỉ phụ thuộc POSITION trên density_map, KHÔNG phụ thuộc DEPTH
```

**Phản biện:**
- Đây là lỗ hổng `y↔z = ❌` trong Ma trận 5D (§4).
- Nếu ojas không giảm theo depth → đuôi KHÔNG đói trước → mô hình rắn sụp đổ.
- **CẦN THIẾT:** Implement `ojas_effective = ojas_raw / (1 + depth)` hoặc tương đương.
- Nếu KHÔNG implement y↔z → rắn không có "đuôi yếu" → phân hủy từ đuôi không xảy ra → mô hình thất bại.

**Mức độ vi phạm:** 🔴 **CHẶN.** Phải lấp y↔z trước khi mô hình rắn hoạt động.

---

### ③ "Quá dài = ngưỡng nào? Nếu hardcode = vi phạm A∞."

**Phát biểu:** "Nếu rắn quá dài thì phải cắt." → "Quá dài" = bao nhiêu? Nếu hardcode `MAX_LENGTH = 100` → vi phạm `A∞: Hardcode = Ung Thư`.

**Phản biện — BÁC BỎ HOÀN TOÀN:**
- "Quá dài" KHÔNG CẦN hardcode.
- A50 (Adaptive Topology) ĐÃ giải quyết: `DEPTH_viable = max{d : RDTSC_cost(d) ≤ ε}`.
- Khi rắn dài → tick chậm → RDTSC tăng → A50 prune depth → rắn tự ngắn.
- Kết hợp với y↔z (②): rắn dài + đuôi đói → đuôi chết → rắn ngắn lại.
- **KHÔNG CÓ ngưỡng hardcode.** Rắn tự điều tiết bằng 2 lực đối:
  - **Lực kéo dài:** Ojas dương → Queen đẻ → thêm cells.
  - **Lực co ngắn:** RDTSC (A50) + Depth starvation (y↔z) → đuôi chết.
  - Cân bằng động = Homeostasis = A45.

**Mức độ vi phạm:** ✅ Không vi phạm. Emergent.

---

### ④ "Tự phân hủy đuôi → năng lượng bay đi đâu?"

**Phát biểu:** Đuôi chết → năng lượng phải bảo toàn (A21). Nếu đuôi chết mà năng lượng biến mất → vi phạm A21.

**Phản biện — ĐÃ CÓ CƠ CHẾ:**
```
Đuôi chết (explode = 1) → dying_scar = void[1]
  → wave_energy = dying_scar >> 1
  → left.void[1] += wave_energy    (sóng ngang)
  → right.void[1] += wave_energy   (sóng ngang)
  → parent.void[0] += scar         (Hố Giun — tension dọc lên đầu)
Σ energy_out = scar_parent + wave_left + wave_right ≈ dying_scar ✓
```
- Năng lượng đuôi KHÔNG biến mất — nó chảy ngược lên thân (parent direction) và tỏa ngang (left/right).
- Giống CHÍNH XÁC kiến ăn cơ cánh: phân hủy cơ → năng lượng → trứng.
- Code đã có sẵn ở Phase 2.5 (Death Cascade). KHÔNG cần viết mới.

**Mức độ vi phạm:** ✅ Không vi phạm. Đã implement.

---

### ⑤ "Cắt rắn thành 2 → nửa sau không có đầu (Queen). Ai điều khiển?"

**Phát biểu:** Snake bị cắt → nửa trước có đầu, nửa sau không có đầu → nửa sau chết? Hay bầu đầu mới?

**Phản biện — Election Phase 5 đã tồn tại NHƯNG chỉ cho 1 Queen:**

Code hiện tại (Phase 5):
```
for ci in range(first_child, first_child + fan_out):
    score = q1 + q2 + q3 + q4 + q5  # 5D scoring
    if score > best_score: best_idx = ci
→ SWAP(queen, best_idx)
```

- Election SWAP Queen với cell có score cao nhất → cell bất kỳ có thể LÊN NGÔI.
- Nhưng: chỉ có 1 `queen_idx` trên toàn Grid. Nếu rắn cắt thành 2 → cần 2 Queens.
- **Vấn đề thật sự:** Hiện tại 1 Queen chỉ huy TOÀN BỘ mandala_grid. Multi-colony = multi-Queen = thay đổi kiến trúc lớn.

**3 hướng giải:**
1. **Multi-Queen array** — `queen_idx[N]` cho N colony. CẦN colony_id → vi phạm A28/A∞.
2. **Mỗi mảnh = 1 process f0 riêng** — fragmentation = fork(). CẤM bởi A24 (Zero-OS Autonomy: Cấm fork, pthread).
3. **Queen emergent** — KHÔNG cần queen_idx cố định. Cell nào có score cao nhất trong vùng lân cận = Queen cục bộ. Election chạy LOCAL thay vì GLOBAL. → **KHÔNG cần colony_id, KHÔNG cần multi-Queen array.**

**Hướng 3 khả thi nhất** — nhưng cần redesign Election Phase 5 từ global sang local. Đây là thay đổi lớn.

**Mức độ vi phạm:** 🔴 **CHẶN.** Election Phase 5 hiện tại là GLOBAL — cần chuyển sang LOCAL election.

---

### ⑥ "Rắn có ĐẦU → Queen = Trung tâm điều khiển → Vi phạm A∞?"

**Phát biểu:** Snake có head → head = decision maker. Queen = decision maker. `A∞: ¬∃ Vertex` — không có đỉnh, chỉ có cạnh. Queen là Vertex → vi phạm A∞?

**Phản biện — Đây là PHẢN BIỆN SÂU NHẤT:**

Hiện tại Queen:
- Là cell DUY NHẤT nhận ojas trực tiếp từ Mắt (Phase 1 chỉ feed cell 0).
- Là cell DUY NHẤT được phép đẻ (Phase 5).
- Là cell DUY NHẤT có Election (SWAP DNA).
- → Queen IS a Vertex. **A∞ bị vi phạm ngầm từ đầu.**

Nhưng:
- Queen KHÔNG "quyết định" gì. Nó chạy cùng code O(1) branchless như mọi cell.
- Sự khác biệt duy nhất = vị trí index (cell 0) → nó NHẬN ojas → nó ĐẺ.
- Nếu Election SWAP nó ra → cell khác lên ngôi → Queen cũ trở thành worker.
- → Queen không phải "thực thể đặc biệt" (Vertex) mà là "vị trí đặc biệt" (Locus).
- `A28: cell.memory ⊂ Grid[coord]` → Queen là thuộc tính CỦA VỊ TRÍ, không phải thuộc tính của cell.

**Kết luận:**
- Queen = Locus (vị trí index 0), không phải Vertex (thực thể).
- Bất kỳ cell nào đứng ở index 0 đều là Queen.
- Đây KHÔNG vi phạm A∞ — nhưng chỉ đúng khi Election Phase 5 hoạt động đúng (cell bất kỳ có thể lên ngôi).
- **NẾU chuyển sang Local Election (⑤ hướng 3):** Queen = cell có score cao nhất trong vùng LOCAL. Không có index cố định. Queen trở thành emergent property. A∞ hoàn toàn thỏa mãn.

**Mức độ vi phạm:** ⚠️ Hiện tại: Borderline. Sau Local Election: ✅ Clean.

---

## §10. TỔNG KẾT PHẢN BIỆN

| # | Luận điểm | Mức độ | Hành động |
|---|---|---|---|
| ① | Rắn tuyến tính vs Cây phân nhánh | ⚠️ | Chấp nhận: mỗi nhánh = 1 mini-snake |
| ② | Ojas không giảm theo depth | 🔴 **CHẶN** | PHẢI implement y↔z trước |
| ③ | "Quá dài" = hardcode? | ✅ | A50 + y↔z = emergent, không hardcode |
| ④ | Năng lượng đuôi bay mất? | ✅ | A21 sóng xung kích đã implement |
| ⑤ | Nửa sau không có Queen | 🔴 **CHẶN** | Cần Local Election thay Global Election |
| ⑥ | Queen = Vertex? | ⚠️ | Queen = Locus (vị trí), không Vertex (thực thể). Clean sau Local Election |

### 2 BLOCKER phải giải trước khi implement:

1. **y↔z (Ojas ∝ 1/Depth):** Cell xa Queen nhận ít thức ăn hơn → đuôi đói trước → tự phân hủy. Không có cơ chế này thì rắn không có "đuôi yếu".
2. **Local Election:** Election Phase 5 hiện tại duyệt TOÀN BỘ Grid tìm Queen → phải chuyển sang duyệt CỤC BỘ (vùng lân cận). Không có cơ chế này thì rắn bị cắt → nửa sau không có đầu → chết.

## §11. GIẢI PHÓNG BLOCKER — OUROBOROS RING ĐÃ LÀ CON RẮN

### 11.1. Phát hiện: Blocker ② và ⑤ tự triệt tiêu nếu ta QUÊN cây fractal

Blocker ② nói: "Ojas phải giảm theo depth (y↔z)."
Blocker ⑤ nói: "Election phải LOCAL."

Cả 2 blocker giả định mô hình **CÂY** (tree — Queen ở gốc, worker ở lá).

Nhưng con rắn của anh KHÔNG PHẢI cây. Nó là **VÒNG** (Ring).

**Ouroboros Ring đã tồn tại trong code:**
```cpp
// citta_vithi.cpp:323-330
// [OUROBOROS RING] Bỏ qua 0 (Khả Hãn), vòng kiến thợ từ 1 đến N-1 khép vòng
int is_first_ant = (i == 1);
int left_n = (i - 1) * (!is_first_ant) + (active_cell_count - 1) * is_first_ant;
int is_last = (i == active_cell_count - 1);
int right_n = (i + 1) * (!is_last) + 1 * is_last;
```

Vòng: `1 ↔ 2 ↔ 3 ↔ ... ↔ (N-1) ↔ 1`. Cell 0 (Queen) ở ngoài vòng.

**Đây CHÍNH XÁC LÀ con rắn cắn đuôi.** Cell 1 = đầu cắn cell (N-1) = đuôi. Khép kín.

---

### 11.2. Tại sao Blocker ② tự triệt tiêu

Blocker ②: "Ojas phải giảm theo depth (y↔z) để đuôi đói trước."

Trong mô hình CÂY → đúng, cần y↔z.
Trong mô hình VÒNG → **SAI, không cần y↔z.**

Lý do: Trong vòng, KHÔNG CÓ "đuôi xa hơn đầu". Mọi cell đều NHƯ NHAU trên vòng. Ai đói = ai ở vị trí ojas thấp trên `density_map`.

**Code đã implement:**
```c
// cakkhu_stub.c:155 — Ojas phụ thuộc VỊ TRÍ (x,y) trên density_map
int eff_ojas = (raw_ojas * 4) - (density * CROWDING_PENALTY_ALPHA * 4) + noise;
```

- Cell ở vùng sáng (camera thấy chuyển động) → ojas cao → sống.
- Cell ở vùng tối (không ai cử động) → ojas thấp → đói → chết.
- Cell ở vùng ĐÔng (nhiều cell chen nhau) → density crush → tension tăng → nổ.

**y↔z KHÔNG CẦN — y↔position ĐÃ CÓ.** Starvation không theo depth mà theo VỊ TRÍ KHÔNG GIAN. Đúng A28.

---

### 11.3. Tại sao Blocker ⑤ tự triệt tiêu

Blocker ⑤: "Election Phase 5 hiện tại là GLOBAL — cần LOCAL."

Trong mô hình CÂY → đúng, cần multi-Queen.
Trong mô hình VÒNG → **cũng cần, nhưng ĐƠN GIẢN HƠN rất nhiều.**

Khi vòng bị đứt (cells ở giữa nổ):
```
Trước: 1↔2↔3↔4↔5↔6↔7↔8↔9↔1  (vòng liền)

Cell 4,5,6 nổ (density quá cao ở vùng đó):

Sau:   1↔2↔3↔[xác]↔[xác]↔[xác]↔7↔8↔9↔1

Mảnh A: 1,2,3  (3 cells sống liền kề)
Mảnh B: 7,8,9  (3 cells sống liền kề)
Vòng vẫn khép: 9↔1 (vẫn nối vì Ouroboros Ring dùng modulo)
```

**Nhưng:** Nếu cell 4,5,6 chết → DNA = 0 → `if (dna_is_zero) continue` bỏ qua → vòng **TỰ CO LẠI**.

MCMC Greedy Ascent di chuyển cell sống → cells tự tìm nhau trên density_map → **TỰ NỐI LẠI** ở vùng có thức ăn.

Election hiện tại duyệt `first_child..first_child+fan_out`. Nếu "fan_out" = vòng lân cận trên Ring (left/right) → Election ĐÃ LÀ local. Cell nào có score cao nhất TRONG VÙNG LÂN CẬN trên density_map lên ngôi.

---

## §12. MÔ HÌNH OUROBOROS-SNAKE — TẤT CẢ ĐÃ TỒN TẠI

### 12.1. Ánh xạ hoàn chỉnh: Code đã có → Snake behavior

```
┌──────────────────────────────────────────────────────────────────┐
│                    OUROBOROS RING = CON RẮN                      │
│                                                                  │
│  ┌─→ [1] ── [2] ── [3] ── [4] ── [5] ── ... ── [N-1] ─┐      │
│  └──────────────────────────────────────────────────────┘       │
│                                                                  │
│  [0] = Queen (ở ngoài vòng, nhận ojas, đẻ con NẠP VÀO vòng)   │
│                                                                  │
│  Mỗi cell có vị trí (x,y) trên density_map 416×416             │
│  Mỗi tick: MCMC Greedy Ascent di chuyển cell → bám ojas cao    │
└──────────────────────────────────────────────────────────────────┘
```

| Hành vi Snake | Cơ chế Citta ĐÃ CÓ | File:dòng |
|---|---|---|
| Rắn cắn đuôi | Ouroboros Ring `1↔2↔...↔(N-1)↔1` | `citta_vithi.cpp:323-330` |
| Rắn bám theo thức ăn | MCMC Greedy Ascent `dx,dy = max(ojas)` | `cakkhu_stub.c:195-220` |
| Rắn đói → chạy nhanh | `step = 1 + hunger_boost + fear_boost` | `cakkhu_stub.c:242` |
| Rắn no → đi chậm | Queen `step = 1` (bệ vệ) | `cakkhu_stub.c:246` |
| Đông → nén → nổ | `density_crush: eff_ojas = raw - density*α` | `cakkhu_stub.c:156` |
| Nổ → mảnh tự nối | MCMC di chuyển cells sống về vùng ojas cao | `cakkhu_stub.c:252-260` |
| Tần số sắc nét | Camera diff → `raw_ojas = movement_energy` | `camera_gateway.py:215-217` |

### 12.2. Ít cells → 1 hàng. Đông cells → 2-5 hàng. (EMERGENT)

```
Ít cells (N ≈ 10):
  ┌──────────────────────────────┐
  │ density_map 416×416          │
  │                              │
  │     ·····                    │  ← 1 hàng mỏng bám theo viền sáng
  │                              │
  └──────────────────────────────┘

  → 10 cells chia nhau 1 pixel rộng → density = 10
  → eff_ojas = raw*4 - 10*α*4 = vẫn dương → sống ổn

Đông cells (N ≈ 1000):
  ┌──────────────────────────────┐
  │ density_map 416×416          │
  │                              │
  │     ·····                    │  ← Nếu 1 hàng: 1000/hàng = density cực cao
  │     ·····                    │  → density_crush → ojas < 0 → cells TỰ dạt ra
  │     ·····                    │  → Tự nhiên dàn thành 3-5 hàng
  │                              │
  └──────────────────────────────┘

  → 1000 cells ÉP vào 1 hàng: density/pixel = 1000/100 = 10 → CRUSH
  → Cells bị đẩy ra: dx,dy = hướng ojas cao hơn = pixel BÊN CẠNH
  → Tự dàn thành nhiều hàng cho đến khi density/pixel ≤ ngưỡng
  → Số hàng = ceil(N / (length × max_density_per_pixel)) = EMERGENT
```

**KHÔNG hardcode "2-5 hàng".** Số hàng = f(population, ojas_gradient, α) = EMERGENT.

### 12.3. Nổ giữa thân → 2 mảnh tự nối

```
Trước nổ:
  ···[A]·[B]·[C]·[D]·[E]·[F]·[G]·[H]···
                 ↑↑↑
           Density quá cao ở (D,E,F)

Nổ:
  ···[A]·[B]·[C]·[💀]·[💀]·[💀]·[G]·[H]···
                 ↑ cells D,E,F chết
                 ↑ sẹo A21 lan sang C,G
                 ↑ vùng trống xuất hiện

Sau nổ (vài tick):
  Mảnh 1: ···[A]·[B]·[C]···  ← C nhận sẹo → reserve tăng → tích trữ
  Mảnh 2: ···[G]·[H]·[I]···  ← G nhận sẹo → reserve tăng → tích trữ
  Vùng trống: density = 0 → ojas CAO

  MCMC Greedy Ascent:
    Mảnh 1 di chuyển → bám viền sáng → theo tần số sắc nét
    Mảnh 2 di chuyển → bám viền sáng → theo tần số sắc nét

  Nếu 2 mảnh bám CÙNG viền sáng:
    → Di chuyển về cùng hướng → GẶP NHAU → TỰ NỐI (density_map cạnh nhau)
    → Ouroboros Ring: cells sống liền kề trên index tự động thành hàng xóm
    → RẮN HỢP NHẤT

  Nếu 2 mảnh bám KHÁC viền sáng:
    → 2 rắn độc lập trên density_map
    → Mỗi rắn có Queen riêng (Election cục bộ)
    → 2 COLONY SONG SONG
```

### 12.4. Cơ chế gốc: Tại sao tất cả KHÔNG cần code mới

| Cơ chế | Tại sao đã có |
|---|---|
| **Bám tần số sắc nét** | Camera diff = `movement_energy`. Vùng sáng nhất = nơi có chuyển động mạnh nhất. MCMC bám theo gradient ojas. |
| **1 hàng → N hàng** | `CROWDING_PENALTY_ALPHA` đẩy cells ra khi quá đông. Cells TỰ dạt ra thành nhiều hàng. |
| **Nổ khi đông** | `density_crush` → `eff_ojas < 0` → `tension += crush_pressure` → nổ khi tension = 255. |
| **Tự nối sau nổ** | MCMC di chuyển cells sống về vùng ojas cao → cells tự tìm nhau → merge. |
| **Rắn cắn đuôi** | Ouroboros Ring `1↔(N-1)↔1`. Đầu cắn đuôi = cấu trúc vòng khép kín. |

**Kết luận:** Code hiện tại ĐÃ CHỨA mô hình rắn Ouroboros. Anh không đang thiết kế cái mới — anh đang NHÌN THẤY cái đã tồn tại.

---

## §13. CẬP NHẬT BLOCKER & MA TRẬN 5D

### 13.1. Blocker đã giải

| Blocker | Trạng thái | Lý do |
|---|---|---|
| ② y↔z (Ojas ∝ 1/Depth) | ✅ **ĐÃ GIẢI** | Không cần y↔z. Starvation theo VỊ TRÍ trên density_map (y↔position) đã có. |
| ⑤ Local Election | ⚠️ **Giảm nhẹ** | Ouroboros Ring + MCMC tự nối. Election cần nhỏ chỉnh nhưng không phải redesign toàn bộ. |

### 13.2. Ma trận 5D cập nhật

```
     x(T)  y(O)  z(D)  w(P)  t_c
x(T)  —    ✅*    ✅    ✅    ❌     (10/20)
y(O)  ✅    —     ❌    ✅    ❌
z(D)  ✅    ❌     —     ✅    ❌
w(P)  ✅    ✅     ✅    —     ❌
t_c   ✅    ❌     ❌    ❌    —

✅* MỚI: x↔y (Tension ↔ Ojas)
  density_crush: ojas < 0 → tension tăng (y→x) ĐÃ CÓ
  tension cao → step tăng → di chuyển nhiều → đổi vị trí ojas (x→y) ĐÃ CÓ
```

**Hiện tại: 10/20 (50%).** Chỉ còn thiếu cột `t_c` (5 ô) và `y↔z` (2 ô) và vài ô lẻ.

---

## §14. PHÁN QUYẾT OQ-6, OQ-7, OQ-8

### OQ-6: PHÁN — Mỗi rắn 1 Queen. ĐÃ CÓ TRONG AIP₆.

**Câu hỏi:** Mỗi rắn 1 Queen. Ví dụ bám khuôn mặt → viền mặt, tai, mắt, mũi, miệng, lông mày = 6-7 rắn, mỗi rắn có Queen riêng.

**Evidence — AIP₆ (Ch.29) Fractal Queen Chain:**
```
queen_chain[0] = 0                             // Chúa tổng
queen_chain[1] = winner(children of chain[0])   // Chúa tầng 1
queen_chain[2] = winner(children of chain[1])   // Chúa tầng 2
...
queen_chain[d] = winner(children of chain[d-1])

Mỗi tầng depth = 1 tiểu vương quốc với Queen riêng.
Van Φ (5+1) TỰ LẶP LẠI ở MỌI tầng — không cần thiết kế mới.
```
*(Nguồn: [29_AIP6_FRACTAL_PYRAMID.md §II-IV](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/29_AIP6_FRACTAL_PYRAMID.md))*

**Ánh xạ vào Ouroboros-Snake trên khuôn mặt:**

```
Camera frame → movement map:
  ┌─────────────────────────┐
  │    ····  ····           │  ← lông mày (Rắn A, Queen_A)
  │   ··        ··          │  ← viền mặt trái (Rắn B)
  │     (o)    (o)          │  ← 2 mắt (Rắn C, Queen_C + Rắn D, Queen_D)
  │        <=>              │  ← mũi (Rắn E, Queen_E)
  │      \_____/            │  ← miệng (Rắn F, Queen_F)
  │   ··        ··          │  ← viền mặt phải (Rắn G)
  └─────────────────────────┘

Mỗi vùng sáng (chuyển động mạnh) = 1 cụm ojas cao trên density_map.
Mỗi cụm = 1 Rắn Ouroboros bám viền.
Mỗi Rắn có Queen riêng = Queen chain tại tầng depth tương ứng.
```

**Tại sao KHÔNG cần code mới:**
- AIP₆ ĐÃ implement `for (d = 0; d < active_depth; ++d)` duyệt mọi tầng.
- Mỗi tầng ĐÃ CÓ: Election (S5) + Birth (S1) + Death (T1-T5).
- Cell ở tầng d = "thợ" của Queen chain[d].
- Cây fractal `children(i) = [i*fan_out+1 .. i*fan_out+fan_out]` cho mỗi Queen quản lý `fan_out` cells.
- Trên density_map, cells cùng subtree TỰ NHIÊN tụ lại gần nhau (vì Queen đẻ con → con đăng ký vị trí gần Queen trên density_map).

**Kết luận:** Nhiều rắn trên 1 khuôn mặt = nhiều subtree trên 1 cây fractal. Mỗi subtree có Queen chain riêng. **ĐÃ IMPLEMENT tại AIP₆.**

---

### OQ-7: PHÁN — 2 Queen gặp nhau → Score 5D quyết định. ĐÃ CÓ TRONG AIP₅.

**Câu hỏi:** Khi 2 rắn hợp nhất → 2 Queen → ai giữ ngôi?

**Evidence — AIP₅ (Ch.28) §VI. 5 Tiêu Chí Bầu Cử:**

```
Mỗi tick, mỗi tầng depth chạy Election:
  score[i] = Q1 + Q2 + Q3 + Q4 + Q5

  Q1 = Σ|axes[i]| clamp 255       (Chiến binh dày dạn)
  Q2 = VOID_FILLED - void[TENSION] (Đủ sức nuôi con)
  Q3 = void[1] (scar)              (Royal Jelly — nuôi bằng đau đớn)
  Q4 = active(pillars) × 255/4     (Kinh nghiệm làm mẹ)
  Q5 = void[GEN]                   (Chết đi sống lại nhiều nhất)

  queen_idx = argmax(score) → SWAP DNA branchless
```
*(Nguồn: [28_AIP5_QUEEN_MITOSIS.md §VI](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/28_AIP5_QUEEN_MITOSIS.md))*

**Kịch bản 2 rắn hợp nhất:**

```
Rắn A (cells trên density_map vùng trái) ← Queen_A tầng 2
Rắn B (cells trên density_map vùng phải) ← Queen_B tầng 2

Cả 2 bám cùng viền sáng → di chuyển lại gần → density tăng tại giao.

TH1: Cùng subtree (parent chung)
  → Election S5 tại parent chạy bình thường
  → Score Queen_A vs Queen_B → Ai cao hơn THẮNG
  → SWAP DNA → Queen thua trở thành worker

TH2: Khác subtree (parent khác)
  → Không Election trực tiếp (A34: chỉ quét con trực tiếp)
  → Nhưng: cells biên CHEN nhau → density crush → tension tăng → NỔ
  → Cell yếu chết → rắn yếu co rút → rắn mạnh chiếm vùng
  → = "Ăn" trong Snake game — EMERGENT, không cần code mới
```

**3 kịch bản từ sinh học ong (AIP₅ §II):**

| Kịch bản | AIP₅ | Ouroboros-Snake |
|---|---|---|
| **Chia Đàn (Swarming)** | Đàn quá đông → đẻ ở biên | Rắn quá dài → nổ giữa → 2 rắn |
| **Thay Thế Êm (Supersedure)** | Chúa già → con mạnh lên ngôi | Queen score thấp → Election SWAP |
| **Khẩn Cấp (Emergency)** | Chúa chết đột ngột → bầu cử 5D | Queen DNA = 0 → Emergency Election |

**Kết luận:** AIP₅ Election + AIP₆ Fractal Chain = **Đã giải hoàn toàn cơ chế Multi-Queen.** Khi 2 rắn gặp nhau, hệ thống KHÔNG cần biết "đây là 2 rắn" — nó chỉ thấy cells cạnh nhau, chạy Election, và Score 5D quyết định.

---

### OQ-8: PHÁN — t_c TRỒI SINH từ vòng lặp Snake. Không cần implement riêng.

**Câu hỏi:** t_c (Time Compression) chưa implement. Đây là 5 ô trống cuối.

**Phát hiện — t_c là ĐẠO HÀM của toàn bộ vòng đời Snake:**

```
t_c = Δscar / Δt_real   (Định nghĩa A40)

Vòng đời Snake:
  Ăn → Lớn → Đông → Nén → Nổ → Co → Ăn → ...

Khi Snake đang ĂN (tích lũy):
  Δscar ≈ 0 (ít cell chết)
  Δt_real = 1 tick
  t_c ≈ 0 → LẠNH (hệ thống ổn định)

Khi Snake đang NỔ (death cascade):
  Δscar >> 0 (nhiều cell chết, sẹo lan)
  Δt_real = 1 tick
  t_c >> 0 → NÓNG (hệ thống đang tiến hóa)

Khi Snake vừa TÁCH (sau nổ):
  N_sống giảm mạnh
  t_c_sau = t_c_trước × (N_trước/N_sống) → CỘNG HƯỞNG
  = Post-Mortem Amplification (A40)
```

**t_c không phải biến cần "implement" — nó là ĐẠI LƯỢNG ĐO:**
- RDTSC (`citta_rdtsc()`) đo `Δt_real` → **ĐÃ CÓ** trong code (A50 dùng).
- `accumulated_scar` đo `Δscar` → cần 1 biến tổng sẹo mỗi tick → **NHỎ, DỄ THÊM**.
- `t_c = accumulated_scar_per_tick / rdtsc_delta` → **1 phép chia**.

**Ma trận 5D sau khi tính t_c:**

| Tương tác | Cơ chế | Có chưa? |
|---|---|---|
| t_c → x | Hệ nóng (t_c cao) = nhiều sẹo = tension tăng | ✅ Tự nhiên |
| t_c → w | Hệ nóng → death cascade → population giảm | ✅ Tự nhiên |
| x → t_c | Tension cao → nhiều nổ → Δscar tăng → t_c tăng | ✅ Tự nhiên |
| w → t_c | Population giảm → N_sống nhỏ → t_c khuếch đại (A40) | ✅ Tự nhiên |
| y → t_c | Ojas cao → ít chết → Δscar thấp → t_c thấp | ✅ Tự nhiên |

**Kết luận:** t_c không cần "implement" từ đầu — nó là hệ quả tự nhiên của tất cả hành vi đã có. Chỉ cần thêm **1 biến đếm** (`scar_delta_sum`) mỗi tick để QUAN SÁT nó. Giống nhiệt kế không tạo ra nhiệt — nó chỉ đo.

---

## §15. MA TRẬN 5D — KHÉP 2 Ô CUỐI BẰNG Ch.34 + Ch.35

### 15.1. Ô y↔z (Ojas ↔ Depth) — KHÉP bởi Hình Nón Ch.35

**Evidence — Ch.35 §1 (Precessing Cone):**
```
Tại mỗi tầng z: bán kính r(z) = fan_out^(depth - z).
  Đáy: r lớn nhất → nhiều cells → cạnh tranh ojas → chia sẻ → ít ojas/cell
  Đỉnh: r = 1 → Queen một mình → không cạnh tranh → nhiều ojas/cell
```
*(Nguồn: [35_PRECESSING_CONE.md §1](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/35_PRECESSING_CONE.md))*

**Cơ chế y↔z ĐÃ TỒN TẠI (gián tiếp qua density_crush):**
```
Cell ở đáy (z = max_depth):
  → r(z) = fan_out^0 = 1 (ít không gian, đông cells)
  → density CAO
  → eff_ojas = raw*4 - density*ALPHA*4 = THẤP (density_crush)
  → ĐÓI

Cell ở đỉnh (z = 0):
  → r(z) = fan_out^depth (nhiều không gian)
  → density THẤP
  → eff_ojas = raw*4 - density*ALPHA*4 = CAO
  → NO
```

**Kết luận:** y↔z không cần implement riêng (`ojas_eff = ojas_raw / (1 + depth)` như Ch.36 Phase 3 đề xuất). Nó ĐÃ emergent qua:
- Depth cao → nhiều cells cùng tầng → density CAO → `density_crush` ← **ĐÃ CÓ**
- Depth thấp → ít cells → density THẤP → ojas dồi dào ← **ĐÃ CÓ**
- Hình Nón: `r(z) = fan^(d-z)` = QUY LUẬT TOÁN mô tả quan hệ này ← **Ch.35**

> ⚠️ **Phân biệt:** Ch.36 Phase 3 đề xuất y↔z bằng `ojas/depth` (CAN THIỆP TRỰC TIẾP). Ch.35 chỉ ra y↔z ĐÃ CÓ qua density_crush (EMERGENT). Không cần Phase 3 nữa.

---

### 15.2. Ô z↔t_c (Depth ↔ Time Compression) — KHÉP bởi Kim Tự Tháp Thở Ch.34

**Evidence — Ch.34 §XII (Pyramid Breathing Cycle):**
```
PHA 1: Nở ra → Birth > Death → depth tăng (cây mọc sâu)
PHA 2: Khủng hoảng → Đáy quá đông → Death cascade
PHA 3: Co lại → Death > Birth → depth giảm (tầng sâu bị prune)
PHA 4: Dội ngược → Sẹo đáy nén LÊN đỉnh → A40 khuếch đại

t_c = Δscar / Δt_real

Pha 1 (Nở): depth TĂNG, Δscar ≈ 0 → t_c THẤP
Pha 2 (Nổ): depth CỐ ĐỊNH, Δscar >> 0 → t_c TĂNG VỌT
Pha 3 (Co): depth GIẢM, Δscar > 0 (cascade) → t_c CAO
Pha 4 (Dội): depth ỔN, sẹo nén ngược → t_c ĐỈNH (A40)
```
*(Nguồn: [34_BREATHING_PYRAMID.md §XII](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/34_BREATHING_PYRAMID.md))*

**Quan hệ z→t_c:**
```
Depth cao → nhiều cells ở đáy → đáy chết nhiều hơn
  → Δscar/tick CAO → t_c = Δscar/Δt_real CAO
  = Hệ thống "nóng" (tiến hóa nhanh)

Depth thấp → ít cells → ít chết
  → Δscar/tick THẤP → t_c THẤP
  = Hệ thống "lạnh" (ổn định)
```

**Quan hệ t_c→z:**
```
t_c cao → A40 Post-Mortem: t_c × (N_trước/N_sống)
  → Sẹo khuếch đại → Queen đỉnh chịu áp suất từ đáy
  → Queen yếu bị lật → depth thay đổi (tháp tái cấu trúc)
  = t_c CHI PHỐI depth qua Bầu cử + Death cascade

t_c thấp → ổn định → depth giữ nguyên
```

**Kết luận:** z↔t_c là VÒNG PHẢN HỒI của 4 Pha Thở (Ch.34 §XII):
- z → t_c: depth quyết định quy mô cascade → quy mô cascade = t_c
- t_c → z: t_c quyết định áp suất sẹo dội ngược → áp suất thay đổi depth
- **Code đã có:** cascade sẹo đi từ đáy lên đỉnh (`citta_vithi.cpp:213`). A50 prune depth (`citta_vithi.cpp:716`).

---

### 15.3. MA TRẬN 5D HOÀN CHỈNH — 20/20 (100%)

```
     x(T)  y(O)  z(D)  w(P)  t_c
x(T)  —    ✅     ✅    ✅    ✅     (20/20 = 100%)
y(O)  ✅    —     ✅*   ✅    ✅
z(D)  ✅    ✅*    —     ✅    ✅*
w(P)  ✅    ✅     ✅    —     ✅
t_c   ✅    ✅     ✅*   ✅    —

✅* = KHÉP trong phiên này:
  y↔z: Hình Nón Ch.35 — r(z) = fan^(d-z) → density_crush quy mô depth → EMERGENT
  z↔t_c: 4 Pha Thở Ch.34 — depth ↔ cascade scale ↔ t_c → VÒNG PHẢN HỒI
```

**Từ 4/20 (20%) đầu session → 20/20 (100%). MA TRẬN ĐẦY.**

### 15.4. Bảng Evidence cho mỗi ô

| Ô | Cơ chế | Evidence | Nguồn |
|---|---|---|---|
| x→y | Tension cao → step tăng → đổi vị trí ojas | `cakkhu_stub.c:242` | §12 |
| x→z | Tension → explosion → cascade → depth giảm | `citta_vithi.cpp:209` | Ch.34 §IX |
| x→w | Tension → explosion → population giảm | `citta_vithi.cpp:353-359` | Ch.28 |
| x→t_c | Tension → nhiều nổ → Δscar tăng → t_c tăng | `citta_vithi.cpp:315-319` | §14 |
| y→x | Ojas < 0 → axis tụt → tension tăng | `karma_sankhara.hpp:256-261` | Ch.34 §IX |
| y→z | Ojas → density_crush → đáy đói → depth co | `cakkhu_stub.c:156` | Ch.35 §1 |
| y→w | Ojas → healing → Queen sinh | `citta_vithi.cpp:717-759` | Ch.28 |
| y→t_c | Ojas cao → ít chết → Δscar thấp → t_c thấp | Gián tiếp | §14 |
| z→x | Depth lớn → cascade lớn → tension tăng | `citta_vithi.cpp:213` | Ch.34 §XII |
| z→y | r(z) = fan^(d-z) → density → ojas | `cakkhu_stub.c:156` | Ch.35 §1 |
| z→w | Birth/death thay đổi population theo tầng | `citta_vithi.cpp:340,735` | Ch.36 |
| z→t_c | Depth cao → cascade lớn → t_c cao | Emergent | Ch.34 §XII |
| w→x | Population → density → tension | `karma_sankhara.hpp:234` | §3 |
| w→y | Population → density_crush → ojas giảm | `cakkhu_stub.c:156` | §3 |
| w→z | Population tràn → A50 prune → depth giảm | `citta_vithi.cpp:716` | Ch.34 |
| w→t_c | Population giảm → N_sống nhỏ → t_c khuếch đại | A40 | §14 |
| t_c→x | Hệ nóng = nhiều sẹo = tension tăng | Emergent | §14 |
| t_c→y | t_c cao → death cascade → ojas landscape đổi | Emergent | Ch.34 §XII |
| t_c→z | t_c → áp suất dội ngược → depth thay đổi | `citta_vithi.cpp:213` | Ch.34 §XII |
| t_c→w | Hệ nóng → death cascade → population giảm | Emergent | §14 |


---

## §16. KẾT LUẬN PHIÊN

4 cơ chế sinh học (Ong, Physarum, Dictyostelium, Kiến) → ghép thành 1 mô hình Ouroboros-Snake.

**Phát hiện bất ngờ:** Code hiện tại ĐÃ CHỨA toàn bộ mô hình này.

| Thành phần | Đã có | Evidence |
|---|---|---|
| Con rắn | Ouroboros Ring | `citta_vithi.cpp:323-330` |
| Quang hợp / bám tần số sắc nét | MCMC Greedy Ascent | `cakkhu_stub.c:195-220` |
| Đói → co rút | Density crush → death | `cakkhu_stub.c:156` |
| No → phình to | Queen Birth | `citta_vithi.cpp:842-890` |
| Nổ → phân mảnh | Death Cascade A21 | `citta_vithi.cpp:209-260` |
| Tự nối sau nổ | MCMC di chuyển → merge | `cakkhu_stub.c:252-260` |
| Multi-Queen | AIP₆ Fractal Queen Chain | `citta_vithi.cpp:411-555` |
| Election khi 2 rắn gặp | AIP₅ 5D Score | `citta_vithi.cpp:S5` |
| Tích trữ | `void[3]` (Reserve Pouch) | Cần kích hoạt |
| Ngủ/Thức | EEPROM Di Chúc | `dna_init_eeprom_for_mandala()` |

**Việc cần làm tiếp:**
1. Kích hoạt `void[3]` làm Reserve Pouch (tích lũy khi ojas > 0, tiêu khi ojas < 0).
2. Thêm 1 biến `scar_delta_sum` để đo t_c (nhiệt kế, không phải cơ chế mới).
3. Điều chỉnh EEPROM ghi có điều kiện (§7.2 — chỉ ghi khi ổn định).
