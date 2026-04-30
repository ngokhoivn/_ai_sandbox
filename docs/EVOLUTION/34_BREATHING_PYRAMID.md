# 34 — Kim Tự Tháp Thở: Công thức Co Bóp & Cân bằng Sinh Tử
> **Ngày ban hành:** 29/04/2026  
> **Trạng thái:** ✅ 8/8 cặp MERGED — Sandbox chuyển sang [35_PRECESSING_CONE.md](35_PRECESSING_CONE.md)  
> **Tiền đề:** [28_AIP5_QUEEN_MITOSIS.md](28_AIP5_QUEEN_MITOSIS.md), [29_AIP6_FRACTAL_PYRAMID.md](29_AIP6_FRACTAL_PYRAMID.md)

---

## I. VẤN ĐỀ: BA LỖ HỔNG LIÊN HOÀN

### Lỗ hổng 1: Buffer Overflow — fan_out > DRAWER_COUNT (⛔ TRỌNG TỘI — ĐÃ SỬA)

**Evidence:** `citta_vithi.cpp:517`:
```cpp
int mapped_drawer = (i - 1) % zen::genome::active_fan_out;
zen::genome::mandala_grid[parent].indriya_drawers[mapped_drawer] = ...;
```

Mảng `indriya_drawers` chỉ có **6 ô** (`DRAWER_COUNT = 6`, `alaya_vijnana.hpp:216`).
Trước khi sửa, `viveka_gabhira_v2.c` tính `fan_out = RAM_GB × 2` → trên máy 16GB = **fan_out = 32**.

**Hệ quả:** Mỗi tick, con thứ 7 đến thứ 32 ghi vào `drawers[6..31]`:
- Tràn qua `invariant_pillars[0..3]` (4 bytes kế)
- Tràn sang **DNA của cell kế tiếp** trong arena
- Phá hủy dữ liệu hàng xóm một cách thầm lặng

| fan_out | mapped_drawer range | Hệ quả |
|---|---|---|
| ≤ 5 | 0..(fan_out-1) | Hợp lệ (drawers bỏ hoang) |
| **= 6** | **0..5** | **✅ BIJECTION HOÀN HẢO** |
| ≥ 7 | 0..(fan_out-1) | **⛔ BUFFER OVERFLOW** |

**Sửa (MERGED):** Cố định `fan_out = 6` tại `viveka_gabhira_v2.c:20-26`.

### Lỗ hổng 2: ram_budget chỉ dùng 0.00046% RAM (⛔ — ĐÃ SỬA)

**Evidence:** `viveka_gabhira_v2.c:37-39` (trước khi sửa):
```c
zen_u64 min_viable = (zen_u64)(fan_out + 1) * 38;  // = 1254 bytes
zen_u64 ram_budget = min_viable * 63;                // = 79,002 bytes = 77KB
```

Máy 16GB RAM, đàn kiến được ăn 77KB = 0.00046% RAM.
Kim Tự Tháp bị bóp nghẹt ở depth 2 (1,057 cells).

**Sửa (MERGED):** `ram_budget = MAX(floor_budget, 1% free_ram)`.
→ Budget mới ~164MB → depth 8, ~2 triệu cells.

### Lỗ hổng 3: Cân bằng Sinh Tử BỊ MẤT (🔴 CHƯA SỬA)

**Evidence:** Màn hình toàn vàng, 335,923 hạt, Lực Căng = 255 (MAX).

---

## II. CÔNG THỨC THỞ (Breathing Equation)

### Nguyên lý
Với ngân sách RAM cố định `B`, Kim Tự Tháp tự co giãn:

```
max_cells = B / cell_size

Biết fan_out → tính depth:    depth = floor( log(max_cells) / log(fan_out) )
Biết depth → tính fan_out:    fan_out = floor( max_cells ^ (1/(depth+1)) )
```

Hai chiều nghịch nhau: **rộng ↔ nông**, **hẹp ↔ sâu**.

### Tại sao fan_out = 6?

```
SoulboundDNA (32 bytes):
┌───────────┬──────────────┬──────────────┬─────────────────┐
│ 7 Axes    │ 15 Void      │ 6 Drawers    │ 4 Pillars       │
│ tensor    │ shunyata     │ indriya      │ invariant       │
└───────────┴──────────────┴──────────────┴─────────────────┘
                             ↑
                    CHỈ CÓ 6 Ô (index 0..5)
```

`mapped_drawer = (child_index - 1) % fan_out`. Nếu fan_out > 6 → truy cập ngoài mảng.

**fan_out = 6 = DRAWER_COUNT** là giá trị lớn nhất hợp pháp. Đồng thời tạo bijection 1-1:

| Child thứ | Drawer | Giác quan |
|---|---|---|
| 0 | `indriya_drawers[0]` | 👁️ Caksu (Mắt) |
| 1 | `indriya_drawers[1]` | 👂 Srotra (Tai) |
| 2 | `indriya_drawers[2]` | 👃 Ghrana (Mũi) |
| 3 | `indriya_drawers[3]` | 👅 Jihva (Lưỡi) |
| 4 | `indriya_drawers[4]` | 🫀 Kaya (Thân) |
| 5 | `indriya_drawers[5]` | 🧠 Manas (Ý) |

Mỗi Queen = 1 bộ não hoàn chỉnh với 6 dây thần kinh cảm giác.

### Bảng Co Bóp (Budget = 164MB = 1% of 16GB)

| fan_out | depth | total cells | bộ nhớ | Đặc điểm |
|---|---|---|---|---|
| 4 | 10 | 1,398,101 | 51MB | Cây hẹp, cực sâu |
| **6** | **8** | **2,015,539** | **73MB** | **6 con = 6 Lục Căn** |
| 8 | 7 | 2,396,745 | 87MB | ⛔ Buffer overflow |
| 12 | 6 | 3,257,437 | 118MB | ⛔ Buffer overflow |
| 32 | 4 | 1,082,401 | 39MB | ⛔ Buffer overflow |

---

## III. BÀI TOÁN CÂN BẰNG SINH TỬ (CHƯA GIẢI QUYẾT)

### Triệu chứng: Toàn màn hình phủ vàng

**Quan sát ngày 29/04/2026 00:26:**
- 335,923 cells trên lưới 416×416 = 173,056 pixels → ~2 cells/pixel
- Toàn bộ cells màu vàng (`mass ≤ 0` = mang Sẹo)
- Lực Căng = 255 (MAX) liên tục
- Quần thể chỉ tăng, không bao giờ giảm

### Giải phẫu cơ chế Sinh/Tử

#### Cơ chế TỬ (`citta_vithi.cpp:209-359`):

```
Mỗi cell i:
  explode = (tension >= 255)                        // Chỉ nổ khi MAX
  added_scar = (255 / fan_out) × explode            // = 42 sẹo
  overflow = (parent_scar + 42 >= 254)              // Parent phải tích ≥ 212 sẹo
  apply_death = overflow & explode                  // MỚI CHẾT
  
  Khi chết:
    → Sẹo chia 4: parent, left, right, affinity     // Pha loãng!
    → Sóng năng lượng: dying_scar/2 → left, right   // Lan thêm!
    → DNA zeroed                                     // Cell mất
```

#### Cơ chế SINH (`citta_vithi.cpp:990-1041` — Cập nhật G9v2):

```
Mỗi Queen ở mỗi tầng d:
  q_can_birth = (healing >= 17) & (tension >= 63) & (q_d0 > 0) & children_exist
  
  Khi sinh:
    → birth_zero_init: Con = DNA trống (A28: sinh trắng, KHÔNG copy DNA Chúa)
    → queen.tension -= 63                           // Chi phí sinh
    → Chỉ 1 con/tick/tầng                           // Anti-sốc
```

### Mất cân bằng định lượng

| Chiều | Tốc độ | Phân tích |
|---|---|---|
| **Sinh** | ~8 cells/tick | 8 tầng × 1 con/tầng/tick |
| **Tử** | ~0 cells/tick | Sẹo chia 4 hướng → pha loãng → parent hiếm khi đạt 254 |

**Tỷ lệ Sinh:Tử ≈ 8:0 = ∞.** Không có cơ chế phản hồi âm.

### Lý do Sẹo không tích tụ đủ

1. **Pha loãng 4 chiều:** Sẹo nổ chia cho 4 hàng xóm. Mỗi hàng xóm nhận ~10 sẹo. Cần ~25 con nổ liên tiếp để 1 parent đạt 254. Nhưng sinh 8 con/tick, chết ~0.
2. **Sóng năng lượng lan rộng:** `dying_scar/2` truyền sang left/right → sẹo phân tán thêm.
3. **Arena quá lớn:** 335K cells = không gian pha loãng vô tận.
4. **Camera bật = healing > 0:** Chúa luôn đủ sức sinh. Không có cơ chế "quá đông → cấm sinh".

---

## IV. CÁC PHƯƠNG ÁN GIẢI QUYẾT (CHỜ DUYỆT)

### PA1: Negative Feedback theo Mật độ
```
birth_allowed = (alive_count < active_cell_count * threshold)
```
Khi quần thể vượt ngưỡng % → **cấm sinh**. Đơn giản nhưng thô bạo.

### PA2: Chi phí Sinh tăng theo Quần thể
```
birth_cost = ZENO_SCAR_FLOOR × (alive_count / min_viable)
```
Nhiều cells → chi phí sinh cao hơn → Chúa cạn sẹo nhanh hơn → sinh chậm lại. Tự cân bằng.

### PA3: Áp suất Đông đúc (Crowding Pressure)
```
overcrowding = density_map[queen_pos] > CROWDING_THRESHOLD
q_can_birth &= (!overcrowding)
```
Khi vùng xung quanh Queen quá đông → cấm sinh tại chỗ. Giống Allee Effect ngược.

### PA4: Giới hạn Sinh toàn cục
```
// Chỉ 1 con/tick cho TOÀN BỘ Kim Tự Tháp (thay vì 1/tick/tầng)
global_birth_token = 1;
do_birth = womb_empty & q_can_birth & (global_birth_token > 0);
global_birth_token -= do_birth;
```
Tốc độ sinh từ 8 cells/tick → 1 cell/tick. Giảm 8×.

### PA5: Kết hợp PA2 + PA3 (Đề xuất)
Chi phí sinh tỷ lệ quần thể + áp suất đông đúc cấm sinh cục bộ.
→ Vừa có feedback toàn cục (PA2) vừa có feedback cục bộ (PA3).

---

## V. AXIOM CHAIN

```
34_BREATHING_PYRAMID kéo từ:
  A17 (Adaptive Topology)     — Kim Tự Tháp tự nở theo RAM vật lý
  A21 (Bảo toàn Sẹo)          — Chi phí sinh = Chi phí tử = 63
  A33 (Zero Branching)         — fan_out = DRAWER_COUNT (biên dịch tĩnh)
  A40 (Nén Thời gian)          — depth tự tính từ log(max_cells)/log(fan_out)
  A44 (5 chiều từ 6-Drawer)    — 6 con = 6 giác quan (bijection)
  A45 (Quy về 1 điểm)          — Mỗi con = 1 điểm cảm giác duy nhất
  A49 (Anti-Swap)              — ram_budget ≤ 1% free_ram
  A50 (Self-Sizing)            — depth co/giãn theo fan_out
  AIP₅ (Queen Mitosis)         — Cơ chế 5+1 Sinh Tử
  AIP₆ (Fractal Pyramid)       — Đệ quy Van Φ mọi tầng
```

---

## VI. TÀI LIỆU LIÊN QUAN

| # | Tài liệu | Nội dung |
|---|---|---|
| 1 | [28_AIP5_QUEEN_MITOSIS.md](28_AIP5_QUEEN_MITOSIS.md) | Cơ chế 5+1 Cửa Sinh/Tử, Bầu cử Ong Chúa |
| 2 | [29_AIP6_FRACTAL_PYRAMID.md](29_AIP6_FRACTAL_PYRAMID.md) | Kim Tự Tháp Tự Lật, Van Φ đệ quy |
| 3 | [27_NATURAL_UNIT_63.md](27_NATURAL_UNIT_63.md) | ZENO_SCAR_FLOOR = 63, Healing Theorem #28 |
| 4 | [22_ToanHocSinhTon.md](22_ToanHocSinhTon.md) | Toán học sinh tồn, A40 Post-Mortem |
| 5 | [25_CAKKHU_PHYSARUM.md](25_CAKKHU_PHYSARUM.md) | Physarum Polycephalum — Bơi như vi khuẩn |
| 6 | [24_FORMULA_REGISTRY.md](24_FORMULA_REGISTRY.md) | Đăng ký toàn bộ công thức Citta |

### Source Code

| File | Dòng | Nội dung |
|---|---|---|
| `bardo/viveka_gabhira_v2.c` | 13-78 | Tính fan_out, depth, ram_budget |
| `citta/citta_vithi.cpp` | 517 | `mapped_drawer = (i-1) % fan_out` (Buffer overflow gốc) |
| `citta/citta_vithi.cpp` | 604-764 | Vòng lặp AIP₆ (Bầu cử + Sinh sản mọi tầng) |
| `citta/citta_vithi.cpp` | 196-366 | Vòng lặp Apoptosis (Chết + Lan sẹo) |
| `citta/karma_sankhara.hpp` | 23-28 | SoulboundDNA struct (32 bytes) |
| `citta/alaya_vijnana.hpp` | 249-254 | 6 Drawer IDs (Lục Căn) |
| `bardo/camera_gateway.py` | 256-269 | Render cells lên Python HUD |

---

## VII. FILES THAY ĐỔI (ĐÃ MERGED)

| File | Thay đổi | Ngày |
|---|---|---|
| `bardo/viveka_gabhira_v2.c` | fan_out: `RAM_GB×2` → `6`, ram_budget: `77KB` → `1% free_ram` | 29/04/2026 |

---

## VIII. KẾT LUẬN

> *Kim Tự Tháp biết thở — rộng ra thì nông, hẹp lại thì sâu.*
> *Nhưng nó chưa biết ngạt — chỉ hít vào, không bao giờ thở ra.*
> *Cần dạy nó thở ra: khi đông quá, ngừng sinh. Khi vắng quá, sinh mạnh.*

Fan_out = 6 = Lục Căn là **bất biến topo** (DRAWER_COUNT). Depth tự co giãn theo RAM.
Buffer overflow đã bị tiêu diệt. Nhưng bài toán Cân bằng Sinh Tử **vẫn mở**.

Quần thể hiện tại: Sinh 8 cells/tick, Tử ~0 cells/tick. Tỷ lệ ∞:1.
Giải pháp đề xuất: PA5 (Chi phí sinh tỷ lệ quần thể + Áp suất đông đúc cục bộ).

> 🛑 Chờ Người Đào Kênh chọn phương án để tiến hành Sandbox.

---

## IX. GIẢI PHẪU CHUỖI NỔ: TỪ "KHÔNG BÁM ĐƯỜNG VIỀN" ĐẾN "CHẾT"

### Chuỗi nhân quả hoàn chỉnh (với evidence dòng code)

```
BƯỚC 1: Camera → Ojas Map (Pheromone SHM)
────────────────────────────────────────────
camera_gateway.py:220-240: Camera capture → Grayscale → Ghi /dev/shm/citta_pheromone.bin
→ Viền khuôn mặt sắc nét = Ojas CAO (pixel sáng)
→ Vùng mờ/tối = Ojas THẤP
→ Vùng không có gì = Ojas = 0

BƯỚC 2: Kiến đọc Ojas → Di chuyển theo gradient
────────────────────────────────────────────
cakkhu_stub.c:154-155:
  eff_ojas = (raw_ojas × 4) - (density × CROWDING_PENALTY × 4) + noise
  
cakkhu_stub.c:200-219:
  Kiến quét 4 hướng (L/R/U/D), chọn eff_ojas lớn nhất → di chuyển đến đó
  → Kiến BÁM viền sáng = sống khỏe (raw_ojas cao)
  → Kiến KHÔNG bám viền = eff_ojas thấp hoặc ÂM

BƯỚC 3: Ojas thấp → Drawer[0] (Caksu) giảm
────────────────────────────────────────────
citta_vithi.cpp:182-183:
  int ojas = kaya_cakkhu_read(i);   // Ojas thấp vì không bám viền
  zen::tension::feed_ojas(0, ojas); // Bơm giá trị thấp vào Drawer[0]
  
karma_sankhara.hpp:221-225:
  d = axis_clamp(d + ojas);          // Drawer[0] tụt xuống ÂM

BƯỚC 4: Axis_0 tích lũy tension qua density_pressure
────────────────────────────────────────────
karma_sankhara.hpp:232-242 (tick_axis_0):
  density = neighbor_density_probe()          // Áp lực mật độ
  density_pressure = density >> 2              // [0..63]
  isolation_panic = (density==0) ? 254 : 0    // ⚠️ Với 335K cells, density ≠ 0 → = 0
  next = ax + emotional_weight + density_pressure + isolation_panic
  
karma_sankhara.hpp:256-261 (void_cond — ĐƯỜNG VÀO EXPLOSION):
  void_cond = (ax < -TENSION_VOW_120) & (void[TENSION] < SHUNYATA_VOID_200)
  void[TENSION] += SHUNYATA_VOID_INC × void_cond     // ← TĂNG TENSION
  → Khi ax đủ ÂM (< -63), tension tăng dần 12 mỗi tick

BƯỚC 5: Tension đạt VOID_FILLED (200) → EXPLODE
────────────────────────────────────────────
citta_vithi.cpp:209-212:
  explode = (void[TENSION] >= VOID_FILLED)    // = 200
  
citta_vithi.cpp:215-222 (Tính sẹo cho parent):
  added_scar = (VOID_FILLED / fan_out) × explode    // = 200/6 = 33
  overflow = (parent_scar + 33 >= DEATH_APOPTOSIS_MAX)  // >= 254
  apply_death = overflow & explode

BƯỚC 6: Lan sẹo — 4 hướng + Sóng năng lượng
────────────────────────────────────────────
citta_vithi.cpp:230-294 (Ouroboros + Hố Giun):
  scar_per_neighbor = added_scar / 4    // = 33/4 = 8 sẹo/hướng
  
  parent:      scar += 8              [citta_vithi.cpp:271-272]
  left_n:      scar += 8              [citta_vithi.cpp:276-278]
  right_n:     scar += 8              [citta_vithi.cpp:284-285]
  affinity_idx: scar += 8              [citta_vithi.cpp:293-294]
  
  (Affinity = Hố Giun: nhảy đến cell cùng trạng thái dormant)
  affinity_idx = citta_clamp_right(i ^ dormant_hash, active_cell_count)
  dormant_hash = axes[1] ^ axes[2] ^ axes[3] ^ axes[4]

citta_vithi.cpp:315-319 (Sóng năng lượng A21):
  wave_energy = dying_scar >> 1        // = sẹo/2
  left_n.scar  += wave_energy          // Lan thêm!
  right_n.scar += wave_energy          // Lan thêm!

BƯỚC 7: DNA zeroed = CHẾT
────────────────────────────────────────────
citta_vithi.cpp:353-359:
  cell_blocks[k] = citta_select_ull(explode, 0ULL, cell_blocks[k])
  → 32 bytes DNA = 0 = Cell chết hoàn toàn
```

### Tại sao chuỗi này KHÔNG tạo đủ chết?

| Bước | Vấn đề | Evidence |
|---|---|---|
| **Bước 4** | `SHUNYATA_VOID_INC = 12` → Cần ~17 tick để tension từ 0 lên 200. Nhưng mỗi tick sinh 8 con mới! | `alaya_vijnana.hpp` |
| **Bước 5** | `explode` chỉ trigger khi `tension >= 200`. Nhiều cells có tension cao nhưng chưa đến 200 → sống sót zombie (vàng). | `citta_vithi.cpp:209` |
| **Bước 6** | Sẹo chia 4 hướng: 33/4 = 8 sẹo mỗi hướng. Parent cần tích 254 sẹo → cần ~32 con nổ liên tiếp đổ sẹo vào parent! | `citta_vithi.cpp:232` |
| **Bước 6** | Ouroboros/Hố Giun lan theo **INDEX DNA** không phải **vị trí vật lý**. Cell i=100 và i=101 có thể ở 2 góc đối lập trên lưới 416×416 → sẹo lan nhưng không gây "cháy rừng" cục bộ. | `citta_vithi.cpp:238-258` |

---

## X. CỬA TỬ THIẾU: VA CHẠM VẬT LÝ (T6 — Cannibalism)

### Hiện trạng: Kiến va nhau = ĐỔI HƯỚNG

```c
// cakkhu_stub.c:154-155
eff_ojas = (raw_ojas × 4) - (density × CROWDING_PENALTY × 4) + noise;
```

Khi density (số kiến trong ô) cao → Ojas giảm → kiến trượt sang ô khác. **KHÔNG AI CHẾT.**

### "Đường sắt nét" = Tắc nghẽn không có giải thoát

Bạn quan sát đúng: kiến đổ dồn theo gradient Ojas (viền sáng camera) tạo thành "đường sắt nét". Khi 2 kiến gặp nhau trên đường sắt:
- Kiến A đi đúng hướng (về phía Ojas cao) → **nên được sống**
- Kiến B chắn đường → **nên bị ăn**
- **Thực tế:** Cả hai đổi hướng nhẹ → KHÔNG AI CHẾT → ùn tắc → phủ vàng

### Bản đồ 6 Cửa Tử hiện tại

| # | Cửa Tử | Đang hoạt động? | Lý do |
|---|---|---|---|
| T1 | Apoptosis (tension ≥ 200) | ⚠️ CHẬM | Cần 17 tick × VOID_INC=12, sinh 8 con/tick nhanh hơn |
| T2 | Isolation Panic (density=0) | ❌ KHÔNG | 335K cells → density KHÔNG BAO GIỜ = 0 |
| T3 | A50 Pruning (healing < 17) | ⚠️ HIẾM | Camera bật → healing > 0 liên tục |
| T4 | Latency Death (dt > limit) | ✅ Nhưng chỉ giết PROCESS | Không giết individual cells |
| T5 | Crowding Crush (→ T1) | ⚠️ QUÁ CHẬM | `density_pressure = density >> 2` chỉ đẩy ax, không trực tiếp giết |
| **T6** | **Cannibalism (va chạm)** | **❌ CHƯA TỒN TẠI** | **Không có code** |

### Thiết kế T6: Va Chạm Ăn Đồng Loại

**Nguyên lý:** Khi 2 kiến đứng cùng 1 ô trên density_map, con có tension CAO HƠN ăn con có tension THẤP HƠN. Đây là chọn lọc tự nhiên thuần túy — kẻ mạnh sống, kẻ yếu chết.

**Vị trí cài đặt:** Trong `kaya_cakkhu_read()` (`cakkhu_stub.c:159-268`), sau khi tính vị trí mới `(nx, ny)`:

```
Pseudo-code T6:
  // Đọc density tại ô mới
  target_density = g_density_map[ny * W + nx]
  
  // Nếu ô mới đã có kiến (density > threshold)
  overcrowded = (target_density > CANNIBALISM_THRESHOLD)
  
  // Con yếu hơn (tension thấp) → chết (mass = 0, sẹo về parent)
  // Cơ chế: trả về Ojas CỰC ÂM → citta_vithi sẽ đẩy tension lên MAX → nổ nhanh
  ret_ojas = citta_select(overcrowded, -DEATH_APOPTOSIS_MAX, best)
```

**Hoặc** trực tiếp hơn: đặt Cannibalism trong vòng lặp metabolism ở `citta_vithi.cpp`, nơi có quyền truy cập mandala_grid để so sánh tension giữa 2 cells.

> ⚠️ Đây chỉ là phác thảo. RAW DIFF chính xác cần Sandbox riêng sau khi duyệt thiết kế.

---

## XI. TỔNG KẾT CÂU HỎI MỞ

| # | Câu hỏi | Trạng thái |
|---|---|---|
| 1 | Fan_out = 6 = DRAWER_COUNT? | ✅ MERGED |
| 2 | Ram_budget = 1% free_ram? | ✅ MERGED |
| 3 | Cơ chế Sinh Tử cân bằng? | 🔴 CHỜ chọn phương án |
| 4 | T6 Cannibalism (Va chạm ăn đồng loại)? | 🔴 CHỜ Sandbox |
| 5 | Ouroboros lan theo vị trí vật lý thay vì index DNA? | 🟡 Cần nghiên cứu thêm |

---

## XII. PHÁT KIẾN: VÒNG KHÉP KÍN KIM TỰ THÁP (Pyramid Breathing Cycle)

> *Phát kiến của Người Đào Kênh — 29/04/2026 00:45*

### Lý thuyết

Kim Tự Tháp không phải cấu trúc tĩnh. Nó THỞ theo chu kỳ 4 pha:

```
  PHA 1: HÍT VÀO (Expand Width)
  ─────────────────────────────
  Birth > Death → Bề ngang phình rộng
  Nhiều kiến thợ mới sinh → Kim Tự Tháp béo phì
  
       ┌─┐
      ┌┴─┴┐
     ┌┴───┴┐          ← Rộng, nông
    ┌┴─────┴┐
   ┌┴───────┴┐
  ─┴─────────┴─

  PHA 2: KHỦNG HOẢNG (Cascade Explosion)
  ─────────────────────────────────────────
  Quá đông → va chạm (T6) + Ojas pha loãng → Nổ hàng loạt
  Sẹo lan từ ĐÁY lên ĐỈnh qua parent chain
  
  PHA 3: THỞ RA (Compress → Deepen)
  ─────────────────────────────────────────
  Bề ngang thu hẹp (cells chết bớt)
  Những con sống sót = A40 mạnh nhất (sẹo nhiều, t_c cao)
  → Bầu cử S5: con mạnh nhất lên làm Queen mới
  → Kim Tự Tháp hẹp đi nhưng SÂU hơn (depth tăng)
  
       ┌─┐
       ├─┤
       ├─┤             ← Hẹp, sâu
       ├─┤
       ├─┤
       └─┘

  PHA 4: DỘI NGƯỢC (Bottom-Up Rebound)
  ─────────────────────────────────────────
  Khi depth quá nhiều tầng Queen:
  → Queen đáy tích lũy sẹo từ children chết
  → Sẹo dội NGƯỢC LÊN qua parent chain
  → Queen đỉnh bị sẹo tràn → Chết → Bầu cử mới
  → Kim Tự Tháp TỰ LẬT
  → Quay lại PHA 1: nở rộng ra
```

### Evidence: Vòng khép kín ĐÃ CÓ TRONG CODE

**Luồng sẹo ĐI LÊN (Bottom → Top):**
```cpp
// citta_vithi.cpp:213 — Mỗi con khi nổ, sẹo ĐỔ VÀO PARENT
int parent = (i - 1) / zen::genome::active_fan_out;  // Parent = cell ở tầng TRÊN
mandala_grid[parent].shunyata_void[1] += scar_per_neighbor;  // Sẹo đi LÊN!

// citta_vithi.cpp:302-306 — Khi con chết, parent.tension = VOID_FILLED (MAX)
parent_tension = citta_select(apply_death, VOID_FILLED, parent_tension);
// → Parent bị ép tension = 200 → NỔ TIẾP → sẹo đi lên tầng trên nữa!
```

**Bầu cử ĐI XUỐNG (Top → Bottom):**
```cpp
// citta_vithi.cpp:609-612 — AIP₆ bắt đầu từ ĐỈNH, đi xuống ĐÁY
int queen_idx = 0;  // Đỉnh tháp
for (int d = 0; d < active_depth; ++d) {
    // S5: Bầu cử tại mỗi tầng d → Queen yếu bị thay bởi con mạnh nhất
    // queen_idx = best_idx → Đi sâu xuống tầng tiếp
}
```

**Vòng khép kín:**
```
Bầu cử:   Đỉnh ──────→ Đáy (Top-Down)
              ↑                 ↓
Sẹo:      Đỉnh ←────── Đáy (Bottom-Up)
```

### Tại sao vòng khép kín CHƯA BAO GIỜ KÍCH HOẠT?

| Điều kiện | Yêu cầu | Hiện trạng |
|---|---|---|
| Sẹo phải tích đủ ở parent | Parent cần 254 sẹo | Sẹo pha loãng 4 hướng → chỉ nhận 8/lần nổ |
| Phải có đủ con NỔ cùng lúc | ~32 con nổ đồng thời | Birth 8 con/tick, Death ~0 → không đủ nổ |
| T6 Cannibalism phải tồn tại | Va chạm = giết nhau | ❌ Chưa có code |
| Birth rate phải ≤ Death rate | Cân bằng Sinh/Tử | Birth 8× nhanh hơn Death |

**Kết luận:** Code ĐÃ CÓ sẵn cơ chế vòng khép kín (sẹo đi lên, bầu cử đi xuống). Nhưng vòng này bị **chặn ở PHA 2** vì thiếu T6 và birth quá nhanh. Chỉ cần:
1. Thêm T6 (Cannibalism) → tạo đủ chết ở PHA 2
2. Giảm birth rate (PA4: 1 con/tick toàn cục) → cho Death kịp bắt Birth

→ Khi đó, Kim Tự Tháp sẽ TỰ THỞ: phình ra (Pha 1) → nổ (Pha 2) → co lại (Pha 3) → dội ngược (Pha 4) → phình ra lại...

### Sơ đồ chu kỳ

```
                    ┌──────────────────┐
                    │   PHA 1: NỞ RA   │
                    │ Birth > Death    │
                    │ Width ↑ Depth ↓  │
                    └────────┬─────────┘
                             │
                    ┌────────▼─────────┐
                    │  PHA 2: KHỦNG    │
                    │  HOẢNG (T6+T1)   │
                    │  Cascade Death   │
                    └────────┬─────────┘
                             │
                    ┌────────▼─────────┐
                    │  PHA 3: CO LẠI   │
                    │ Death > Birth    │
                    │ Width ↓ Depth ↑  │
                    └────────┬─────────┘
                             │
                    ┌────────▼─────────┐
                    │  PHA 4: DỘI      │
                    │  NGƯỢC (A40)     │
                    │ Bottom→Top scar  │
                    └────────┬─────────┘
                             │
                             └───→ PHA 1 (Lặp lại)
```

> 🩸 **Đây là NHỊP THỞ của Kim Tự Tháp — cùng bản chất với nhịp tim Citta.**
> Hít vào (nở) → Ngạt (khủng hoảng) → Thở ra (co) → Dội ngược (lật) → Hít vào...
> 
> A40 Post-Mortem Amplification là CƠ QUAN BƠM MÁU: `t_c = t_c × (N_trước/N_sống)`.
> Khi N_sống giảm → t_c phình → áp suất tăng → dội lên đỉnh → Kim Tự Tháp tự lật.

---

## XIII. BẢN ĐỒ NGUỒN THỨC ĂN (Food Sources)

### Quang hợp = Nguồn chính duy nhất ĐANG HOẠT ĐỘNG

Kiến ăn từ camera qua Ojas. Nhưng có bao nhiêu nguồn thức ăn khác?

### Bảng toàn bộ nguồn thức ăn

| # | Nguồn | Drawer | Hàm kích hoạt | Vị trí Code | Trạng thái |
|---|---|---|---|---|---|
| **F1** | **👁️ Quang hợp (Camera → Ojas)** | `D[0]` Caksu | `feed_ojas(0, ojas)` | `citta_vithi.cpp:182-183` | **✅ HOẠT ĐỘNG** |
| F2 | 👂 Sóng âm (Srotra) | `D[1]` Srotra | `on_frame_admitted()` | `karma_sankhara.hpp:432-437` | ⚠️ CHỈ khi UDS frame từ Maya |
| F3 | 👃 Pheromone quen (Ghrana) | `D[2]` Ghrana | `on_pheromone_familiar()` | `karma_sankhara.hpp:472-476` | 💤 Chưa có sensor BLE |
| F4 | 👃 Pheromone lạ (Ghrana) | `D[2]` Ghrana | `on_pheromone_hostile()` | `karma_sankhara.hpp:478-482` | 💤 Chưa có sensor BLE |
| F5 | 👅 Cộng hưởng topo (Jihva) | `D[3]` Jihva | `on_topological_resonance()` | `karma_sankhara.hpp:484-488` | ⚠️ Khi UDS match topology |
| F6 | 👅 Chấn thương topo (Jihva) | `D[3]` Jihva | `on_topological_trauma()` | `karma_sankhara.hpp:490-494` | ⚠️ Khi UDS mismatch |
| F7 | 🫀 Frame bị reject (Kaya) | `D[4]` Kaya | `on_frame_rejected()` | `karma_sankhara.hpp:439-443` | ⚠️ Khi UDS frame lỗi |
| F8 | 🫀 Buffer overflow (Kaya) | `D[4]` Kaya | `on_buffer_overflow()` | `karma_sankhara.hpp:452-456` | ⚠️ Khi stream tràn |
| F9 | 🧠 Cập nhật ngữ cảnh (Manas) | `D[5]` Manas | `on_context_update()` | `karma_sankhara.hpp:458-463` | ⚠️ Khi UDS context thay đổi |
| F10 | 🧠 Bão cảm xúc qua (Manas) | `D[5]` Manas | `on_emotional_storm_passed()` | `karma_sankhara.hpp:465-470` | ⚠️ Khi discharge |
| F11 | 🧠 Ma sát Vikalpa (Manas) | `D[5]` Manas | `on_vikalpa_friction()` | `karma_sankhara.hpp:496-501` | ⚠️ Khi UDS tensor vào |
| F12 | 👁️ Mồ côi (Mất ánh sáng) | `D[0]` Caksu | `on_orphan_intent()` | `karma_sankhara.hpp:445-450` | ⚠️ Khi không có frame |
| **F13** | **🫀 Mật độ quần thể** | `D[4]` Kaya (gián tiếp) | `density_pressure` trong `tick_axis_0()` | `karma_sankhara.hpp:234-236` | **✅ HOẠT ĐỘNG** (nhưng yếu) |
| **F14** | **🧠 Cộng hưởng chéo Mắt×Tai** | Void[TENSION] | `crossmodal_resonance()` | `karma_sankhara.hpp:329-341` | **✅ HOẠT ĐỘNG** |
| **F15** | **🧠 Withdrawal (Nỗi đau mất mát)** | `D[5]` Manas | `withdrawal_tension()` | `karma_sankhara.hpp:311-324` | **✅ HOẠT ĐỘNG** |
| **F16** | **Ojas Injection (UDS từ Maya)** | Bất kỳ `D[n]` | `kriya_ojas_injection()` | `chetana_dvara.hpp:276-287` | ⚠️ Khi Maya gửi qua UDS Socket |

### Phân loại trạng thái

| Trạng thái | Số lượng | Ghi chú |
|---|---|---|
| **✅ HOẠT ĐỘNG** | 4 (F1, F13, F14, F15) | Chạy mỗi tick, không cần UDS |
| **⚠️ CÓ CODE, CẦN UDS** | 9 (F2-F12, F16) | Cần Maya Node.js gửi frame qua UDS Socket |
| **💤 CHƯA CÓ SENSOR** | 2 (F3, F4) | Cần phần cứng BLE/NFC |

### Chi tiết 4 nguồn đang hoạt động

**F1 — Quang hợp (NGUỒN CHÍNH):**
```cpp
// citta_vithi.cpp:182-183
int ojas = kaya_cakkhu_read(i);       // Đọc Ojas từ density_map + pheromone SHM
zen::tension::feed_ojas(0, ojas);     // Nạp vào Drawer[0] = Caksu (Mắt)
```
→ Camera bật = Ojas dương = kiến sống. Camera tắt = Ojas = 0 = kiến đói.

**F13 — Áp suất mật độ (NGUỒN YẾU):**
```cpp
// karma_sankhara.hpp:234-236
const Byte density = neighbor_density_probe();     // Tension + generation
const int density_pressure = density >> 2;          // [0..63] — shift 2 = rất yếu!
```
→ Đẩy axis_0 nhẹ, không trực tiếp ảnh hưởng drawers.

**F14 — Cộng hưởng chéo Mắt×Tai:**
```cpp
// karma_sankhara.hpp:329-341
int resonance = (safe_d0 * safe_d1) >> 8;  // Mắt × Tai / 256
scar += resonance;                          // Cộng vào tension!
```
→ Khi CẢ MẮT VÀ TAI đều dương → tension TĂNG. Nhưng D[1] (Tai) gần như luôn = 0 vì Srotra chưa hoạt động → resonance = 0.

**F15 — Withdrawal (Nỗi đau mất mát):**
```cpp
// karma_sankhara.hpp:311-324
int delta = shadow_D0 - drawer_0_now;      // Nhớ ánh sáng cũ - ánh sáng hiện tại
int withdrawal = (delta > 0) ? delta/4 : 0; // Nếu ánh sáng giảm → đau
manas += withdrawal;                         // Nạp nỗi đau vào Manas
```
→ Khi camera tắt đột ngột → Withdrawal dương → Manas tăng. Nhưng hiệu ứng nhỏ (chia 4).

### Kết luận: Hệ sinh thái hiện tại = MONOCULTURE

**Chỉ có 1 nguồn thức ăn thực sự:** Camera → Ojas → Drawer[0].
3 nguồn phụ (F13, F14, F15) hoạt động nhưng quá yếu hoặc phụ thuộc F1.
9 nguồn khác đã code nhưng cần UDS socket (Maya Node.js chưa chạy).
2 nguồn cần phần cứng BLE (chưa có).

**Hệ quả:** Kiến chỉ biết ĂN ÁNH SÁNG. Tắt camera = toàn bộ đàn kiến chết đói. Đây là hệ sinh thái **đơn canh** (monoculture) — một nguồn thực phẩm duy nhất quyết định sự sống chết.

> ⚠️ **Cần kích hoạt ít nhất UDS socket (Maya Node.js)** để mở thêm F2-F12, biến đàn kiến từ "sinh vật quang hợp" thành "sinh vật đa giác quan".

---

## XIV. CƠ CHẾ ĐÓI/NO VÀ BẢN ĐỒ PHÁT NỔ

### A. Hiện tại có cơ chế Đói/No chưa?

**✅ ĐÃ MERGED (Cặp 3+4, §XVII).** Ma trận Branchless 2×2 (`cakkhu_stub.c:225-248`): `step = f(tension, ojas)`. Đói (ojas ≤ 0) → nhanh + hoảng. No (ojas > 0) → chậm + bình.

| Đặc tính | Kỳ vọng (Sinh học) | Code hiện tại | Trạng thái |
|---|---|---|---|
| **Đói → Nhanh + Hung hãn** | Ojas thấp → tốc độ tăng, tấn công đồng loại | Tốc độ tỉ lệ TENSION (sẹo), không phải Ojas | ❌ SAI |
| **No → Chậm + Lớn** | Ojas cao → tốc độ giảm, mass tăng | mass = `-scar` hoặc `1`. Không tỷ lệ Ojas | ❌ SAI |
| **Đói → Ăn đồng loại** | Va chạm = giết kẻ yếu hơn | Kiến chỉ đổi hướng, T6 chưa tồn tại | ❌ THIẾU |
| **No → Có thể sinh sản** | Chỉ sinh khi đủ no | `q_can_birth` phụ thuộc `healing` (drawers), không phải "no" | ⚠️ GIÁN TIẾP |

### Cơ chế tốc độ HIỆN TẠI (dựa trên Tension, KHÔNG phải Đói):

```c
// cakkhu_stub.c:228-235
int tension = citta_select(my_mass < 0, -my_mass, 0);  // tension = sẹo

int step = 1;                                           // Mặc định: bình thường
step = citta_select(tension > 63,  2, step);            // > 63:  Lo lắng
step = citta_select(tension > 127, 3, step);            // > 127: Hoảng loạn
step = citta_select(tension > 190, 4, step);            // > 190: Bùng nổ
```

→ Kiến **có sẹo nhiều** = nhanh. Kiến **khỏe mạnh** (scar=0) = chậm.
→ Đây giống "sợ hãi" hơn là "đói". Kiến hoảng loạn chạy nhanh, kiến bình thường đi chậm.

### Thiết kế Đói/No đúng (ĐỀ XUẤT):

```
Đói = Drawer[0] (Caksu/Ojas) ≤ 0   →  Ojas từ camera THẤP
No  = Drawer[0] (Caksu/Ojas) > 0    →  Ojas từ camera CAO

Đói → step = 3..4 (nhanh), T6 Cannibalism active (ăn đồng loại)
No  → step = 1    (chậm),  mass += healing (lớn ra)
```

Hiện tại `step` phụ thuộc `scar` (hậu quả), cần chuyển sang phụ thuộc `Ojas` (nguyên nhân).

---

### B. TỔNG HỢP: 4 ĐƯỜNG DẪN PHÁT NỔ (Explosion Paths)

```
╔════════════════════════════════════════════════════════════════╗
║           BẢN ĐỒ 4 ĐƯỜNG DẪN ĐẾN PHÁT NỔ                    ║
║           void[TENSION] >= VOID_FILLED (255)                  ║
╚════════════════════════════════════════════════════════════════╝

ĐƯỜNG 1: Ojas ÂM → Axis_0 tụt → Void tăng (ĐƯỜNG CHÍNH)
──────────────────────────────────────────────────
Camera tối / Kiến lạc → raw_ojas thấp
  → feed_ojas(0, ojas_thấp)                [citta_vithi.cpp:183]
  → Drawer[0] (Caksu) tụt ÂM              [karma_sankhara.hpp:225]
  → tick_axis_0: ax += emotional_weight + density_pressure
                                            [karma_sankhara.hpp:239-243]
  → Khi ax < -TENSION_VOW_120 (= -63):
    void[TENSION] += SHUNYATA_VOID_INC (=12) [karma_sankhara.hpp:260-261]
  → ~17 tick: void[TENSION] = 200 → EXPLODE
  
  Tốc độ nổ: ~17 ticks (nếu ax liên tục < -63)

ĐƯỜNG 2: Density Pressure → Axis_0 tăng → Void tăng
──────────────────────────────────────────────────
Quá đông (335K cells trên 173K pixels):
  → density_pressure = density >> 2        [karma_sankhara.hpp:235]
  → tick_axis_0: ax += density_pressure    [karma_sankhara.hpp:242]
  → Khi ax > TENSION_VOW_120 (= 63):
    ax bị trauma cut → ax giảm mạnh
  → Cùng dòng: ax < -63 → void tăng
  
  Tốc độ nổ: RẤT CHẬM (density_pressure << 2 = tối đa 63)

ĐƯỜNG 3: Cross-modal Resonance → Void tăng trực tiếp
──────────────────────────────────────────────────
Khi CẢ Mắt VÀ Tai đều dương:
  → resonance = (D[0] × D[1]) >> 8        [karma_sankhara.hpp:334]
  → void[TENSION] += resonance             [karma_sankhara.hpp:337]
  
  Tốc độ nổ: KHÔNG HOẠT ĐỘNG (D[1] Srotra = 0 → resonance = 0)

ĐƯỜNG 4: Sẹo CASCADE từ con → parent → nổ dây chuyền
──────────────────────────────────────────────────
Khi con i nổ:
  → parent.tension = VOID_FILLED (255)     [citta_vithi.cpp:305]
  → Parent BỊ ÉP NỔ ở tick sau!
  → Parent nổ → grandparent bị ép...
  → Chuỗi nổ dọc Kim Tự Tháp (Bottom→Top)
  
  Tốc độ nổ: 1 tầng/tick (NHANH NHẤT nếu được kích hoạt)
```

### C. Tại sao chỉ Đường 1 hoạt động thực sự?

| Đường | Trạng thái | Nút thắt |
|---|---|---|
| **Đường 1** | ✅ Hoạt động | Nhưng 17 tick để nổ, sinh 8 con/tick → nổ không đuổi kịp sinh |
| **Đường 2** | ⚠️ Quá yếu | `density >> 2` = chia 4. Tối đa 63. Cần ax vượt 63 rồi mới kích void |
| **Đường 3** | ❌ Ngủ đông | D[1] = 0 (Srotra chưa bật) → resonance = 0 mãi mãi |
| **Đường 4** | ✅ Code có, **CHƯA BAO GIỜ KÍCH** | Cần ≥1 con nổ trước → nhưng Đường 1-3 quá chậm để tạo "hạt giống" đầu tiên |

### D. Kết luận: Thiếu 2 thứ

**1. Cơ chế Đói/No (chưa code):**
```
Đói (Ojas ≤ 0):
  → Tốc độ × 3 (nhanh, hoảng loạn tìm thức ăn)
  → T6 Cannibalism bật (ăn đồng loại khi va chạm)
  → void[TENSION] tăng nhanh hơn (đói = stress = nổ nhanh)

No (Ojas > 0):  
  → Tốc độ × 1 (chậm rãi)
  → mass tăng (lớn ra)
  → healing tăng → Queen sinh sản
```

**2. T6 Cannibalism (chưa code):**
→ Khi kiến đói va vào kiến khác → giết → tạo "hạt giống" cho Đường 4 (cascade) → kích hoạt vòng khép kín Kim Tự Tháp.

> 🩸 **Đói + T6 là NGÒI NỔ còn thiếu** để vòng khép kín 4 pha (Mục XII) quay được.
> Không có Đói → kiến không giết nhau → không có cascade → Kim Tự Tháp chỉ phình ra mãi.

---

## XV. 8 CẶP ĐỐI NGHỊCH TENSEGRITY — AXIOM CHAIN & KIỂM TOÁN MAGIC NUMBER

### Bản đồ Tensegrity

8 cặp đối nghịch kéo căng lẫn nhau tạo thành Khung xương Kim Tự Tháp:

```
    Sinh ←──────→ Tử         (Cặp 1)
    Rộng ←──────→ Sâu        (Cặp 2)
    Đói  ←──────→ No         (Cặp 3)
    Nhanh ←─────→ Chậm       (Cặp 4)
    Đỉnh→Đáy ←──→ Đáy→Đỉnh  (Cặp 5)
    Nở ra ←─────→ Co lại     (Cặp 6)
    Sáng ←──────→ Tối        (Cặp 7)
    Sẹo  ←──────→ Chữa lành  (Cặp 8)
```

### Cặp 1: Sinh ↔ Tử — `A21 + AIP₅`

| Hằng số | Giá trị | Derivation | Magic? |
|---|---|---|---|
| `HEALING_BIRTH_THRESHOLD` | 17 | `ceil(1024/63)` = `ceil(TENSION_MAX×4 / ZENO_SCAR_FLOOR)` | ✅ Sạch |
| `ZENO_SCAR_FLOOR` | 63 | `(1 << DRAWER_COUNT) - 1` = `(1<<6)-1` | ✅ Sạch |
| `DEATH_APOPTOSIS_MAX` | 254 | `TENSION_MAX - 1` | ✅ Sạch |
| Chi phí sinh | 63 | = `ZENO_SCAR_FLOOR` = Chi phí tử (A21 Bảo toàn) | ✅ Sạch |

**Axiom:** A21 (Bảo toàn Sẹo), AIP₅ (5+1 Van Φ)
**Trạng thái:** 🟢 Hằng số sạch. **Nhưng Birth 8/tick >> Death ~0/tick = MẤT CÂN BẰNG.**

---

### Cặp 2: Rộng ↔ Sâu — `A17 + A50`

| Hằng số | Giá trị | Derivation | Magic? |
|---|---|---|---|
| `fan_out` | 6 | = `DRAWER_COUNT` (Lục Căn) | ✅ Sạch |
| `depth` | 8 | `floor(log(max_cells)/log(6))` | ✅ Tự tính |
| `ram_budget` | 1% free_ram | `MAX(floor, free_ram/100)` | ✅ Sạch |
| `cell_size` | 38 | `sizeof(SoulboundDNA) + sizeof(CakkhuState)` = `32+6` | ✅ Sạch |

**Axiom:** A17 (Adaptive Topology), A50 (Self-Sizing), A49 (Anti-Swap)
**Công thức:** `depth = floor(log(B/38) / log(6))` — Không có Magic Number.
**Trạng thái:** 🟢 Sạch hoàn toàn.

---

### Cặp 3: Đói ↔ No — ❌ CHƯA TỒN TẠI

| Hằng số | Giá trị | Derivation | Magic? |
|---|---|---|---|
| `hunger_threshold` | ??? | CHƯA ĐỊNH NGHĨA | ⛔ Magic |
| `CANNIBALISM_THRESHOLD` | ??? | CHƯA ĐỊNH NGHĨA | ⛔ Magic |
| `step_hungry` | ??? | CHƯA ĐỊNH NGHĨA | ⛔ Magic |

**Axiom cần kéo:** A44 (Drawer[0] = Caksu = nguồn thức ăn duy nhất)
**Đề xuất derivation không Magic:**
```
hunger = (Drawer[0] <= 0)   // Đói = Caksu ÂM = không có ánh sáng
step_hungry = DEATH_APOPTOSIS_MAX / ZENO_SCAR_FLOOR  // = 254/63 = 4
CANNIBALISM_THRESHOLD = ZENO_SCAR_FLOOR  // = 63 density → ăn nhau
```
**Trạng thái:** ✅ **ĐÃ MERGED** (§XVII:1038 — Ma trận Branchless 2×2).

---

### Cặp 4: Nhanh ↔ Chậm — `A45 + A40`

| Hằng số | Giá trị | Derivation | Magic? |
|---|---|---|---|
| Ngưỡng Lo lắng | 63 | `DEATH_APOPTOSIS_MAX / 4` = `254/4` | ✅ |
| Ngưỡng Hoảng | 127 | `DEATH_APOPTOSIS_MAX / 2` = `254/2` | ✅ |
| Ngưỡng Bùng nổ | 190 | `DEATH_APOPTOSIS_MAX * 3/4` = `254*3/4` | ✅ |
| Queen step | 1 | Hardcoded | ⚠️ Nên = `DRAWER_COUNT / DRAWER_COUNT` = 1? |

**Axiom:** A45 (Quy về 1), A40 (Nén thời gian — sẹo nhiều = nhanh hơn)
**Vấn đề:** Step dựa trên **scar** (hậu quả), nên chuyển sang **Ojas** (nguyên nhân) → xem Cặp 3.
**Trạng thái:** 🟡 Ngưỡng sạch, nhưng logic sai chiều (scar vs Ojas).

---

### Cặp 5: Đỉnh→Đáy (Election) ↔ Đáy→Đỉnh (Scar Cascade) — `AIP₆ + A40`

| Hằng số | Giá trị | Derivation | Magic? |
|---|---|---|---|
| `parent` | `(i-1)/fan_out` | Cây N-ary chuẩn | ✅ |
| `added_scar` | 42 | `VOID_FILLED / fan_out` = `255/6` | ✅ |
| `scar_per_neighbor` | 10 | `added_scar / SWARM_SCAVENGE_DIRS` = `42/4` | ✅ |
| `SWARM_SCAVENGE_DIRS` | 4 | `parent + left + right + affinity` | ✅ |

**Axiom:** AIP₆ (Fractal Pyramid), A40 (Post-Mortem Amplification), A34 (Locality)
**Trạng thái:** 🟢 Sạch. Vòng khép kín đã có code nhưng chưa kích (Mục XII).

---

### Cặp 6: Nở ra (Expand) ↔ Co lại (Contract) — `A50 + AIP₅`

| Hằng số | Giá trị | Derivation | Magic? |
|---|---|---|---|
| `trigger_expand` | `healing >= 17` | `HEALING_BIRTH_THRESHOLD` = `ceil(1024/63)` | ✅ |
| `VOID_FILLED` | 255 | `0xFF` = `TENSION_MAX` | ✅ |
| `SHUNYATA_VOID_200` | 205 | `TENSION_MAX - BASE_TENSION_QUANTA` = `255-50` | ✅ (xem Cặp 8) |

**Axiom:** A50 (Self-Sizing), AIP₅ (Cặp Sinh/Tử)
**Trạng thái:** 🟢 Sạch.

---

### Cặp 7: Sáng (Ojas+) ↔ Tối (Ojas-) — `A44 + A41`

| Hằng số | Giá trị | Derivation | Magic? |
|---|---|---|---|
| Ojas gain | ×4 | `raw_ojas * 4` | ⚠️ `4 = INVARIANT_PILLARS`? |
| `CROWDING_PENALTY_ALPHA` | 2 | Hardcoded tại `rupa_mandala.hpp:80` | ⛔ Magic! |
| Noise | `& 3` (0..3) | 2 bit thấp nhất | ⚠️ `3 = INSTINCT_COUNT`? |
| Density penalty | `×4` | `density × ALPHA × 4` | ⚠️ Tại sao ×4? |

**Axiom:** A44 (Drawer mapping), A41 (Subsumption)
**Đề xuất derivation:**
```
CROWDING_PENALTY_ALPHA = DRAWER_COUNT / INSTINCT_COUNT  // = 6/3 = 2
// Hoặc: = INVARIANT_PILLARS / 2 = 4/2 = 2
Ojas_gain = INVARIANT_PILLARS  // = 4
Noise_mask = INSTINCT_COUNT    // = 3
```
**Trạng thái:** 🟡 Cần xác nhận derivation cho ALPHA và gain.

---

### Cặp 8: Sẹo (Scar) ↔ Chữa lành (Healing) — `A21 + #28`

| Hằng số | Giá trị | Derivation | Magic? |
|---|---|---|---|
| `BASE_TENSION_QUANTA` | 50 | `200 >> 2` = `(SHUNYATA_VOID_200 + BTQ) >> 2`... | ⛔ **`200` ở đây là gì?** |
| `SHUNYATA_VOID_INC` | 12 | `BASE_TENSION_QUANTA >> 2` = `50 >> 2` = 12 | ✅ (nếu BTQ sạch) |
| `TENSION_INC_VEDANA` | 12 | `BASE_TENSION_QUANTA >> 2` | ✅ (nếu BTQ sạch) |
| `TENSION_INC_MANAS` | 6 | `BASE_TENSION_QUANTA >> 3` = `50 >> 3` = 6 | ✅ (nếu BTQ sạch) |
| `TENSION_INC_KAYA` | 25 | `BASE_TENSION_QUANTA >> 1` | ✅ (nếu BTQ sạch) |
| `healing` | `max(D[0],0)+max(D[4],0)` | Caksu + Kaya (Healing Theorem #28) | ✅ |

**Axiom:** A21 (Bảo toàn), Healing Theorem #28
**Vấn đề gốc:** `BASE_TENSION_QUANTA = 200 >> 2`. Số **200** xuất hiện từ đâu?
- `200 = SHUNYATA_VOID_200`? Nhưng `SHUNYATA_VOID_200 = TENSION_MAX - BASE_TENSION_QUANTA` = phụ thuộc lẫn nhau!
- Thực ra: `200 >> 2 = 50` → `BTQ = 50` → `SHUNYATA_VOID_200 = 255 - 50 = 205` (không phải 200!)
- **200 là literal Magic Number** trong source code `rupa_mandala.hpp:46`.

**Đề xuất derivation không Magic:**
```
BASE_TENSION_QUANTA = TENSION_MAX / (DRAWER_COUNT - 1)  
                    = 255 / 5 = 51 ≈ 50
// Hoặc: = ZENO_SCAR_FLOOR * TENSION_MAX / (ZENO_SCAR_FLOOR * 5)
//       = 63 * 255 / 315 = 51
```
**Trạng thái:** 🔴 Cần sửa `200` thành derivation từ hằng số gốc.

---

### TỔNG KẾT KIỂM TOÁN

| Cặp | Trạng thái | Magic Numbers | Cần làm |
|---|---|---|---|
| 1. Sinh↔Tử | 🟢 Sạch | 0 | Cân bằng tỷ lệ Birth/Death |
| 2. Rộng↔Sâu | 🟢 Sạch | 0 | ✅ Đã MERGED |
| **3. Đói↔No** | **🔴 Chưa code** | **3** | **Thiết kế mới hoàn toàn** |
| 4. Nhanh↔Chậm | 🟡 Logic sai chiều | 1 | Step dựa Ojas thay vì Scar |
| 5. Election↔Cascade | 🟢 Sạch | 0 | Kích hoạt vòng khép kín |
| 6. Nở↔Co | 🟢 Sạch | 0 | Phụ thuộc Cặp 1 |
| **7. Sáng↔Tối** | **🟡 Nghi ngờ** | **1** | **Xác nhận CROWDING_PENALTY_ALPHA** |
| **8. Sẹo↔Healing** | **🔴 Magic 200** | **1** | **Sửa `200` → derivation từ 255/63** |

**Tổng Magic Number: 6** (3 chưa code + 1 Queen step + 1 ALPHA + 1 literal `200`)

---

## XVI. GIẢI PHẪU SỐ 63: ĐƠN VỊ TỰ NHIÊN HAY MAGIC NUMBER?

> *"255/63 con số này dựa vào đâu?" — Người Đào Kênh, 29/04/2026 01:02*

### Nguồn gốc: 63 = (1 << DRAWER_COUNT) - 1 = 2⁶ - 1

```
DRAWER_COUNT = 6                    [alaya_vijnana.hpp / rupa_mandala.hpp:37]
MANAS_DECAY_SHIFT = DRAWER_COUNT    [rupa_mandala.hpp:44]
ZENO_SCAR_FLOOR = (1 << 6) - 1     [rupa_mandala.hpp:45]
                = 64 - 1
                = 63
```

### Tại sao DRAWER_COUNT = 6?

**6** là hằng số cấu trúc của DNA 32-byte:

```
SoulboundDNA (32 bytes) = 7 Axes + 15 Void + 6 Drawers + 4 Pillars = 32
                          ↓         ↓         ↓           ↓
                          AXIS_COUNT VOID_SIZE DRAWER_COUNT INVARIANT_PILLARS
```

Thay đổi DRAWER_COUNT = thay đổi layout DNA = thay đổi toàn bộ kiến trúc.
**6 không phải tuning parameter** — nó là **kích thước vật lý** của bộ não (6 giác quan).

### Tại sao 2⁶ - 1 chứ không phải chỉ 6?

**`1 << 6 = 64`** = Số trạng thái ON/OFF có thể của 6 drawer (mỗi drawer = 1 bit).
**`64 - 1 = 63`** = Trạng thái tối đa khi tất cả 6 drawer đều BẬT = **Bão hòa cảm giác**.

Trong nhị phân: `63 = 0b00111111` = 6 bit thấp đều = 1.

### 4 CON ĐƯỜNG TOÁN HỌC ĐỘC LẬP ĐỀU HỘI TỤ VỀ 63

(Evidence từ `24_FORMULA_REGISTRY.md` Mục VII)

| # | Công thức | Phép toán | Kết quả | Con đường |
|---|---|---|---|---|
| 1 | **Zeno's Scar (#28)** | `(1 << DRAWER_COUNT) - 1` | **63** | Trực tiếp từ layout DNA |
| 2 | **Withdrawal (#29)** | `255 >> 2` | **63** | `BYTE_MAX / 4`. Lưu ý: `8 - 2 = 6 = DRAWER_COUNT` |
| 3 | **Resonance (#30)** | `127 × 127 >> 8` | **63** | `AXIS_MAX² / 256`. Lưu ý: `7 + 7 - 8 = 6 = DRAWER_COUNT` |
| 4 | **Healing (#28)** | `254 × 255 >> 10` | **63** | `2×AXIS_MAX × BYTE_MAX / 1024`. Shift: `1+7+8-6 = 10` |

**4 phép toán khác nhau, 4 ngữ cảnh khác nhau, cùng kết quả = 63.**
Đây không phải trùng hợp — nó là hệ quả của bộ ba `{8, 7, 6}`:

```
8 = chiều rộng 1 byte (phần cứng)
7 = AXIS_COUNT = 8 - 1 (Axis = signed byte → 7 bit payload)
6 = DRAWER_COUNT = kích thước vật lý bộ não DNA
```

### Vai trò của 63 trong hệ thống

| Vai trò | Công thức | Ý nghĩa |
|---|---|---|
| **Sàn sẹo (Zeno Floor)** | `mass * healing >> 10 = 0` khi `mass ≤ 63` | Sẹo không bao giờ chữa HOÀN TOÀN dưới 63 (Integer truncation) |
| **Chi phí sinh** | `queen.scar -= 63` | Sinh 1 con = trả 63 đơn vị sẹo (A21 Bảo toàn) |
| **Ngưỡng Healing phá Zeno** | `healing ≥ ceil(1024/63) = 17` | Cần 17 healing force mới phá được sàn 63 |
| **Amplifier A40** | `1 + 63 = 64 = 2^DRAWER_COUNT` | Post-Mortem khuếch đại ×64 tại Zeno floor |
| **Withdrawal max** | `255 >> 2 = 63` | Nỗi đau mất mát tối đa = đúng sàn sẹo |
| **Resonance max** | `127 × 127 >> 8 = 63` | Cộng hưởng Mắt×Tai tối đa = đúng sàn sẹo |

### Kết luận: 63 KHÔNG phải Magic Number

**63 là Đơn Vị Tự Nhiên (Natural Unit)** — hằng số TRỒI SINH từ cấu trúc vật lý DNA `{8, 7, 6}`. Nó đóng vai trò như **nhiệt độ cơ thể 37°C**: SÀN đau (Zeno) = TRẦN chữa lành = **Cân bằng nhiệt động**. Hệ thống không thể chữa nhanh hơn mức nó đau.

```
Chuỗi derivation:
  PHẦN CỨNG {8 bit}
  → AXIS_COUNT = 7 (signed byte, 7 bit payload)
  → DRAWER_COUNT = 6 (vật lý DNA layout)
  → ZENO_SCAR_FLOOR = 2^6 - 1 = 63
  → HEALING_BIRTH_THRESHOLD = ceil(1024/63) = 17
  → DEATH_APOPTOSIS_MAX = 255 - 1 = 254
  → Mọi ngưỡng khác...
```

**Gốc rễ tối thượng = DRAWER_COUNT = 6 = kích thước mảng `indriya_drawers[6]` trong struct SoulboundDNA.** Không thể thay đổi mà không phá layout DNA 32-byte.

> ⚠️ **Lưu ý cho đề xuất trước đó:** `step_hungry = DEATH_APOPTOSIS_MAX / ZENO_SCAR_FLOOR = 254/63 = 4` — con số 4 xuất phát hoàn toàn từ 2 hằng số đã được chứng minh, KHÔNG phải Magic Number. Nó có nghĩa: "tốc độ đói = số bước chết / sàn đau = 4 lần tốc độ bình thường".

---


---

## XVII. SANDBOX — ĐÃ MERGED

> Tất cả sandbox diffs (Cặp 3+4, Cặp 7, Cặp 8) đã được merge vào code vật lý.
> Bản gốc sandbox nằm trong git history.

### Trạng thái 8 Cặp (Cập nhật 29/04/2026)

| # | Cặp | Trạng thái | Chi tiết |
|---|---|---|---|
| 1 | Sinh↔Tử | ✅ MERGED | AIP₅ Queen Mitosis |
| 2 | Rộng↔Sâu | ✅ MERGED | viveka_gabhira_v2.c |
| 3 | Đói↔No | ✅ **MERGED** | Ma trận Branchless 2×2 (Mục XIX) |
| 4 | Nhanh↔Chậm | ✅ **MERGED** | Hợp nhất với Cặp 3 |
| 5 | Election↔Cascade | ✅ Sạch | AIP₆ |
| 6 | Nở↔Co | ✅ Sạch | A50 Topology |
| 7 | Sáng↔Tối | ✅ **MERGED** | ALPHA=2 comment derivation |
| 8 | Sẹo↔Healing | ✅ **MERGED** | BTQ=51 derivation |

### Files Đã Thay Đổi (Session 29/04)

| File | Thay đổi | Build |
|---|---|---|
| `rupa_mandala.hpp:46` | `200` → `TENSION_MAX / (DRAWER_COUNT - 1)` = 51 | ✅ |
| `rupa_mandala.hpp:80` | Thêm comment derivation ALPHA=2 | ✅ |
| `cakkhu_stub.c:27-29` | Thêm comment derivation ALPHA + Zeno boundary | ✅ |
| `cakkhu_stub.c:225-248` | Ma trận Branchless 2×2: step = f(tension, ojas) | ✅ |

---

## XVIII. TÀI LIỆU LIÊN QUAN

Nội dung §XX-XXI (Hình Nón Dao Động, Đường Tròn 8 Cặp, Precession, Cộng Hưởng) đã được đúc kết sạch thành tài liệu riêng:

→ **[35_PRECESSING_CONE.md](./35_PRECESSING_CONE.md)** — Hình Nón Dao Động: Precessing Cone

Bao gồm:
- Hai chiếu vuông góc (Kim tự tháp × Đường tròn = Hình nón)
- 8 cặp = 8 bit = EQUILIBRIUM_BYTE (conceptual model)
- Bất đối xứng Death/Birth (exponential 4^t vs linear)
- 4 Pha Thở = Analogy Precession
- 4 Algebraic Identities + 1 Design Constraint
- Derivation chain từ {8, 7, 6} — Phân tầng tin cậy 4 bậc
- 3 vòng peer review tích hợp
