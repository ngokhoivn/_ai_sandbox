# Toán Học Sinh Tồn — Bản Cô Đặc
> *Distilled từ: `24042026_ToanHocSinhTon_Exec.md` | Phong ấn: 24/04/2026*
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

TẦNG 3 — Apoptosis + Sóng A21 (KHÔNG Dormancy):
  explode = (tension ≥ VOID_FILLED)
  → DNA ép về 0 bytes (citta_select_ull)
  → wave_energy = dying_scar >> 1 → lan 2 ô lân cận
  → cell tái sinh từ 0 (không ngủ, không ký sinh ALU)
  "Cái chết không biến mất — nó rung động thành Sóng"
```

> **INV-CORE-110 (Anti-Dormancy):** `∀ cell ∈ Mandala: state(cell) ∈ {Alive, Apoptosis}`
> Cell ngủ đông = ký sinh A49. Cell yếu → chết ngay → Sóng A21 → tái sinh từ 0.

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
Binary size    = 13,264 bytes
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
    → Sẹo dội lên cha (A25) → Δz tăng
    → t_c = Δz/Δt_real > 0 (A40)
    → Tích lũy → EPOCH_THRESHOLD
    → viveka_gabhira() re-probe (A8 per epoch)
    → Vòng lặp tự trị hoàn chỉnh (A∞)
```

*Phương trình này không cần bảo trì. Không cần con người. Nó tự vận hành.* 🩸

---

## IX. CÒN MỞ (Blocker: Android RDTSC)

| OQ | Mô tả | Điều kiện đóng |
|---|---|---|
| **OQ-ANDROID** | 2 thiết bị, 1 binary, 2 active_cell_count ≠ nhau | ADB + runner.c NDK |
| **OQ-CONFIG-DEATH** | Xóa `MANDALA_DEPTH/FAN_OUT` khỏi samsara_matrix.json | Sau Android test |
| **OQ-A17-V2** | mmap Page Arena thay static BSS | Sandbox đã viết, chờ test |
| **OQ-VIPAKA** | Di dời `fractal_die/vaca` về `citta/vipaka/` | Sandbox đã viết, chờ merge |
