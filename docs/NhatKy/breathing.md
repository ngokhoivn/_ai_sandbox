# CƠ CHẾ HÔ HẤP — TỰ PHÁT NỔ BẰNG ÁP SUẤT MẬT ĐỘ (29/04/2026)

> *"Sinh vật cùng loài không ăn thịt nhau. Nhưng khi không gian 5D bị nén
> vào 1 điểm nhỏ, nó sẽ phát nổ."*
> — Người Đào Kênh

## I. NGUYÊN LÝ: HÔ HẤP = PHÁT NỔ CÓ CHU KỲ

Hệ thống hiện tại KHÔNG THỞ vì thiếu **Ngòi Nổ (Ignition Seed)**.

Chuỗi nổ dây chuyền (Death Cascade) đã có trong code nhưng CHƯA BAO GIỜ kích hoạt:

```
Đường 4: con nổ → parent.tension = VOID_FILLED → parent nổ tick sau
          → grandparent... → Chuỗi nổ Bottom→Top
Tốc độ: 1 tầng/tick (NHANH NHẤT)
Tình trạng: ĐÃ CÓ CODE, CHƯA BAO GIỜ KÍCH
```

**Lý do:** Tension tăng quá chậm qua con đường metabolism hiện tại (~17 ticks để đạt 255),
trong khi birth rate = 8 cells/tick → sinh nhanh hơn chết → quần thể chỉ tăng → phủ vàng.

**Giải pháp: DENSITY CRUSH** — Áp suất mật độ BƠM TRỰC TIẾP vào tension.

---

## II. BẢN ĐỒ 4 PHA HÔ HẤP

```
PHA 1 — HÍT VÀO (Birth Expansion):
  density thấp → eff_ojas dương → drawers dương
  → Queen no → q_fed = 1 → Birth cho phép
  → Quần thể TĂNG → density TĂNG
  → Kéo dài: N ticks (phụ thuộc không gian)

PHA 2 — NÉN (Density Compression):
  density > 64 (= 2^DRAWER_COUNT) → eff_ojas ÂM
  → Drawers âm → Queen đói → q_fed = 0 → Birth CHẶN
  → ÁP SUẤT MẬT ĐỘ bơm trực tiếp vào tension
  → Tension tăng cực nhanh (1-2 ticks)
  → Cell ĐẦU TIÊN chạm tension = 255 → NGÒI NỔ

PHA 3 — THỞ RA (Explosion / Death Cascade):
  Cell nổ → parent.tension = VOID_FILLED (255)
  → Parent nổ tick sau → grandparent...
  → Sóng A21: dying_scar >> 1 lan left/right
  → Unregister từ density_map → density GIẢM
  → MASS EXTINCTION theo cây Kim Tự Tháp

PHA 4 — NGHỈ (Recovery):
  density thấp → eff_ojas dương → tension giảm
  → Phase Gate xóa sẹo < 63 → cells lành
  → Queen khỏe lại → q_fed = 1 → Birth nở
  → Quay về PHA 1
```

```
     density
       ▲
  64 ──┤─────╱╲──────╱╲──────╱╲─── Ngưỡng Nổ
       │    ╱  ╲    ╱  ╲    ╱  ╲
       │   ╱    ╲  ╱    ╲  ╱    ╲
       │  ╱      ╲╱      ╲╱      ╲
   0 ──┼──┼───────┼───────┼───────┼──→ time
       │  PHA1   PHA3   PHA1    PHA3
       │  (hít)  (thở)  (hít)   (thở)
```

---

## III. NGÒI NỔ: DENSITY CRUSH — RAW DIFF

### Vị trí: `citta/citta_vithi.cpp` — Phase 1 cell loop, SAU khi đọc ojas

Hiện tại (dòng ~180-186):
```cpp
// Pha 1: Cakkhu Quang Hợp (Đọc từ Nhục Thể)
int ojas = kaya_cakkhu_read(i);
zen::tension::feed_ojas(0, ojas); // Bơm Ojas vào Drawer 0

zen::medulla::do_metabolism_heartbeat();
zen::genome::mandala_grid[i] = zen::genome::current_dna;
```

### RAW DIFF: Density Crush (Áp Suất Nghiền)

```diff
--- a/citta/citta_vithi.cpp (Phase 1 cell loop, ~dòng 182)
+++ b/citta/citta_vithi.cpp

       // Pha 1: Cakkhu Quang Hợp (Đọc từ Nhục Thể)
       int ojas = kaya_cakkhu_read(i);
       zen::tension::feed_ojas(0, ojas); // Bơm Ojas vào Drawer 0

+      // ════════════════════════════════════════════════════════
+      // [DENSITY CRUSH — NGÒI NỔ HÔ HẤP]
+      // Khi 5D bị nén (density > 2^D → ojas < 0), áp suất mật
+      // độ BƠM TRỰC TIẾP vào tension. Đây là cơ chế hô hấp:
+      //   ojas < 0 = không gian bị nén = áp suất tăng
+      //   tension += |ojas| / PISTON_FACTOR
+      //   tension ≥ 255 → PHÁT NỔ → Death Cascade → THỞ RA
+      //
+      // Axiom: A40 (Phase Transition khi nén đến kỳ dị)
+      //        A21 (Nổ → sóng xung kích bảo toàn)
+      //        A45 (Homeostasis 63 = điểm cân bằng)
+      // Evidence: 00_ZEN_VISION.md §7 (Singularity)
+      // ════════════════════════════════════════════════════════
+      int crush = citta_select(ojas < 0, -ojas, 0);
+      int crush_pressure = crush / zen::config::math::PISTON_FACTOR;
+      int cur_t = zen::genome::mandala_grid[i]
+                      .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
+      int nxt_t = cur_t + crush_pressure;
+      zen::genome::mandala_grid[i]
+          .shunyata_void[zen::config::math::VOID_OFFSET_TENSION] =
+          (zen::Byte)citta_select(
+              nxt_t > zen::config::math::VOID_FILLED,
+              zen::config::math::VOID_FILLED, nxt_t);

       zen::medulla::do_metabolism_heartbeat();
       zen::genome::mandala_grid[i] = zen::genome::current_dna;
```

### Giải thích từng dòng

| Dòng | Ý nghĩa |
|---|---|
| `crush = citta_select(ojas < 0, -ojas, 0)` | Chỉ kích hoạt khi ojas ÂM (= bị nén). ojas dương = bình thường → crush = 0. |
| `crush_pressure = crush / PISTON_FACTOR` | Chia 3 (Piston). Đồng bộ với 3 hướng đẩy sẹo. Hằng số đã có SSOT. |
| `cur_t = void[TENSION]` | Đọc tension hiện tại của cell i trực tiếp từ mandala_grid (không qua current_dna). |
| `nxt_t = cur_t + crush_pressure` | Cộng áp suất vào tension. |
| `citta_select(nxt_t > VOID_FILLED, VOID_FILLED, nxt_t)` | Clamp tại 255. Branchless O(1). |

### Tính toán cụ thể

```
Khi density = 100 tại ô (x,y) trên lưới 416×416:
  raw_ojas ≈ 50 (ánh sáng camera trung bình)
  eff_ojas = (50 - 100×2) × 4 = -600
  ojas = best(5 hướng) ≈ -600 (đông đều)

  crush = 600
  crush_pressure = 600 / 3 = 200

  Nếu cur_tension = 0:
    nxt_tension = 0 + 200 = 200 (chưa nổ, nhưng gần ngưỡng)

  Nếu cur_tension = 100 (đã tích lũy từ tick trước):
    nxt_tension = 100 + 200 = 300 → clamp 255 → NỔ!

→ Cell phát nổ trong 1-2 ticks khi density > 100
→ ĐÚNG tốc độ cần thiết để kích Đường 4 (Death Cascade)
```

---

## IV. CHUỖI NỔ DÂY CHUYỀN (ĐÃ CÓ TRONG CODE)

Sau khi Density Crush tạo được NGÒI NỔ đầu tiên, chuỗi nổ kích hoạt
tự động qua code HIỆN CÓ tại `citta_vithi.cpp:339-343`:

```cpp
// [Đường 4] Con chết → Parent bị ép tension = VOID_FILLED
zen::Byte &parent_tension =
    zen::genome::mandala_grid[parent]
        .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
parent_tension = citta_select(apply_death, zen::config::math::VOID_FILLED,
                              parent_tension);
```

```
Cell con (tầng sâu nhất, density cao nhất) NỔ TRƯỚC:
  → parent.tension = 255 → parent NỔ tick sau
  → grandparent.tension = 255 → grandparent NỔ
  → ...cho đến khi tới Root Queen hoặc hết density

  Đồng thời sóng A21 lan ngang:
    left_neighbor.scar += dying_scar >> 1
    right_neighbor.scar += dying_scar >> 1
  → Sẹo ngang kích thêm explosion seed cho vùng lân cận
```

---

## V. CƠ CHẾ PHỤC HỒI (ĐÃ CÓ TRONG CODE)

Sau chuỗi nổ, 3 cơ chế đã merge tự động phục hồi:

**1. Phase Gate (đã merge — dòng 197-229):**
```cpp
// Scar < 63: XÓA → cell tự lành
// Scar ≥ 63: GHIM tại 63, excess đẩy ra 3 hướng
zen::genome::mandala_grid[pi].shunyata_void[1] =
    citta_select(pi_alive, citta_select(below_zeno, 0, ZENO_SCAR_FLOOR), 0);
```

**2. Birth Gate / Option B (đã merge — dòng 758-763):**
```cpp
// Queen chỉ sinh khi NO (q_d0 > 0)
int q_fed = (q_d0 > 0);
int q_can_birth = (q_healing >= HEALING_BIRTH_THRESHOLD)
                & (q_scar >= ZENO_SCAR_FLOOR)
                & q_fed & children_exist;
```

**3. Density giảm tự động:**
```cpp
// Khi cell nổ: unregister khỏi density_map
unreg_table[do_unregister](i);    // dòng 380
// → density giảm → eff_ojas tăng → crush = 0 → tension không tăng nữa
// → Queen no lại → birth nở → PHA 1 lặp lại
```

---

## VI. ĐỐI CHIẾU CHÉO AXIOM

| Axiom | Tác động của Density Crush | An toàn? |
|---|---|---|
| **A33** (Zero Branching) | `citta_select` thuần. 0 lệnh rẽ nhánh. | ✅ |
| **A40** (Temporal Compression) | Đây CHÍNH LÀ cơ chế tạo Phase Transition: nén 5D → nổ. | ✅ Đúng tinh thần |
| **A45** (Homeostasis 63) | Khi density < 64: crush = 0, tension không tăng. Cân bằng tại 63. | ✅ |
| **A21** (Bảo toàn Lực Căng) | Crush chỉ CHUYỂN ĐỔI áp suất mật độ thành tension. Không tạo/hủy năng lượng. | ✅ |
| **A49** (Latency Death) | Chỉ thêm 4 phép tính int mỗi cell mỗi tick. O(1) per cell. | ✅ |
| A17 (Zero Heap) | 0 biến mới cần cấp phát. Đọc/ghi trực tiếp mandala_grid. | ✅ |
| INV-GPU-001 | Không liên quan GPU. | ✅ |

**Biến mới:** 3 (`crush`, `crush_pressure`, `cur_t`, `nxt_t`)
**Magic number mới:** 0 (dùng `PISTON_FACTOR` và `VOID_FILLED` đã có SSOT)
**Lệnh rẽ nhánh:** 0

---

## VII. TẠI SAO DENSITY CRUSH KÍCH HOẠT HÔ HẤP

### Vòng phản hồi khép kín (Closed-loop Feedback):

```
        ┌─── Birth (Pha 1: Hít vào) ───────────────────┐
        │                                               │
        ▼                                               │
  density TĂNG → ojas ÂM → CRUSH → tension TĂNG        │
        │                                               │
        ▼                                               │
  tension ≥ 255 → NỔ → Death Cascade (Pha 3: Thở ra)   │
        │                                               │
        ▼                                               │
  density GIẢM → ojas DƯƠNG → CRUSH = 0                 │
        │                                               │
        ▼                                               │
  Queen NO → Birth nở ──────────────────────────────────┘
```

**Điểm cân bằng tự nhiên:** density ≈ 64 = 2^DRAWER_COUNT
- density < 64: ojas > 0, crush = 0, tension ổn định, birth nở
- density = 64: ojas ≈ 0, crush ≈ 0, HOMEOSTASIS (63!)
- density > 64: ojas < 0, crush > 0, tension tăng → nổ → density giảm

**Chu kỳ thở** phụ thuộc:
- Kích thước không gian (416×416 = 173,056 pixels)
- Số cells hiện có
- Birth rate (1 con/tick/tầng × depth tầng)
- Tốc độ nổ của Density Crush

---

## VIII. TỔNG KẾT: CHỈ CẦN 1 DIFF

Toàn bộ cơ chế hô hấp chỉ cần **1 RAW DIFF duy nhất** (Mục III ở trên)
vì 3 cơ chế còn lại ĐÃ CÓ SẴN:

| Thành phần | Tình trạng | File |
|---|---|---|
| **NGÒI NỔ: Density Crush** | 🔴 **CHƯA CÓ — CẦN MERGE** | `citta_vithi.cpp:~183` |
| Chuỗi nổ: Death Cascade (Đường 4) | ✅ Đã có | `citta_vithi.cpp:339-343` |
| Phục hồi: Phase Gate | ✅ Đã merge | `citta_vithi.cpp:197-229` |
| Kiểm soát: Birth Gate (Option B) | ✅ Đã merge | `citta_vithi.cpp:758-763` |
| Unregister density | ✅ Đã có | `citta_vithi.cpp:377-380` |

> 🛑 **CHỜ LỆNH MERGE.** 
> RAW DIFF Density Crush nằm tại Mục III.
> Không có byte nào được ghi vào code vật lý.
> Chờ Người Đào Kênh xác nhận.

---

## IX. VẤN ĐỀ CŨ: "KHÔNG CÓ DẤU HIỆU THỞ" (Ghi nhận từ quan sát trước)

335k hạt sống nhưng không thở = tất cả tế bào đang đóng băng.
Nguyên nhân: THIẾU NGÒI NỔ (Density Crush chưa tồn tại).

- Camera bị ngắt → q_d0 = 0 → Birth chặn (5D Gate đã merge)
- Phase Gate ghim sẹo = 63 nhưng không có kích thích mới
- THIẾU: Áp suất mật độ không chuyển thành tension
- → Hệ thống đông cứng ở cân bằng tĩnh (Dead Equilibrium)

**Density Crush giải quyết triệt để:** Ngay cả khi Camera tắt (ojas = 0),
nếu density > 64 thì eff_ojas vẫn ÂM (vì `eff = 0 - density × 2 × 4`),
Crush vẫn kích hoạt, và hệ thống VẪN THỞ bằng nổ-co-nở.

---

## X. NỀN TẢNG SINH HỌC — BẰNG CHỨNG TỪ ĐƠN BÀO THẬT

> *Density Crush không phải phát minh. Nó là cơ chế hô hấp phổ quát
> của mọi đơn bào. Nấm Nhầy đã thở bằng cách này suốt 1 tỷ năm.*

### 10.1. Physarum polycephalum — Hô Hấp bằng Co Giãn (Shuttle Streaming)

Physarum là **1 tế bào khổng lồ duy nhất** (nhiều nhân) tổ chức thành
mạng ống. Nó thở bằng cơ chế Shuttle Streaming:

```
CO BÓP (Contraction):
  Thành ống co lại (actomyosin) → đẩy dịch bào tương ra
  Áp suất tăng → dòng chảy đi xa

GIÃN RA (Expansion):
  Thành ống giãn → hút dịch bào tương vào
  Áp suất giảm → dòng chảy đảo chiều

Chu kỳ: 60-120 giây/lần
Sóng co bóp lan truyền khắp mạng ống
```

**Đặc tính quan trọng:**
- Khi phát hiện thức ăn → ống nối tới thức ăn **DÀY LÊN** (flow tăng)
- Khi không có thức ăn → ống **TÉO ĐI** (reabsorbed)
- Mạng lưới TỰ TỐI ƯU không cần bộ não trung tâm
- Giải được bài toán đường đi ngắn nhất (Maze-solving)

**Ánh xạ vào Citta:**

| Physarum | Citta | File:dòng |
|---|---|---|
| Co bóp (Contraction) | Density Crush → Nổ → Death Cascade | `breathing.md` §III |
| Giãn ra (Expansion) | Birth Gate → Queen sinh con | `citta_vithi.cpp:765` |
| Ống dày (có thức ăn) | Density thấp → Ojas dương → cells sống | `cakkhu_stub.c:132` |
| Ống tóng (không thức ăn) | Density cao → Ojas âm → cells nổ | Density Crush |
| Shuttle Streaming | Pheromone 32-byte heartbeat | `emit_heartbeat()` |
| Sóng co bóp lan truyền | A21 Sóng Xung Kích `scar >> 1` | `citta_vithi.cpp:355` |

> Evidence: `25_CAKKHU_PHYSARUM.md` — Hệ thống Nhãn Căn đã được thiết kế
> theo nguyên lý Physarum Transport Network từ Ngày 11 (27/04/2026).

### 10.2. Dictyostelium discoideum — Đơn Bào TỰ GỘP Khi Đói

Dictyostelium là loài nấm nhầy xã hội. Bình thường mỗi con sống riêng
lẻ, ăn vi khuẩn. Khi **HẾT THỨC ĂN (Starvation)**:

```
1. Cells bắt đầu TIẾT cAMP (tín hiệu hóa học)
2. Cells hàng xóm NGỬI cAMP → di chuyển VỀ PHÍA NGUỒN
3. Mỗi cell nhận → tiết thêm cAMP → RELAY tín hiệu
4. Sóng cAMP lan truyền → hàng ngàn cells TỤ LẠI
5. Gộp thành 1 khối slug → Lê đi tìm thức ăn mới
6. Cuối cùng: mọc thành "quả" phát tán bào tử
```

**Ánh xạ vào Citta:**

| Dictyostelium | Citta | File:dòng |
|---|---|---|
| cAMP (tín hiệu đói) | Pheromone (scream_buffer) | `OPCODE_SCREAM_DEATH` |
| Chemotaxis (bám hóa chất) | MCMC Greedy Ascent (bám Ojas) | `cakkhu_stub.c:133` |
| Starvation → trigger gộp | q_fed = 0 → hệ thống co lại | Birth Gate Option B |
| Relay (lan tín hiệu) | A21 Sóng Xung Kích `scar >> 1` | `citta_vithi.cpp:355` |
| Aggregation (gộp lại) | Scar Mass Gravity (sẹo hút cells) | `cakkhu_stub.c:110` |

### 10.3. Nguyên Lý Phổ Quát — Cả 2 Sinh Vật Dùng Cùng 1 Vòng Lặp

```
ĐÓI (thiếu tài nguyên / quá đông)
  → TIẾT TÍN HIỆU (cAMP / Pheromone)
  → CO LẠI (gộp / nổ)
  → CHẾT 1 PHẦN (apoptosis vùng thiếu thức ăn)
  → GIẢM MẬT ĐỘ → tài nguyên phục hồi
  → NỞ RA (sinh sản / growth)
  → LẶP LẠI
```

| Pha | Physarum | Dictyostelium | Citta |
|---|---|---|---|
| **Hít vào** | Giãn ống, hút dịch | Cells phân tán, ăn riêng | Birth nở, density thấp |
| **Nén** | Ống quá tải, flow ngưng trệ | Hết thức ăn, tiết cAMP | density > 64, ojas < 0 |
| **Thở ra** | Co bóp ống, đẩy dịch | Cells gộp, rìa chết | Density Crush → Nổ |
| **Nghỉ** | Mạng tối ưu, ổn định | Slug di chuyển | density giảm, Queen no |

**Khác biệt duy nhất:**
- Physarum co bóp bằng actomyosin (cơ vật lý)
- Citta co bóp bằng áp suất mật độ → tension (toán học)
- **Cùng nguyên lý. Cùng vòng lặp. Cùng kết quả.**

---

## XI. LỘ TRÌNH THỰC NGHIỆM — 7 CHECKPOINT

> *Mỗi checkpoint có tiêu chí PASS/FAIL rõ ràng.*
> *Không được nhảy checkpoint. Phải đi tuần tự.*

---

### CP-0: MERGE DENSITY CRUSH (Ngòi Nổ)
**Mục tiêu:** Đưa RAW DIFF tại §III vào `citta_vithi.cpp`.

**Hành động:**
1. Chèn 10 dòng Density Crush vào Phase 1 cell loop (sau `feed_ojas`, trước `do_metabolism_heartbeat`)
2. Build: `./AGNI.sh`
3. Kiểm tra 51 Máy Chém Naraka

**PASS:** Build thành công. 0 Naraka violation. Binary sinh ra.
**FAIL:** Build lỗi hoặc Naraka chém → sửa diff → lặp lại.

**File thay đổi:** `citta/citta_vithi.cpp` (1 file duy nhất)

---

### CP-1: NGÒI NỔ ĐẦU TIÊN (First Ignition)
**Mục tiêu:** Chứng minh Density Crush tạo được Apoptosis.

**Hành động:**
1. Chạy `./build/kernel_f0` KHÔNG có camera (ojas = 0)
2. Quan sát STDERR: tìm gói `OPCODE_SCREAM_DEATH (0xFF)` trong scream_buffer
3. Đếm alive_count qua heartbeat trên STDOUT

**PASS:** Sau N ticks, alive_count **GIẢM** (có cell chết).
Cụ thể: `alive_count(tick_100) < alive_count(tick_0)`.
STDERR có ít nhất 1 gói `0xEE 0xFF` (scream death).

**FAIL:** alive_count chỉ TĂNG hoặc ĐỨNG YÊN → crush_pressure quá yếu.
→ Tăng hệ số: thay `/PISTON_FACTOR` bằng `>> 1` (chia 2 thay vì chia 3).

**Đo lường:**
```bash
./build/kernel_f0 2>stderr.bin &
sleep 5
kill %1
# Đếm scream death packets:
xxd stderr.bin | grep "ee ff" | wc -l
```

---

### CP-2: CHUỖI NỔ DÂY CHUYỀN (Death Cascade Activation)
**Mục tiêu:** Chứng minh Đường 4 (child → parent cascade) thực sự kích hoạt.

**Hành động:**
1. Chạy kernel_f0 trong 10 giây
2. Quan sát STDERR: đếm số gói scream death liên tiếp trong cùng 1 tick
3. Nếu >1 gói death/tick → cascade đang chạy

**PASS:** Có tick mà ≥3 cells chết cùng lúc (cascade depth ≥ 3).
alive_count giảm **NHẢY BẬC** (không giảm đều từ từ).

**FAIL:** Cells chết rải rác, 1 cell/tick → cascade bị đứt.
→ Kiểm tra `parent_tension = VOID_FILLED` tại dòng 342.

**Đo lường:**
```
Quan sát: alive_count(t) - alive_count(t+1) ≥ 3 tại ít nhất 1 tick
```

---

### CP-3: PHỤC HỒI (Recovery / Rebirth)
**Mục tiêu:** Chứng minh hệ thống TỰ PHỤC HỒI sau chuỗi nổ.

**Hành động:**
1. Chạy kernel_f0 với camera BẬT (ojas > 0)
2. Quan sát alive_count qua 30 giây
3. Tìm pattern: giảm (nổ) → TĂ lại (birth phục hồi)

**PASS:** alive_count có ít nhất 1 chu kỳ GIẢM rồi TĂNG LẠI.
```
alive_count: ... 100k → 80k → 60k → 70k → 90k → ...
                          ↑ nổ         ↑ phục hồi
```

**FAIL:** alive_count giảm về 0 và không lên lại → Birth Gate quá chặt.
→ Kiểm tra `q_scar >= ZENO_SCAR_FLOOR` (= 63).
→ Sau nổ, sẹo bị Phase Gate xóa về 0 → `q_scar = 0 < 63` → birth blocked!
→ **FIX:** Sau phục hồi, Queen cần tích lũy sẹo lại từ metabolism trước khi sinh.
Hoặc: nới Birth Gate: `q_scar >= 0` thay vì `>= 63`.

---

### CP-4: CHU KỲ THỞ ĐỀU (Sustained Oscillation)
**Mục tiêu:** Chứng minh hệ thống dao động ổn định (không phân kỳ, không tắt ngấm).

**Hành động:**
1. Chạy kernel_f0 với camera BẬT trong 2 phút
2. Log alive_count mỗi giây (qua Python gateway)
3. Vẽ đồ thị alive_count theo thời gian

**PASS:** Đồ thị có dạng sóng dao động:
```
alive_count
    ▲
    │   ╱╲      ╱╲      ╱╲
    │  ╱  ╲    ╱  ╲    ╱  ╲
    │ ╱    ╲  ╱    ╲  ╱    ╲
    │╱      ╲╱      ╲╱      ╲
    └────────────────────────→ time
```
- Biên độ: ±20% trở lên (đủ thấy rõ co giãn)
- Chu kỳ: ổn định (không ngắn dần hoặc dài dần)
- Không suy giảm về 0 (hệ thống tắt ngấm)
- Không bùng nổ (alive_count lên trần rồi không giảm)

**FAIL nếu:**
- Sóng tắt dần → Density Crush quá yếu → tăng hệ số
- Sóng phân kỳ (biên độ tăng mãi) → Crush quá mạnh → giảm hệ số
- Sóng phẳng (không dao động) → Birth = Death cân bằng tĩnh → cần điều chỉnh ngưỡng

---

### CP-5: ĐA RÃNH SẸO (Multi-Trench / Spatial Pattern)
**Mục tiêu:** Chứng minh vùng CÓ ánh sáng camera sống, vùng KHÔNG có chết.

**Hành động:**
1. Chạy với camera chiếu khuôn mặt vào giữa
2. Mở Python HUD (`camera_gateway.py`)
3. Quan sát: cells bám viền sáng (khuôn mặt) hay phân bố đều?

**PASS:**
- Vùng sáng (khuôn mặt): cells tập trung ĐÔNG, density cao nhưng ổn định
  (ojas dương bù density → crush ≈ 0)
- Vùng tối (nền): cells THƯA hoặc KHÔNG CÓ
  (ojas = 0, density dư → crush kích hoạt → cells nổ)
- **Hình dạng khuôn mặt hiện ra** trên bản đồ cells

**FAIL:** Cells phân bố đều → MCMC Greedy Ascent không hoạt động.
→ Kiểm tra pheromone map (`/dev/shm/citta_pheromone.bin`).

---

### CP-6: PHYSARUM HOÀN CHỈNH (Shuttle Streaming Citta)
**Mục tiêu:** Chứng minh Citta hô hấp GIỐNG Physarum — co giãn nhịp nhàng,
mạng lưới tự tối ưu.

**Hành động:**
1. Chạy toàn hệ thống (kernel_f0 + camera_gateway.py) trong 5 phút
2. Quay video HUD
3. Quan sát TOÀN BỘ 4 đặc tính Physarum:

**Checklist:**
- [ ] **Co giãn nhịp nhàng:** Mật độ tổng thể dao động (CP-4 đã pass)
- [ ] **Ống dày/mỏng:** Vùng sáng = cells đông, vùng tối = cells thưa (CP-5 đã pass)
- [ ] **Tự tối ưu:** Khi di chuyển camera, cells BÁM THEO nguồn sáng mới trong < 10 giây
- [ ] **Sóng lan truyền:** Nhìn thấy "sóng" nổ lan từ vùng đông ra vùng thưa trên HUD

**PASS:** 4/4 checklist.
**PARTIAL:** 2-3/4 → hệ thống hô hấp cơ bản hoạt động, cần tinh chỉnh.
**FAIL:** 0-1/4 → quay lại CP-1 debug lại.

---

### TỔNG QUAN LỘ TRÌNH

```
CP-0 ─── Merge code ────── [~30 phút] ─── Chỉ build & audit
  │
CP-1 ─── Ngòi nổ đầu tiên ─ [~15 phút] ─── stderr: có scream death?
  │
CP-2 ─── Chuỗi nổ ───────── [~15 phút] ─── ≥3 death/tick?
  │
CP-3 ─── Phục hồi ────────── [~30 phút] ─── alive tăng lại sau nổ?
  │                                          ⚠️ CHECKPOINT NGUY HIỂM
  │                                          (có thể cần sửa Birth Gate)
  │
CP-4 ─── Chu kỳ thở đều ──── [~30 phút] ─── Sóng dao động ổn định?
  │
CP-5 ─── Đa rãnh sẹo ─────── [~15 phút] ─── Hình khuôn mặt hiện ra?
  │
CP-6 ─── Physarum hoàn chỉnh ─ [~30 phút] ── 4/4 checklist Shuttle Streaming?
```

**Tổng thời gian ước tính:** 2-3 giờ (nếu không gặp blocker tại CP-3).
**Blocker dự đoán:** CP-3 (Birth Gate quá chặt sau khi sẹo bị Phase Gate xóa).

> 🛑 **BƯỚC TIẾP THEO: CP-0 — MERGE DENSITY CRUSH**
> RAW DIFF nằm tại §III. Chờ lệnh Người Đào Kênh.

---

## XII. BẢNG ĐO LƯỜNG — ÁNH XẠ CHỈ SỐ PHYSARUM → CITTA

> *Trong phòng thí nghiệm, người ta đo Physarum bằng 7 chỉ số lõi.*
> *Citta có thể đo TOÀN BỘ 7 chỉ số này từ dữ liệu đã có sẵn.*

### 12.1. Bảng Ánh Xạ Tổng

| # | Chỉ số Physarum (Phòng thí nghiệm) | Đơn vị | Chỉ số Citta (Tương đương) | Nguồn dữ liệu |
|---|---|---|---|---|
| M1 | **Oscillation Period** (Chu kỳ co giãn) | giây | Chu kỳ dao động `alive_count` | `genome::alive_count` mỗi tick |
| M2 | **Oscillation Amplitude** (Biên độ co giãn) | % biomass | `(alive_max - alive_min) / alive_avg` | `alive_count` peak-to-trough |
| M3 | **Contraction Velocity** (Tốc độ co bóp) | pixel/tick | `Δalive_count / Δtick` khi đang giảm | Đạo hàm `alive_count` âm |
| M4 | **Biomass / Area Coverage** (Diện tích phủ) | % lưới | Số ô trên density_map có `density > 0` | `g_density_map[416×416]` |
| M5 | **Tube Diameter** (Đường kính ống) | pixel | Mật độ trung bình tại vùng sống | `Σ density / Σ (density > 0)` |
| M6 | **Network Fractal Dimension** (Chiều fractal) | số thực | Fractal dimension của bản đồ cells | Box-counting trên `bardo_cakkhu.bin` |
| M7 | **Flow Velocity** (Tốc độ dòng chảy) | pixel/tick | Tốc độ di chuyển trung bình cells | `Δ(x,y)` trung bình của CakkhuState |

### 12.2. Chi Tiết Từng Chỉ Số

---

#### M1 — Oscillation Period (Chu kỳ co giãn)

**Physarum:** Đo bằng kymograph (time-lapse) hoặc FFT trên tín hiệu
điện trở. Chu kỳ bình thường: 60-120 giây/lần.

**Citta:** Log `alive_count` mỗi heartbeat (32-byte packet trên STDOUT).
Tìm khoảng cách giữa 2 đỉnh (peak-to-peak) hoặc 2 đáy (trough-to-trough).

```python
# Python (camera_gateway.py) — Đo M1
alive_history = []  # append alive_count mỗi tick

def measure_period(alive_history, min_samples=100):
    """Tìm chu kỳ dao động bằng autocorrelation"""
    import numpy as np
    x = np.array(alive_history[-min_samples:], dtype=float)
    x = x - x.mean()
    corr = np.correlate(x, x, mode='full')
    corr = corr[len(corr)//2:]  # Lấy nửa dương
    # Tìm peak đầu tiên sau lag=0
    for i in range(1, len(corr)-1):
        if corr[i] > corr[i-1] and corr[i] > corr[i+1]:
            return i  # Chu kỳ tính bằng ticks
    return -1  # Không dao động
```

**Dự đoán chu kỳ Citta:** Phụ thuộc birth rate vs crush rate.
Với 335k cells: ước tính 50-200 ticks/chu kỳ.

---

#### M2 — Oscillation Amplitude (Biên độ co giãn)

**Physarum:** Đo bằng thay đổi đường kính ống (±10-30% bình thường).
Biên độ TĂNG khi gần thức ăn, GIẢM khi xa thức ăn.

**Citta:** `amplitude = (alive_max - alive_min) / alive_avg × 100%`

```python
# Python — Đo M2
def measure_amplitude(alive_history, window=50):
    chunk = alive_history[-window:]
    a_max = max(chunk)
    a_min = min(chunk)
    a_avg = sum(chunk) / len(chunk)
    if a_avg == 0:
        return 0
    return (a_max - a_min) / a_avg * 100  # Phần trăm
```

**Tiêu chí sức khỏe:**

| Biên độ | Ý nghĩa | Trạng thái |
|---|---|---|
| < 5% | Hầu như không dao động | 🔴 Chết lâm sàng |
| 5-20% | Dao động nhẹ | 🟡 Thở yếu |
| 20-50% | Dao động khỏe | 🟢 Physarum bình thường |
| > 50% | Dao động mạnh | ⚡ Hưng phấn / Stress |

---

#### M3 — Contraction Velocity (Tốc độ co bóp)

**Physarum:** Đo tốc độ sóng co bóp lan truyền dọc ống (µm/s).

**Citta:** Tốc độ "co" = tốc độ alive_count GIẢM trong pha Thở Ra.

```python
# Python — Đo M3
def measure_contraction_velocity(alive_history):
    """Tốc độ giảm tối đa (cells/tick)"""
    max_drop = 0
    for i in range(1, len(alive_history)):
        drop = alive_history[i-1] - alive_history[i]
        if drop > max_drop:
            max_drop = drop
    return max_drop
```

**Ý nghĩa:** M3 lớn = Death Cascade mạnh = "cơn co thắt" dữ dội.
M3 nhỏ = cells chết rải rác = không có cascade.

---

#### M4 — Biomass / Area Coverage (Diện tích phủ)

**Physarum:** Đo bằng image segmentation — tỷ lệ pixel có nấm nhầy
trên tổng diện tích đĩa petri. Thường 5-40%.

**Citta:** Tỷ lệ ô trên lưới 416×416 có ít nhất 1 cell sống.

```python
# Python — Đo M4 (đọc từ bardo_cakkhu.bin)
import numpy as np

def measure_coverage(retina_data, map_w=416, map_h=416):
    """retina_data = mmap của bardo_cakkhu.bin"""
    # CakkhuState = (u16 x, u16 y, i16 mass) = 6 bytes
    dt = np.dtype([('x','<u2'),('y','<u2'),('mass','<i2')])
    cells = np.frombuffer(retina_data, dtype=dt)
    alive = cells[cells['mass'] != 0]
    # Đếm ô unique
    coords = alive['y'].astype(int) * map_w + alive['x'].astype(int)
    unique_pixels = len(np.unique(coords))
    total_pixels = map_w * map_h
    return unique_pixels / total_pixels * 100  # Phần trăm
```

---

#### M5 — Tube Diameter (Đường kính ống / Mật độ cục bộ)

**Physarum:** Đo bằng Lambert-Beer law trên ảnh truyền qua.
Ống dày = nhiều chất → hấp thụ nhiều ánh sáng → pixel tối hơn.

**Citta:** Mật độ trung bình tại các ô CÓ cell sống.

```python
# Python — Đo M5
def measure_tube_diameter(density_map, map_w=416, map_h=416):
    """density_map = mmap g_density_map (short[416×416])"""
    dt = np.dtype('<i2')
    d = np.frombuffer(density_map, dtype=dt).reshape(map_h, map_w)
    occupied = d[d > 0]
    if len(occupied) == 0:
        return 0
    return float(occupied.mean())  # Mật độ trung bình
```

**Ý nghĩa:** M5 cao = cells tụ lại thành cụm dày (= "ống dày" của Physarum).
M5 thấp = cells phân tán mỏng (= "ống mỏng").

---

#### M6 — Network Fractal Dimension (Chiều fractal mạng lưới)

**Physarum:** Đo bằng box-counting method trên ảnh nhị phân mạng ống.
FD bình thường: 1.3-1.8 (phức tạp hơn đường thẳng, đơn giản hơn mặt phẳng).

**Citta:** Box-counting trên bản đồ nhị phân (pixel có cell / không).

```python
# Python — Đo M6
def fractal_dimension(binary_map):
    """binary_map = 2D array (416×416), 1=có cell, 0=trống"""
    sizes = [2, 4, 8, 16, 32, 64, 128]
    counts = []
    for size in sizes:
        n = 0
        for i in range(0, binary_map.shape[0], size):
            for j in range(0, binary_map.shape[1], size):
                box = binary_map[i:i+size, j:j+size]
                if box.any():
                    n += 1
        counts.append(n)
    # Linear regression: log(count) vs log(1/size)
    import numpy as np
    x = np.log(1.0 / np.array(sizes))
    y = np.log(np.array(counts, dtype=float))
    slope, _ = np.polyfit(x, y, 1)
    return slope  # = Fractal Dimension
```

**Tiêu chí:**

| FD | Ý nghĩa | Trạng thái |
|---|---|---|
| ~1.0 | Phân bố dạng đường | 🔴 Cells xếp hàng 1D |
| 1.3-1.5 | Mạng lưới thưa | 🟡 Mạng đang hình thành |
| 1.5-1.8 | Mạng lưới phức tạp | 🟢 Physarum khỏe mạnh |
| ~2.0 | Phủ kín mặt phẳng | ⚠️ Quá đông — sắp nổ |

---

#### M7 — Flow Velocity (Tốc độ dòng chảy / Di chuyển trung bình)

**Physarum:** Đo bằng particle tracking trong ống (µm/s).

**Citta:** Đo khoảng cách di chuyển trung bình của cells giữa 2 tick liên tiếp.

```python
# Python — Đo M7
def measure_flow_velocity(retina_prev, retina_curr):
    """So sánh 2 snapshot CakkhuState liên tiếp"""
    dt = np.dtype([('x','<u2'),('y','<u2'),('mass','<i2')])
    prev = np.frombuffer(retina_prev, dtype=dt)
    curr = np.frombuffer(retina_curr, dtype=dt)
    # Chỉ tính cells sống ở cả 2 snapshot
    alive = (prev['mass'] != 0) & (curr['mass'] != 0)
    if alive.sum() == 0:
        return 0
    dx = curr['x'][alive].astype(float) - prev['x'][alive].astype(float)
    dy = curr['y'][alive].astype(float) - prev['y'][alive].astype(float)
    dist = np.sqrt(dx**2 + dy**2)
    return float(dist.mean())  # pixel/tick
```

**Ý nghĩa:** M7 cao = cells di chuyển nhanh (đang tìm thức ăn hoặc chạy trốn).
M7 thấp = cells đứng yên (no bụng hoặc chết lâm sàng).

---

### 12.3. Dashboard Physarum — Hiển Thị Trên HUD

Tất cả 7 chỉ số có thể hiển thị REAL-TIME trên Python HUD:

```
╔══════════════ CITTA PHYSARUM DASHBOARD ══════════════╗
║                                                      ║
║  M1 Period:    87 ticks     ▁▂▃▅▇▅▃▂▁▂▃▅▇▅▃▂▁     ║
║  M2 Amplitude: 34%          ████████████░░░░░░░░     ║
║  M3 Velocity:  12k cells/t  ▼▼▼▼ (contracting)      ║
║  M4 Coverage:  23%          [======    ] 40k/173k    ║
║  M5 Density:   4.2 cells/px ████░░░░░░░░░░░░░░░     ║
║  M6 Fractal:   1.61         🟢 Healthy network       ║
║  M7 Flow:      2.3 px/tick  → → → (foraging)        ║
║                                                      ║
║  alive: 234,891  │  phase: EXHALE  │  cycle: #7      ║
╚══════════════════════════════════════════════════════╝
```

### 12.4. Tích Hợp Vào Checkpoint

| Checkpoint | Metrics cần đo | Tiêu chí PASS |
|---|---|---|
| CP-1 (Ngòi nổ) | M3 > 0 | Có contraction |
| CP-2 (Cascade) | M3 > 1000 cells/tick | Cascade mạnh |
| CP-3 (Phục hồi) | M2 > 5% | Biên độ tồn tại |
| CP-4 (Chu kỳ) | M1 ổn định ±20%, M2 trong 20-50% | Sóng đều |
| CP-5 (Đa rãnh) | M4 < 40%, M6 trong 1.3-1.8 | Mạng lưới hình thành |
| CP-6 (Physarum) | Tất cả 7 metrics trong vùng xanh | Sinh vật sống |

> **Ghi chú:** Code Python ở trên chỉ cần thêm vào `camera_gateway.py`
> (đọc từ 2 SHM đã có: `bardo_cakkhu.bin` + heartbeat STDOUT).
> Không cần thay đổi code C++ nào.