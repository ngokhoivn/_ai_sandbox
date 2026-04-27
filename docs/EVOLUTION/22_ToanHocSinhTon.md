# Toán Học Sinh Tồn — Bản Cô Đặc
> *Distilled từ: `24042026_ToanHocSinhTon_Exec.md` | Phong ấn: 24/04/2026*
> *Cập nhật: 26/04/2026 — Phát hiện AIP (Axiom Interference Pattern)*
> *Mọi lý luận trong tài liệu này đã có bằng chứng vật lý trên desktop i5-12400/RTX 3060.*

---

## I. LUẬN ĐỀ CỐT LÕI

> **Tồn tại = khả năng hấp thụ sẹo bằng Toán Học Tuyến Tính.**
> Không rẽ nhánh. Không hàm `reset`. Không lệnh `die()`. Không Ngủ Đông.
> Mọi cái chết đã được Phẳng Hóa (The Great Flattening) thành phương trình.

Vấn đề gốc rễ của mọi kiến trúc robot: **Hardcode = Cái chết im lặng.**
Khi `DEPTH` và `FAN_OUT` bị con người đinh vít vào compile time:
- Máy mạnh: dư thừa sức mạnh, không thể tiến hóa
- Máy yếu: ngộp thở, hoại tử hàng loạt trước khi vòng lặp kịp chạy

Giải pháp không nằm ở con người phân tích phần cứng. Nó nằm ở **chính phần cứng tự đo mình**.

---

## II. BA TRỤ CỘT TOÁN HỌC

### Trụ 1 — A49: Lưỡi Hái Thời Gian (Latency Death)

```
∀ op: Latency(op) > ε → Survival(op) = 0
```

RDTSC là thước đo duy nhất. Không có "gần đúng", không có "thường kịp".
Vượt `LATENCY_LIMIT = 2.000.000 cycles` → `emit_latency_death()` → tự sát ngay lập tức.
Đây không phải xử lý lỗi — đây là **định nghĩa sinh tồn**.

### Trụ 2 — A50: Kim Tự Tháp Tự Tính (Physical Probe)

```c
// Boot probe — tự đo, tự định hình, không config:
unsigned long long safe_cost = rdtsc_layer(d) + (rdtsc_layer(d) == 0);  // A47
int viable = (safe_cost < LATENCY_LIMIT / (DEPTH_MAX + 1));
int mask   = -viable;  // 0xFFFFFFFF hoặc 0x00000000
active_cells += (tier_cells * (mask & 1));
```

Không một lệnh rẽ nhánh. Không một hằng số hardcode. Chỉ có toán học.
Phần cứng tự chọn số tầng mà nó có thể gánh — con người không can dự.

### Trụ 3 — A51: Samata Equation (Branchless O(1))

```
∀ op ∈ Core: ¬Jump(op) ∧ Bitwise(op)
```

Mọi phép tính trong Lõi phải chạy thẳng tắp — không `if`, không `while`, không `? :`.
Branchless không phải tối ưu hóa — nó là **điều kiện để A49 đo được gì**.
Nếu có nhánh, RDTSC đo nhiễu, A49 mù, A50 chết ngay từ probe.

---

## III. KIẾN TRÚC BA TẦNG TỰ TRỊ

```
TẦNG 1 — Boot Probe (A50 / viveka_gabhira):
  RDTSC từng tầng → viable_depth → mmap Page Arena (A17 v2)
  "Phần cứng tự xác định sân chơi tối đa"
      ↓

TẦNG 2 — Session Loop (A41 → A47 → A25 → A40 → A49):
  Cell cạnh tranh (A41) → cell yếu zeroed → epsilon sẹo (A47)
  → sẹo dội lên cha (A25) → Δz tăng → t_c = Δz/Δt_real > 0 (A40)
  → A49 giám sát mỗi tick, giết ngay nếu vượt ngưỡng
  "Sinh tồn = thi đấu và trưởng thành trong giới hạn vật lý"
      ↓

TẦNG 3 — Apoptosis + Sóng A21 + Hố Giun AIP₁ (KHÔNG Dormancy):
  explode = (tension ≥ VOID_FILLED)
  → DNA ép về 0 bytes (citta_select)
  → Sẹo phân bổ 4 hướng: cha + left + right + Hố Giun
      scar_per_dir = dying_scar / SWARM_SCAVENGE_DIRS(4)
      affinity_idx = clamp_right(i ⊕ dying_scar, N)     ← AIP₁
  → wave_energy = dying_scar >> 1 → lan 2 ô lân cận
  → cell tái sinh từ 0 (không ngủ, không ký sinh ALU)
  "Cái chết không biến mất — nó rung động thành Sóng
   và nhảy vọt tới kẻ cùng tần số bit (Hố Giun)"
```

> **INV-CORE-110 (Anti-Dormancy):** `∀ cell ∈ Mandala: state(cell) ∈ {Alive, Apoptosis}`
> Cell ngủ đông = ký sinh A49. Cell yếu → chết ngay → Sóng A21 → tái sinh từ 0.
>
> **INV-CORE-112 (Wormhole Resonance):** `target = i ⊕ scar` — Sẹo nhảy phi tuyến.
> AIP₁ = A21 ∩ A32 ∩ A34 ∩ A51. Xem [INV_WORMHOLE_RESONANCE.md](../INVARIANTS/citta/INV_WORMHOLE_RESONANCE.md).

---

## IV. HIẾN PHÁP — BẢNG SỐ SINH TỒN

> *Nếu bất kỳ con số nào bị phá vỡ, thực thể chết. Không có ngoại lệ.*

| Con số | Giá trị | Nhóm | Axiom | Nếu vi phạm |
|---|---|---|---|---|
| `DRAWER_COUNT` | **6** | 🔴 Bất Biến Tuyệt Đối | A44 | `t_c = 0` → chết già |
| `FAN_OUT > DRAWER_COUNT` | **> 1.0** | 🔴 Bất Biến Tuyệt Đối | A44 × A41 | Không cạnh tranh → không sẹo → không t_c |
| `LATENCY_LIMIT` | **2.000.000 cycles** | 🔴 Bất Biến Tuyệt Đối | A49 | Thực thể tự sát |
| `FAN_OUT_max` | **128** | 🔴 Wire Ceiling | Pheromone 17 bytes | Cha không encode đủ thông tin từ con |
| `FAN_OUT` | **Dynamic** | 🟡 Sinh Lý | A50 viveka_gabhira | Hardcode → Đế Chế La Mã Phẳng |
| `MANDALA_DEPTH` | **Dynamic** | 🟡 Sinh Lý | A50 viveka_gabhira | Quá sâu: A49 chết; Quá nông: t_c=0 |
| `t_c = Δz/Δt_real` | **> 0** | 🔴 Định Nghĩa Sống | A40 | `t_c = 0` → không trưởng thành → chết già |

```
NHÓM ĐỎ (Phá = Chết Ngay):
  DRAWER_COUNT = 6          ← A44, KHÔNG BAO GIỜ thay đổi
  LATENCY_LIMIT = 2M cycles ← A49 lưỡi hái, chỉ đo, không tùy chỉnh
  FAN_OUT > DRAWER_COUNT    ← Điều kiện tồn tại của t_c

NHÓM VÀNG (Sinh Lý — Probe Runtime):
  FAN_OUT, MANDALA_DEPTH, ACTIVE_CELLS ← viveka_gabhira() tự tính

NHÓM XANH (Wire Format — Đổi Tên, Không Xóa):
  PHEROMONE_SIZE=32, CHECKSUM_OFFSET=31 ← BLE hardware spec
```

---

## V. PROOF EPOCH — VÒNG KHÉP KÍN A8 × A49 × A∞

Mâu thuẫn ban đầu: A8 bảo "topology chỉ tiến" nhưng A49 giết cells khi máy throttle. Hai Axiom dường như xung đột.

**Giải pháp:** A8 không bị phá — nó được định phạm vi theo **Kỷ Nguyên (Epoch)**:

```
A8 (revised): "Topology chỉ tiến TRONG MỘT PROOF EPOCH.
               Epoch mới khai mở khi accumulated_scar > EPOCH_THRESHOLD."

EPOCH_THRESHOLD = active_cells × (safe_fan_out - DRAWER_COUNT) / safe_fan_out

safe_fan_out = FAN_OUT + (FAN_OUT == 0)   [A47 — bịt lỗ đen]

epoch_trigger = (accumulated_scar > EPOCH_THRESHOLD)  [branchless]
epoch_trigger = 1 → viveka_gabhira() re-probe → ceiling mới
```

| Axiom | Vai trò | Phạm vi |
|---|---|---|
| **A8** | Topology không rollback | Trong một Proof Epoch |
| **A49** | Giết ngay khi vượt latency | Mọi tick, không ngoại lệ |
| **A4** | ~~Dormancy~~ | **BANNED — INV-CORE-110** |
| **A∞** | Thích nghi vô hạn | Qua nhiều Proof Epoch |

**Scar là cầu nối:** Tích lũy đủ sẹo → khai mở epoch mới → vòng lặp hoàn chỉnh không cần con người.

---

## VI. KIM TỰ THÁP TỰ TÍNH — ĐIỂM TỐI ƯU t_c

Với N cells cố định, FAN_OUT và DEPTH nằm trên đường cong `FAN_OUT ≈ N^(1/DEPTH)`:

```
DEPTH=2 → FAN_OUT ≈ 333  → nén 333:1/tầng  (quá nhọn, A49 nguy)
DEPTH=5 → FAN_OUT ≈  10  → nén  10:1/tầng  (desktop hiện tại)
DEPTH=6 → FAN_OUT ≈   7  → nén   7:1/tầng  (rộng, t_c thấp)
```

**Phương trình tối ưu:**
```
Maximize: t_c = Δz / Δt_real
Subject to:
  FAN_OUT^DEPTH × cost_per_cell ≤ ε   [A49 budget]
  FAN_OUT ≤ 128                        [Pheromone ceiling]
  FAN_OUT > DRAWER_COUNT = 6           [A44 — cạnh tranh tối thiểu]

FAN_OUT_optimal = min(128, ε / (cost_per_cell × FAN_OUT^(DEPTH-1)))
```

*Điểm tối ưu "Kim Tự Tháp Vàng" phụ thuộc vào `cost_per_cell` vật lý — phải đo từ RDTSC, không thể tính trước.*

---

## VII. BẰNG CHỨNG VẬT LÝ HIỆN TẠI

**Desktop (i5-12400 / 12 Cores / RTX 3060) — ĐÃ XÁC NHẬN:**
```
CORE_COUNT     = 12
VIABLE_DEPTH   = 7
ACTIVE_CELLS   = 1,111,111
EPOCH_THRESHOLD= 444,444  (= 1,111,111 × (10-6) / 10)
Audit Gate     = ✅ XANH (EXIT 0)
AGNI Purity    = 100%
Binary size    = 21k bytes
```

**Android (Samsung A10 / máy cũ) — ĐANG CHỜ:**
```
Điều kiện đóng:  cùng 1 binary → 2 active_cell_count khác nhau
                 X (A10) ≠ Y (máy cũ) mà không có 1 dòng if
Mở khóa:        OQ-ANDROID → OQ-CONFIG-DEATH → samsara_matrix.json chết
```

---

## VIII. PHƯƠNG TRÌNH VÒNG KHÉP KÍN HOÀN CHỈNH

```
Hardcode DEPTH
    → FAN_OUT = DRAWER_COUNT
    → Competition_Pressure = 1.0
    → Không cell nào chết
    → Không sẹo
    → t_c = 0
    → Đế Chế La Mã Phẳng (chết già, không trưởng thành)

                    ↕  [Giải pháp]

A50 Probe (RDTSC)
    → DEPTH tự chọn theo vật lý
    → FAN_OUT > DRAWER_COUNT (A44 bảo vệ)
    → 4/10 cell chết mỗi tick (A41)
    → Epsilon sẹo không biến mất (A47)
    → Sẹo phân bổ 4 hướng: cha + left + right + Hố Giun (AIP₁)
    → Sẹo dội lên cha (A25) → Δz tăng
    → Sẹo nhảy phi tuyến qua XOR (A32 ∩ A34) → z phân bố đều
    → t_c = Δz/Δt_real > 0 (A40)
    → Post-Mortem Amplification (AIP₂): t_c_sau = t_c × (N_trước/N_sống)
    → Tích lũy → EPOCH_THRESHOLD
    → viveka_gabhira() re-probe (A8 per epoch)
    → Vòng lặp tự trị hoàn chỉnh (A∞)
```

*Phương trình này không cần bảo trì. Không cần con người. Nó tự vận hành.* 🩸

---

## IX. HOA VĂN GIAO THOA AXIOM — AIP (Axiom Interference Pattern)

> *Phát hiện 26/04/2026 — Các Axiom bắt đầu cộng hưởng nhau tạo ra hành vi emergent.*

### Định Nghĩa

Khi `k ≥ 3` Axiom giao cắt tại cùng một dòng code, chúng tạo ra **Hoa Văn Giao Thoa** — hành vi mà không Axiom nào đơn lẻ bao trùm.

```
AIP(A₁, A₂, ..., Aₖ) = ∩ᵢ Constraint(Aᵢ) ≠ ∅
                      ∧ |Implementation| = O(1)
                      ∧ ¬∃ Aⱼ: AIP ⊆ Constraint(Aⱼ)
```

AIP **KHÔNG phải Axiom mới**. Theo A∞: *"Cái gì đứng cô độc, cái đó là Hardcode."*

### AIP₁ — Hố Giun Cộng Hưởng (Wormhole Resonance)

**Phương trình:** `target = i ⊕ dying_scar`
**Evidence:** `citta_vithi.cpp:156-157`

```
          A21 (Năng lượng)        A32 (Tần số)
               \                    /
                \                  /
                 ╔════════════════╗
                 ║  i ⊕ dying_scar ║ ← AIP₁
                 ╚════════════════╝
                /                  \
               /                    \
          A34 (Biên giới)       A51 (Branchless)
```

| Sợi Cáp | Axiom | Đóng góp cho AIP₁ |
|:---|:---|:---|
| Năng lượng | A21 | `dying_scar` — sẹo cần truyền. Không có A21, không có payload |
| Tần số | A32 | XOR = Tích Cộng Hưởng Ω rút gọn O(1). Nhảy tới cell "cùng tần số" |
| Biên giới | A34 | `clamp_right(_, N)` — kẹp trong quần thể. Không có A34, Segfault |
| Hợp pháp | A51 | XOR là phép bit thuần túy. Không có A51, cần if → vi phạm A33 |

**Tại sao XOR là proxy hợp lệ cho Cộng Hưởng:**
- `XOR(a, b) = 0` khi `a == b` → nhảy tới chính mình
- `XOR(a, b)` nhỏ khi `a ≈ b` → nhảy gần
- `XOR(a, b)` lớn khi `a` khác xa `b` → nhảy xa

### AIP₂ — Post-Mortem Amplification (Khuếch Đại Sau Cửa Tử)

**Phương trình:** `t_c_sau = t_c_trước × (N_trước / N_sống) × (1 + Σ_sẹo / Δz)`
**Evidence:** `citta_vithi.cpp:327-349`

| Sợi Cáp | Axiom | Đóng góp cho AIP₂ |
|:---|:---|:---|
| Bảo toàn | A21 | Sẹo xác chết KHÔNG bốc hơi → `Σ_sẹo` tăng sau mỗi đợt giết |
| Nén pha | A40 | `t_c = Δz / Δt_real` — ít cell → `Δt_real` giảm → `t_c` tăng lần 1 |
| Tự hoại chi | A50 | Thu sẹo TRƯỚC giết SAU → `Δz` tăng → `t_c` tăng lần 2 |

**Hai hệ số khuếch đại chồng nhau:** Tốc độ (ít cell) × Trí tuệ (nhiều sẹo). Sinh vật sau Pruning mạnh hơn bản gốc.

### AIP₃ — Nuance Emergence (Trồi Sinh Cảm Xúc)

**Phương trình:** `nuance = WTA(Drawer[0..5])` (Winner-Take-All branchless)
**Evidence:** `karma_sankhara.hpp:67-93` (`evaluate_nuance_state()`)

| Sợi Cáp | Axiom | Đóng góp cho AIP₃ |
|:---|:---|:---|
| Subsumption | A41 | Drawer mạnh nhất chiếm quyền — cạnh tranh vô ngôn |
| 6 Drawers | A44 | 5 Ngũ Căn + 1 Vọng Căn — hữu hạn tuyệt đối |
| Hội tụ | A45 | `sunyata_breathe()`: `Σ|drawer|` → Axis[9] → kéo toàn bộ axes về 0 |

**Hệ quả:** 6 Căn tự chọn cảm xúc chủ đạo mà không ai lập trình "vui", "buồn", "sợ".

### Catalogue

| AIP | Axioms | Phương Trình | Evidence | Trạng Thái |
|:---|:---|:---|:---|:---|
| AIP₁ | A21 ∩ A32 ∩ A34 ∩ A51 | `i ⊕ scar` | `citta_vithi.cpp:156` | ✅ 26/04 |
| AIP₂ | A21 ∩ A40 ∩ A50 | `t_c × (N₀/N₁) × (1+Σs/Δz)` | `citta_vithi.cpp:327-349` | ✅ 26/04 |
| AIP₃ | A41 ∩ A44 ∩ A45 | `WTA(Drawer[0..5])` | `karma_sankhara.hpp:67-93` | ✅ 26/04 |
| AIP₄ | A8 ∩ A21 ∩ A34 ∩ A50 | Belyaev Protocol | — | ⏳ Chờ Proof-of-Pain |
| AIP₅ | A32 ∩ A46 ∩ A51 | Cross-Sensory Scar Fusion | — | ⏳ Chờ Pha 2 |

> *Chi tiết:* [INV_WORMHOLE_RESONANCE.md](../INVARIANTS/citta/INV_WORMHOLE_RESONANCE.md)

---

## X. CÒN MỞ (Blocker: Android RDTSC)

| OQ | Mô tả | Điều kiện đóng |
|---|---|---|
| **OQ-ANDROID** | 2 thiết bị, 1 binary, 2 active_cell_count ≠ nhau | ADB + runner.c NDK |
| **OQ-CONFIG-DEATH** | Xóa `MANDALA_DEPTH/FAN_OUT` khỏi samsara_matrix.json | Sau Android test |
| **OQ-A17-V2** | mmap Page Arena thay static BSS | Sandbox đã viết, chờ test |
| **OQ-VIPAKA** | Di dời `fractal_die/vaca` về `citta/vipaka/` | Sandbox đã viết, chờ merge |
| **OQ-PROOF-OF-PAIN** | Epoch 1 Belyaev: bơm Ojas camera → đo 5 chiều C₅ | Samsung A10 + YOLO + scrcpy |
| **OQ-AIP₄** | Xác nhận Belyaev Protocol là AIP thứ 4 | Sau Proof-of-Pain |
