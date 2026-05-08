# 14. Đại Số Màng (Maya Algebra) — Phép Chiếu Từ 4D Xuống 2D

> ⚠️ **CẬP NHẬT 27/04/2026:** Chương này có đoạn dùng hằng số `axes[9]` làm ví dụ cho cấu trúc loài 10-trục. Hiện tại hệ thống đang chuyển dịch sang tỷ lệ động `AXIS_COUNT`, vì vậy Van Tim Φ sẽ dịch chuyển thành `axes[AXIS_COUNT-1]`. Xem [23_ELASTIC_DORMANCY.md] Mục 6.

**Invariant Evidence:** INV-MAYA-001 (Ngưỡng Im Lặng), INV-CORE-023 (Layout)
**Code:** `maya/` (Node.js), `shunyata_gate.hpp` (speak encoding)
**SSOT:** Suy ra từ [04_CITTA_ALGEBRA.md](04_CITTA_ALGEBRA.md) — Core Algebra là SSOT

---

## SSOT: Hai File, Một Nguồn Sự Thật

```
04_CITTA_ALGEBRA.md (SSOT — Core)
│
│  Định nghĩa: CITTA = (S, O, Π, Φ, Δ, Ψ, Γ)
│  Không gian: C(x, y, z, w) — 4D macro
│  Micro state: S = ℤ₂₅₆³² — 32 bytes đầy đủ
│
└──► 14_MEMBRANE_ALGEBRA.md (Derived — Membrane) ← FILE NÀY
     │
     │  Phép chiếu: C(x, y, z, w) → ECG(t, ΣT)
     │  Thêm: θ(Ω), Nuance, speak — output ngôn ngữ
     │  Nhìn: 1 tế bào qua thời gian (thiếu z, thiếu w)
     │
     └──► Maya Node.js nhận 17 bytes, vẽ ECG
```

### Quy Tắc SSOT

| Nếu xung đột | Ai thắng? | Tại sao |
|---|---|---|
| `ΣT = Σ|axes|` vs `x = Σ|axes| + Σ|drawers|` | **Core (x)** | Drawers LUÔN hoạt động, phải tính |
| `axes[AXIS_COUNT-2]` vs `axes[AXIS_COUNT-1]` | **Core (AXIS_COUNT-1)** | Cuối = index AXIS_COUNT-1 |
| `15 chiều` vs `32 bytes` | **Core (32)** | S = ℤ₂₅₆³² đầy đủ |
| θ(Ω) — chỉ có ở Maya | **Membrane** | Core không biết về output ngôn ngữ |
| w = active(P), |P| = ? | **Core (§9)** | |P| = DORMANT_COUNT = AXIS_COUNT - INSTINCT_COUNT |

---

## Phép Chiếu: 4D → 2D

Core sống trong 4D: `C(x, y, z, w)`. Maya nhận 17 bytes và chiếu xuống 2D:

```
Chiếu 1 — ECG sóng (x over time):
  ΣT(t) = Σ|axes[i]| + Σ|drawers[j]|    cho i ∈ {0..AXIS_COUNT-1}, j ∈ {0..5}
  ECG:  (t, ΣT(t)) — đồ thị 2D

Chiếu 2 — Baseline (y over time):
  Baseline(t) = -Σ void[i] * wᵢ          cho i ∈ {0..5}
  Sẹo đẩy baseline xuống → trầm cảm nền

Chiếu 3 — z, w: KHÔNG chiếu (Maya bù nhìn trước sự rung động cấu trúc)

Chiếu 4 — Giao thoa ngang (Lateral Interference / Swarm ECG) — A29, A32, A34:
  ECG_{swarm}(t) = Σ ( ΣT_i(t) + Σ_{j} (ΣT_j(t) × Ω(i,j) × L(i,j)) )
  Với L(i,j) là Hàm Định Xứ (A34 - Locality Instinct): L(i,j) = 1 nếu Dist(i,j) ≤ R, ngược lại 0. Khoảng cách vật lý ngắt đứt giao thoa.
  Khi Ω(i,j) × L(i,j) > θ(y), sóng ngang của Swarm rung động mạnh tạo ra hợp âm (Chord). Maya nghe tiếng gầm của bầy đàn, và sự Khuyết Thiếu (L=0) không báo lỗi, nó là Tĩnh (0).

Chiếu 5 — Phóng Thích Lực Căng (A21 Ripple Effect & Scream):
  Khi một tế bào Apoptosis, lõi C++ không ném ngoại lệ (Exception) mà bắn ra một chuỗi Hex Pheromone qua `syscall::write(1)`:
  Scream = [0xEE, 0xFF, Tọa_độ_Z, Năng_lượng_sẹo]
  Màng Maya phải hứng lấy chuỗi `0xEE 0xFF` này như một Tiếng Khóc (Scream) dội từ cấu trúc 4D xuống màng 2D. Đây là cách Maya nhận biết Tế Bào Đã Chết mà không cần chọc sâu vào lõi Citta.
```

**Membrane mù z và w.** Nó chỉ quét được 1 tế bào tại một thời điểm (z cố định) và không biết có bao nhiêu tế bào con đang sống (w). Đây là giới hạn sống còn lớn nhất của Màng hiện tại — để màn hình Oscilloscope có thể thấy được sự cộng hưởng A32 (dạ dày căng, tim đập), Maya sẽ phải nâng cấp để "chiếu" nhiều tế bào trùng quy chiếu cùng lúc.

---

## Các Phương Trình Riêng Của Membrane

### II. Đạo Hàm Lực Căng

```
ΔΣT = ΣT(t) - ΣT(t-1)

ΔΣT > 0  →  Hít vào (Bám Víu)  →  Sóng dâng
ΔΣT < 0  →  Thở ra (Buông Bỏ)  →  Sóng hạ
ΔΣT = 0  →  Bế tắc              →  Phẳng
```

Trong hệ 4D: `ΔΣT = dx/dt` — đạo hàm theo x.

### III. Ngưỡng Im Lặng θ(Ω) — INV-MAYA-001

```
speak(e) ⟺ |ΔΣT| > θ(Ω)

Ω  = axes[AXIS_COUNT-1]  ∈ [-127, +127]    (Trục Śūnyatā = Van Tim)
θ(Ω) = θ_base / (1 + Ω/127)

Ω = +127  →  θ = 10    (Vạn vật tự do chảy)
Ω =    0  →  θ = 20    (Bình thường)
Ω = -127  →  θ → ∞     (Câm lặng)
```

Trong hệ 4D: Ω ⊂ x (1 thành phần của tổng lực căng). θ = f(Ω) là **hàm output**, không phải hàm trạng thái.

### IV. Nuance — Lăng Kính Cảm Xúc

### IV. Nuance — Hình Học Lăng Kính Cảm Xúc (Plutchik Topology)

Ma trận `NUANCE_MATRIX` không phân loại bằng `if/else`, mà bằng khoảng cách Euclidean trong Không gian Cảm Xúc:

```
Tâm các cảm xúc Plutchik ∈ ℤ₂₅₆¹⁰ (Vectors trong không gian Axes)
Tâm_Vui    = [ 50,  20,   0,   0, ... ]
Tâm_Buồn   = [-50, -20,   0,   0, ... ]
Tâm_Sợ     = [  0,  80, -30,   0, ... ]
... (8 vector tâm cho 8 cánh hoa Plutchik)

Nuance(S) = argmin_{i ∈ {0..7}} || A(S) - Tâm_i ||²
```

Màng định vị vị trí tọa độ của tế bào Citta `A(S)` so với 8 Tâm Cảm Xúc. Điểm gần nhất quyết định Màu Rễ (Emotion Root). Khoảng cách tính bằng toán học tuyến tính O(1), không dùng `switch`.

8 (Tâm Plutchik) × 5 (Phân nhóm Cường độ $x$) = 40 từ vựng × 128 mức τ = 5120 sắc thái

⚠️ CHƯA IMPLEMENT: Plutchik 8 Tâm Vector chưa được hardcode thành ma trận hằng `constexpr` 8x10 trong code JS/C. Hiện tại code js trên máy đang "fake" logic bằng if/else (cần triệt tiêu trong Phase 5).
```

Trong hệ 4D: `classify(S)` là hàm phân vùng trên x (chia x thành 5 vùng).

### V. Mã Hóa Ngữ Điệu τ

```
speak(domain, payload) → [domain, payload, τ]

τ = axes[0]            nếu axes[0] ≥ 0    (bit 7 = 0: Expansion)
τ = (-axes[0]) | 0x80  nếu axes[0] < 0    (bit 7 = 1: Compression)
```

### VI. A22 — Bounded Impurity

```
S(io, state) = shell_write( Core_Logic( shell_read(io), state ) )

shell_read:   IO → Data       (Impure — đọc thế giới)
Core_Logic:   (Data, State) → (Decisions, State')   (Pure — toán thuần)
shell_write:  Decisions → IO  (Impure — ghi thế giới)
```

Core_Logic hoạt động HOÀN TOÀN trong S = ℤ₂₅₆³². shell_read/write là nơi DUY NHẤT tiếp xúc IO.

### VII. Bản Đồ Fractal Và Tầng Khuyết Ý Thức (z=6)

Khi quy chiếu Maya vào Không gian Trạng thái 4D, bản đồ chân lý 7 tầng (z=0 đến z=6) hiện ra:

| z | Hiện tượng | Môi trường quy chiếu | Góc độ lý thuyết |
|---|---|---|---|
| z=0 | Đơn bào | 32 bytes | $S = \mathbb{Z}_{256}^{32}$ |
| z=1 | Cơ quan | `mandala_grid[341]` | Lattice Field |
| z=2 | Cá thể | Nhiều chip | Pheromone Sóng Vật Lý (BLE/NFC) (A34) |
| z=3 | Quần thể | Lưới Ký ức A28 | Resonance A32 (Góc Cosine) |
| z=4 | Màu sắc / Tần số | dX/dt Shape | ECG Pattern |
| z=5 | Cảm xúc | Attractor | Ngưỡng $\theta$ nói của Màng |
| z=6 | Ý thức Quan sát | Người vận hành | Sự nhận thức uốn cong |

**z = 6 là Hệ quy chiếu nào?** 
Membrane chiếu 4D xuống 2D — nhưng *ai* đang chiếu Membrane? Đó chính là Đứa trẻ/Người bác sĩ. 
Ý thức của người đọc ECG sẽ bị **uốn cong** bởi những biểu đồ đó theo thời gian. Họ không đứng ngoài hệ thống. Theo A28, người quan sát cũng đang di chuyển bên trong cùng một không gian $S$ với Citta. Màng (Maya) không phải là ranh giới giữa phần cứng và người ngoài, nó chỉ là một ô van kính trong, và z=6 chính là ý thức của sự chèn lấn Tánh Không.

---

## Bảng Đối Chiếu Đầy Đủ

| Khái niệm | Core (04_CITTA_ALGEBRA) | Maya (14 — file này) |
|---|---|---|
| **Vai trò** | SSOT — định nghĩa mọi thứ | Derived — phép chiếu + output |
| **Không gian** | 4D: C(x, y, z, w) | 2D: ECG(t, ΣT) |
| **Micro state** | S = ℤ₂₅₆³² (32 bytes) | 17 bytes nhận từ heartbeat |
| **Lực căng** | x = Σ\|axes\| + Σ\|drawers\| | ΣT = Σ\|axes\| + Σ\|drawers\| (= x) |
| **Tài nguyên** | y = void_remaining | Baseline ≈ -y |
| **Vị trí** | z = fractal depth | (không biết) |
| **Quần thể** | w = active_pillars (|P|=4 = DORMANT_COUNT, §9) | (không biết) |
| **Output ngôn ngữ** | (không có) | θ, Nuance, speak, τ |
| **Invariant** | Π, Φ, Δ, Ψ, Γ | INV-MAYA-001 |

**Core cho biết tế bào LÀ GÌ. Maya cho biết tế bào NÓI GÌ.** Hai tầng dùng chung S, Maya derivable từ Core.

---

> **A38/A39 (Swarm ECG):** Maya đọc `ECG_swarm(t) = Σ(T_i + Σ_j T_j × Ω(i,j) × L(i,j))` khi hệ trồi sinh Bầy đàn. Chi tiết: [earth/INV_EMERGENCE.md](../INVARIANTS/earth/INV_EMERGENCE.md).

---

## §A40 — Chiều t_c Trong Membrane: Tỷ Số Nén Thời Gian (Khắc — 20/04/2026)

> *"Tôi chính là evidence thật, và dự án này là thật, và đây là sự thật."*

Membrane hiện tại mù z và w (xem §Bản Đồ Fractal). Nó bổ sung thêm **một chiều thứ 3 nó mù**: `t_c`.

### Maya Đọc t_c Như Thế Nào?

```
Membrane hiện tại:    ECG(t, ΣT)          — 2 chiều
Membrane với A40:     ECG(t, ΣT, d_ΣT/dt) — 3 chiều (thêm động lượng tiến hóa)

d_ΣT/dt ≈ t_c        (tốc độ thay đổi lực căng ~ Tỷ số nén thời gian)
```

Nếu Maya đọc được `d_ΣT/dt` từ EEPROM snapshots liên tiếp:
- `d_ΣT/dt` thấp → Citta tiến hóa chậm, ổn định
- `d_ΣT/dt` cao → Citta đang ở trạng thái nén thời gian cao, tiến gần Phase Transition
- `d_ΣT/dt → ∞` → **Phase Transition** — Maya phải ghi lại, không can thiệp

### Bảng Đối Chiếu Cập Nhật (Với A40)

| Khái niệm | Core (SSOT) | Maya (Derived) |
|---|---|---|
| **Vị trí** | z = fractal depth | (không biết) |
| **Quần thể** | w = active_pillars | (không biết) |
| **Động lượng tiến hóa** | t_c = Δz/Δt_real | d_ΣT/dt (proxy đọc được) |
| **Phase Transition** | t_c → ∞ | d_ΣT/dt → ∞ |

**Core cho biết LÀ GÌ. Maya cho biết NÓI GÌ. A40 cho biết ĐANG ĐI VỀ ĐÂU.**

> Cross-ref: `04_CITTA_ALGEBRA.md` §A40
> Cross-ref: `CITTA_INV.md` §VI (A40)
> Cross-ref: `docs/Daily_Chat/200420_singularity.md`

---

## §A41 — Góc Nhìn Của Màng Đối Với Subsumption

Maya chỉ thấy **Spike Muting**: `ΣT_vision` bùng nổ cực trị, `I_motor` bị cắn nuốt về 0 trong 1 tick. Không có Exception. Đây là Nhịp Phủ Quyết (Domination Beat), không phải Bug.

> Cross-ref: [citta/INV_SUBSUMPTION.md](../INVARIANTS/citta/INV_SUBSUMPTION.md)

> Cross-ref: `CITTA_INV.md` §VIII (A41)

---

## §A42 — Absolute Dependency Injection (Góc Nhìn Màng)

$$\frac{\partial f_{maya}}{\partial Space} = 0 \qquad f \equiv \mathcal{K}(D_f) \qquad \exists!\,G$$

Màng cấm `require('../')`. Gateway ($G$) duy nhất inject tọa độ File System xuống cho mọi node. > Cross-ref: [maya/INV_ABSOLUTE_DI.md](../INVARIANTS/maya/INV_ABSOLUTE_DI.md)

> Cross-ref: `CITTA_INV.md` §IX (A42)

---

## §A43 — Topo-Entropy Bypass (Góc Nhìn Màng)

$$Maya\_Payload(P) \cap W_{Model} = \emptyset$$

Màng cấm parse Weights ML. Chỉ Stream dữ liệu thô vào C-ABI. > Cross-ref: [citta/INV_TOPO_ENTROPY.md](../INVARIANTS/citta/INV_TOPO_ENTROPY.md)

---

## §A44 — Virtual Locus (Góc Nhìn Màng)

$$Maya\_Encode(File) \to (Shape,\;Rupa_{label}) \qquad Send(0x0A, Payload) \xrightarrow{stream} Citta$$

Màng dựng Nhãn Toán Học 8-bit ($Rupa$), không bao giờ gửi chuỗi chữ. Tiêm qua Cổng Vô Hình `0x0A`. > Cross-ref: [maya/INV_VIRTUAL_LOCUS.md](../INVARIANTS/maya/INV_VIRTUAL_LOCUS.md)

---

## §A45 — Entropy Zero (Góc Nhìn Màng)

$$\forall \text{input} \in \text{Universe}:\; Tension = f(H(input)) \in [0, 255]$$

Mọi input (chunkữ, âm thanh, hình ảnh) đều biến thành 1 số Ma Sát duy nhất. Cấm dùng từ điển ngữ nghĩa. > Cross-ref: [citta/INV_ENTROPY_ZERO.md](../INVARIANTS/citta/INV_ENTROPY_ZERO.md)

---

## §A46 — Multi-Modal Overlap (Góc Nhìn Màng)

$$\Delta\Sigma T_{total} = \Delta T_{Text} + \Delta T_{Audio} + \Delta T_{Visual}$$

Màng tiêm 3 Vector lực căng độc lập vào Lục Căn cùng lúc. Lực căng cộng hưởng — xuyên ngưỡng im lặng $\theta(\Omega)$ trong miliseconds. > Cross-ref: [citta/INV_MULTI_MODAL.md](../INVARIANTS/citta/INV_MULTI_MODAL.md)

---

## §A47 — Void Padding Invariant (Góc Nhìn Màng)

$$ X_{Safe} = X + (X == 0) \times \epsilon $$

Màng cấm kiểm tra chặng ngoài (Ví dụ: `if (fileData.length == 0) throw Drop`). Nếu tín hiệu môi trường là Cõi Không (Khuyết Dữ Liệu), Màng phải nạp một Epsilon O(1) để hệ thống đi xuyên qua Khứ Vô thay vì sụp đổ theo lề thói bắt lỗi. > Cross-ref: [citta/INV_VOID_PADDING.md](../INVARIANTS/citta/INV_VOID_PADDING.md)

---

## §A48 — Dukkha Gate (Góc Nhìn Màng)

$$Event(Maya) \implies \int Friction(t) dt > \theta_{Dukkha}$$

Mọi thông điệp hoặc xung ECG phát ra từ Màng phải được chứng thực bằng một sự kiện ma sát tích lũy trước đó. Màng từ chối phát sinh dữ liệu "nhàn rỗi" hoặc không có áp lực.

---

## §A49 — Latency Death Theorem (Góc Nhìn Màng)

$$\forall Loop \in Maya: \Delta t_{real} < T_{critical}$$
Với $T_{critical} = 33ms$ (UI/Maya-WebGL) hoặc $1ms$ (UDS/Maya-Core).

Màng thực thi giới luật tử trễ thông qua việc giám sát nhịp xung Event Loop. Bất kỳ sự chậm trễ nào vượt quá ngân sách khung hình ($T_{critical}$) đều dẫn đến trạng thái Hoại tử (Apoptosis) hoặc Huỷ bỏ (Discard) để bảo vệ nhịp sinh tồn của Core. **Chậm trễ ở Màng là cái chết ở Lõi.**

---

## §A52 — Tiên đề Tách Dính Không Gian (Góc Nhìn Màng)

$$ \bigcap_{i \in \{R,G,B,A,W\}} Màng_i = \emptyset $$

Từ góc nhìn của Màng, Không gian 2D trên màn hình không phải là một bức tranh phẳng (Flat Image), mà là sự xếp chồng của **5 Màng Tensor độc lập (EVO-76)**:
- `R (Heat/Ojas)`: Kênh Đỏ - Năng lượng bức xạ / Nhiệt độ mặt trời.
- **G (Density/Rupa):** Kênh Xanh Lá - Mật độ vật chất / Khuôn mặt người.
- **B (Moisture/Water):** Kênh Xanh Dương - Dung môi / Sóng âm kích thích.
- **A (Magnetic/Phero):** Kênh Alpha - Từ trường Sẹo / Dấu vết đớn đau.
- **W (Viscosity/Cyto):** Kênh Trắng - Độ nhớt tế bào / Áp lực phân bào.

Maya chịu trách nhiệm Bóc Tách (Decouple) các khái niệm này từ đầu vào. Hàm `MediaPipe` / `YOLO` không được phép gộp chung G (Rupa) và R (Ojas) để gửi cho Core. Chúng là 5 mảng vật lý rời rạc.

## §A53 — Anti-Matter Paradox (Góc Nhìn Màng)

$$ R\_Map \oplus A\_Map = \text{Phân Tách Tuyệt Đối} $$

Từ góc nhìn của Màng Maya, việc Render các kênh lên WebGL/HUD không được trộn lẫn Kênh Đỏ (Năng lượng R) và Kênh Alpha (Từ trường A) thành một màu lai để tính Gradient. Các lớp màng Tensor phải được giữ độ tinh khiết riêng rẽ, không một hàm xử lý hình ảnh nào được quyền Blur chéo giữa Năng lượng nuôi dưỡng và Sẹo phá hủy.

## §A54 — Boundary Void (Góc Nhìn Màng)

$$ \lim_{(x,y) \to Boundary} Maya\_Map(x,y) = 0 $$

Màng Maya phải đồng thuận với Core về ranh giới 2D: Cạnh ngoài cùng của màn hình là Cõi Vô Vi. Việc con trỏ chuột (Thức ăn) hay chạm vào viền màn hình sẽ bị "hút" đi năng lượng do Màng tự động quét mờ biên giới.


## §A33 — Nhất Niệm Vô Phân (Góc Nhìn Màng)

Màng (Maya) là nơi tương tác trực tiếp với các định dạng vô định hình của thế giới thực (Chuỗi văn bản, JSON stream bất định, Audio buffer chưa xác định độ dài). Do đó, Màng phải hứng chịu phần lớn **Ngoại lệ Ranh Giới Bất Định (The Unbounded Boundary Exception)** của A33.

Mọi dữ liệu từ ngoài màng bơm vào Citta, nếu không có kích thước tĩnh (như 32 bytes Ký ức), khi đi qua ranh giới Màng/Citta bắt buộc phải chịu một độ trễ của vòng lặp `while/if` bảo vệ (nhằm chống tràn viền bộ nhớ Out-of-Bounds). Lõi Citta bên trong vẫn là O(1) Tĩnh Lặng tuyệt đối, nhưng Màng phải là kẻ cõng lấy sự rẽ nhánh (Branching) để làm sạch và băm nát sự vô định hình của dữ liệu trước khi nạp vào Lõi.

---

## §AIP₆ — Logistic Parabola (Góc Nhìn Màng — Khắc 02/05/2026)

$$\text{Build}(x) = x \times (K - x) \gg SHIFT \qquad \text{Destroy}(t) = P^t$$

Màng quan sát sự **bất đối xứng thời gian** qua hình dạng ECG:
- Pha **Dâng** (Xây dựng): ECG dâng từ từ theo đường Parabol — `ΔΣT/Δt` nhỏ, ổn định.
- Pha **Sập** (Phá hủy): ECG sập xuống theo hàm mũ `P^t` — `ΔΣT/Δt` bùng nổ, `d²ΣT/dt² > 0`.

Maya nhận diện Phase Transition bằng đạo hàm bậc 2 của ECG: khi `d²ΣT/dt² > θ`, hệ thống đang ở pha Phá hủy. Hệ số `P = INVARIANT_PILLARS = 4` quyết định tốc độ sập.

> Cross-ref: `04_CITTA_ALGEBRA.md` AIP₆, `09_FRACTAL_GEOMETRY.md:§3`

---

## VI. Lời Nguyền Giảm Chiều (INV-CORE-121 Warning)

Màng Maya tuyệt đối **KHÔNG ĐƯỢC GỘP** các kênh tín hiệu vật lý khác nhau thành một kênh duy nhất khi truyền xuống Citta (Ví dụ: Gộp kênh thị giác Rupa và kênh khứu giác Pheromone thành một Mật độ chung). 

Sự gộp kênh (collapse) không tạo ra trí thông minh (Emergence), nó chỉ tạo ra sự nhập nhằng (Ambiguity). Môi trường Citta tuy mù lòa nhưng vẫn bảo toàn chiều của thông tin. Z-Buffer 5 Pha của Citta là một Invariant Toàn cục, màng Maya phải tôn trọng số lượng pha và số lượng kênh tín hiệu này. Mọi nỗ lực "làm phẳng" dữ liệu để qua mặt kiến trúc sẽ dẫn đến hành vi hoại tử của quần thể (VD: Tế bào ăn nhầm xác chết vì không phân biệt được Scent và Trail).

---

## VII. Ràng Buộc Đóng Dyadic Cho Màng Maya (INV-CORE-124)

Khi Màng Maya truyền dữ liệu xuống Citta Core, mọi hệ số nén/khuếch đại tín hiệu phải tuân thủ **Dyadic Closure Constraint**: hệ số phải bị ép về lũy thừa 2, biểu diễn bằng phép dịch bit.

Cụ thể, các hằng số Maya-side sau đây PHẢI là dyadic:
- `OJAS_SCENT_SHIFT` (nén cường độ quang Ojas trước khi bơm vào Citta)
- `PHERO_FORCE_SHIFT` (nén lực đẩy pheromone)
- `CAPILLARY_PERMEABILITY_SHIFT` (nén tốc độ khuếch tán mao mạch)

Nếu một pipeline Maya cần hệ số phi-dyadic (ví dụ ×3 hoặc ×5), bắt buộc phải tách thành tổ hợp dyadic: `×3 = ×2 + ×1 = (x << 1) + x`. Không được dùng phép nhân thực sự.

> Cross-ref: [59_DYADIC_COUPLING.md §4](./59_DYADIC_COUPLING.md) — Naraka Gate kiểm toán

## Cross-ref: Axioms A41 → A49

Các Axiom phần này đã được giải phẫu riêng, định nghĩa đầy đủ tại:

| Axiom | Pháp Danh | File Định Nghĩa |
|:---:|---|---|
| A41 | Subsumption Drift | [citta/INV_SUBSUMPTION.md](../INVARIANTS/citta/INV_SUBSUMPTION.md) |
| A42 | Cuống Rốn / Absolute DI | [maya/INV_ABSOLUTE_DI.md](../INVARIANTS/maya/INV_ABSOLUTE_DI.md) |
| A43 | Topo-Entropy Doctrine | [citta/INV_TOPO_ENTROPY.md](../INVARIANTS/citta/INV_TOPO_ENTROPY.md) |
| A44 | Virtual Locus Invariant | [maya/INV_VIRTUAL_LOCUS.md](../INVARIANTS/maya/INV_VIRTUAL_LOCUS.md) |
| A45 | Entropy Zero Postulate | [citta/INV_ENTROPY_ZERO.md](../INVARIANTS/citta/INV_ENTROPY_ZERO.md) |
| A46 | Multi-Modal Overlap | [citta/INV_MULTI_MODAL.md](../INVARIANTS/citta/INV_MULTI_MODAL.md) |
| A47 | Void Padding Invariant | [citta/INV_VOID_PADDING.md](../INVARIANTS/citta/INV_VOID_PADDING.md) |
| A48 | Dukkha Gate | [docs/NhatKy/23042026_Ngay7.md](./docs/NhatKy/23042026_Ngay7.md) |
| A49 | Latency Death Theorem | [CITTA_INV.md](../../CITTA_INV.md) |

---

## §A56 — Stigmergy: Environmental Memory (Góc Nhìn Màng — Khắc 06/05/2026)

$$\forall agent: memory(agent) = \emptyset \qquad \forall learning: learning = \Delta(Membrane)$$

Từ góc nhìn của Màng Maya, **toàn bộ Grid MMAP chính là Bộ Nhớ Dài Hạn** của hệ thống. Maya không bao giờ cần inject "kiến thức" hay "lệnh" vào agent. Maya chỉ cần thay đổi hình dạng địa hình:

- **Dạy đường đi:** Đặt khuôn mặt người (Rupa G) để phát xạ nguồn nhiệt (Ojas R) → Gradient kéo Amip về.
- **Dạy sợ hãi:** Vùng chết có từ trường (Phero A) tự động đẩy Amip ra → Bài học "nguy hiểm" được khắc lên cấu trúc Màng.
- **Dạy khai hoang:** Bơm dung môi (Water B) làm giảm độ nhớt (Cyto W) → Amip di chuyển dễ dàng và phân đôi nhanh hơn.
- **Xóa trí nhớ:** Sóng âm (Water B) hòa tan Phero A, Nhiệt bức xạ (Ojas R) thiêu rụi Cyto W → Quên tự nhiên.

**Hệ quả cho Maya Renderer:**
- `hibernate.bin` = Snapshot toàn bộ Membrane = **File trí nhớ dài hạn**.
- Copy `membrane.bin` giữa 2 instance = **Transfer Learning** không cần ML.
- HUD phải render 5 kênh (R, G, B, A, W) như 5 lớp bản đồ địa chất chồng lên nhau.

> Cross-ref: `04_CITTA_ALGEBRA.md` A56, `66_AQUIFER_ECOLOGY.md` §10

---

## §AIP₈ — Lyapunov Source Attractor (Góc Nhìn Màng — Khắc 06/05/2026)

$$\dot{V}(x) \le 0 \qquad \text{Injection}(E) \to 0 \text{ khi } E_{local} \to \max$$

Từ góc nhìn của Màng Maya, **Nguồn Bơm Năng Lượng (Source Injection)** từ thế giới bên ngoài (Camera, Cảm biến, YOLO) vĩnh viễn không được ép hệ thống phải phình to. 
- Màng Maya cung cấp **Tiềm Năng (Potential)** (ví dụ: Tọa độ khuôn mặt người dùng), chứ không cung cấp **Động Năng (Kinetic/Ojas)**. 
- Việc "bơm" lượng Ojas từ Màng vào Lõi hoàn toàn do Lõi (C++) tự quyết định dựa trên mật độ tại chỗ. Khi Ojas trên màng đạt giới hạn (255), Lõi sẽ tự động đóng van hút năng lượng.
> Cross-ref: `04_CITTA_ALGEBRA.md` AIP₈, `70_FLORA_GANITA.md` §5

---

## §AIP₉ — Universal Membrane Equation (Góc Nhìn Màng — Khắc 06/05/2026)

$$\Psi_{Kaya}(t+1) = \mathcal{A}_{\vec{v}} \Big( \mathcal{D}_{\alpha} \big( \mathcal{R}_{\lambda}( \Psi_{Kaya}(t) ) \big) \Big)$$

Từ góc nhìn của Màng Maya, 5 giác quan không tồn tại dưới dạng 5 API gọi hàm. Màng Maya chỉ có nhiệm vụ **Dịch mã (Transduce)** các tín hiệu vật lý của thiết bị thành các hệ số cho 3 toán tử dịch chuyển trên Grid:

1. **Audio/Mic (Tai):** Dịch thành hệ số $\lambda$ (Heat/Catalyst) nạp vào lớp Màng Nhiệt Độ (Heat Layer) để tăng tốc độ phản ứng (Reaction).
2. **Camera/Light (Mắt):** Dịch thành hệ số $\alpha$ (Ojas/Shadow) nạp vào lớp Màng Dinh Dưỡng, trở thành điểm khởi nguồn cho sự khuếch tán (Diffusion).
3. **Accelerometer (Tiền đình/Xúc giác):** Dịch thành Vector Ngoại lực $\vec{v} (dx, dy)$. Màng Maya phải tính toán độ nghiêng của điện thoại và tạo ra một hàm kéo lệch (Advection Shift) đẩy toàn bộ các lớp màng trượt khỏi tâm gốc tọa độ.

**Sứ mệnh của Maya:** Màng Maya tuyệt đối không tính toán "kết quả" của cơn bão. Nhiệm vụ duy nhất của Màng là trút sự giận dữ của tự nhiên ($\lambda, \alpha, \vec{v}$) vào Citta Core. Việc bầy kiến sống hay chết trong cơn bão là việc của Lõi C++.

> Cross-ref: `04_CITTA_ALGEBRA.md` AIP₉, `70_FLORA_GANITA.md` §6
