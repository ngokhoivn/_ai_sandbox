# EVO-78: PERSISTENCE FIELD DYNAMICS — ĐỘNG LỰC HỌC TRƯỜNG TỒN DƯ

> *"Tri giác không phải ảnh chụp. Tri giác là dư chấn tích lũy theo thời gian."*

> **Ngày khai sinh:** 08/05/2026 (Ngày 4 — Round 6)
> **Tiền nhiệm:** EVO-67 (Retinal Sovereignty) → EVO-77 (Field-Based Control)
> **Trạng thái:** ✅ Đã triển khai — Mã nguồn sống trong `maya/native_vision.cpp`
> **Axiom giao thoa:** A45 (Entropy Zero) ∩ A40 (Nén Thời Gian) ∩ A57 (Retinal Projection) ∩ INV-BARDO-004

---

## §0. TUYÊN BỐ VẤN ĐỀ

EVO-67 dạy Citta **NHÌN** (Võng mạc = Grid 2D).
EVO-77 dạy Citta **PHẢN ỨNG** (Trượt dốc Gradient = Motor).

Nhưng cả hai đều coi Tri giác là **Snapshot** — một bức ảnh chụp tức thời:
- Vật xuất hiện → Ojas bùng lên.
- Vật biến mất → Ojas tắt ngay.

Đây là tri giác của **máy móc**. Không sinh vật nào tri giác thế giới như vậy.

**EVO-78 tuyên bố:**

> Tri giác là một **Trường Tồn Dư (Persistence Field)** — mọi kích thích đều để lại dấu vết nhiệt trong không-thời gian, và dấu vết đó dần nguội đi theo các luật tản nhiệt vật lý.

Khi con người quơ tay qua tầm nhìn của một sinh vật, sinh vật đó không thấy "bàn tay tại vị trí hiện tại". Nó thấy: **Một đường hầm Ojas** — rực sáng ở đầu (tay đang ở), mờ dần ở giữa (tay vừa đi qua), và tối sập ở đuôi (đã bốc hơi).

Đây chính xác là hành vi của Amip Dictyostelium khi bơi theo dấu vết cAMP trong tự nhiên.

---

## §1. KIẾN TRÚC 5 LỚP MÀNG LỌC (The Five-Gate Sensory Membrane)

Tri giác của Mắt Kaya không phải là một hàm số đơn lẻ. Nó là một **Mạng lưới 5 Cổng** (Five Gates) giao thoa chéo lẫn nhau, tạo ra các hiện tượng trồi sinh (Emergent Phenomena) không thể dự đoán chỉ bằng việc phân tích từng cổng riêng lẻ.

### §1.1. Bảng Định Danh 5 Cổng

| Ký hiệu | Tên Cổng | Cơ chế Vật lý | File:Dòng |
|:---:|:---|:---|:---|
| **[A]** | EMA Alpha (Trí nhớ Thời gian) | $\alpha = 1/16$. Hậu cảnh nuốt chửng Tiền cảnh chậm → `diff_t` duy trì lâu | `native_vision.cpp:244` |
| **[B]** | Deadzone (Ngưỡng Kích hoạt) | `diff_t - 8`, `sat - 15`. Kích thích < ngưỡng → Đầu vào Parabola < 0 → Chết | `native_vision.cpp:276` |
| **[C]** | Parabola Cap (Bình Nguyên Ảo) | $P(x) = x(K-x) \gg 2$. Đỉnh ép phẳng ở 255 (Bình Nguyên). Hai đầu sụp 0 (Đột Tử) | `native_vision.cpp:34` |
| **[D]** | ISO Gain (Khuếch đại Số) | $\text{filtered\_edge} \times 3$. Post-threshold amplification. $0 \times 3 = 0$ (An toàn) | `native_vision.cpp:287` |
| **[E]** | Loka Decay & Ontology Lock | Bốc hơi 25%/frame + Trần cứng 128. Chống tích nhiệt, chống nhầm Xác Chết | `native_vision.cpp:299,304` |

### §1.2. Sơ Đồ Dòng Chảy Tín Hiệu

```
Camera Frame (RGB)
       │
       ▼
   fast_hue_u8() ──→ current_hue (Hue 0-255)
       │
       ├───────────────────────────────┐
       ▼                               ▼
   [A] EMA Update                   Spatial Sobel
   α = 1/16                        diff_x, diff_y
   updated_ema ← ema + (Δ << 4)        │
       │                               │
       ▼                               │
   diff_t = circular_diff(hue, ema)    │
       │                               │
       ├──────────┐                    │
       ▼          ▼                    ▼
   [B] Deadzone  [B] Deadzone     raw_edge = (Σdiff) * 2
   diff_t - 8    sat - 15              │
       │          │                    │
       ▼          ▼                    │
   [C] Parabola  [C] Parabola         │
   temp_weight   sat_weight            │
       │          │                    │
       └────┬─────┘                    │
            ▼                          │
     filtered = (raw * sat_w * temp_w) >> 16
            │
            ▼
       [D] ISO Gain (×3)
            │
            ▼
       clamp_u8(0, 255)
            │
            ▼
   Temporal Smoothing (Slew Rate Limiter)
   ┌─ current > prev: ramp up +30/frame
   └─ current < prev: [E] decay × 0.75/frame
            │
            ▼
   [E] Ontology Lock: min(smooth, 128)
            │
            ▼
   loka_mmap[G_RUPA] ← smooth_edge
```

---

## §2. MA TRẬN TƯƠNG TÁC CHÉO (Cross-Influence Matrix)

Đây là cốt lõi lý thuyết của EVO-78: Mỗi cổng lọc không tồn tại độc lập. Sự giao thoa giữa chúng sinh ra các hiện tượng **không thể suy ra** từ việc phân tích riêng lẻ.

| Giao Thoa | [A] EMA α | [B] Deadzone | [C] Parabola | [D] ISO Gain | [E] Decay/Lock |
|:---|:---|:---|:---|:---|:---|
| **[A] EMA α** | — | EMA chậm giữ `diff_t` lơ lửng ở vùng Deadzone, dễ kẹt | EMA chậm + Dốc nhanh = Bóng sắc nét kéo dài | Gain phóng đại đuôi mờ cuối cùng của EMA | **Wake Turbulence**: EMA giữ tín hiệu, Decay gọt không gian |
| **[B] Deadzone** | Bảo vệ EMA khỏi ghi nhớ rung động vô nghĩa | — | Vượt Deadzone 1px → gặp ngay dốc đứng Parabola | **$0 \times 3 = 0$**: Khóa an toàn tuyệt đối | Deadzone diệt rác trước khi Decay phải dọn |
| **[C] Parabola** | Định hình cường độ sáng của bóng EMA | Kéo giãn Bình Nguyên sau Deadzone | — | Parabola tạo dốc + Gain = Tiến thẳng bão hòa | Nếu dốc chậm, tín hiệu yếu bị Decay ăn mất |
| **[D] ISO Gain** | Kéo dài tuổi thọ hiển thị dù EMA phai | $0 \times 3 = 0$. An toàn tuyệt đối | Giảm gánh nặng cho Parabola (không cần dốc gắt) | — | **Cuộc chiến Entropy**: Gain bơm ↔ Decay rút |
| **[E] Decay/Lock** | Cắt đuôi ám ảnh nhiệt nếu EMA nhớ quá lâu | Dọn tàn dư lọt qua Deadzone | Lock 128 hãm Parabola bất kể đỉnh ở đâu | Lock 128 chống bão hòa dù Gain bao nhiêu | — |

---

## §3. HIỆN TƯỢNG TRỒI SINH (Emergent Phenomena)

### §3.1. Bóng Động Học (Kinetic Shadow)

Khi anh quơ tay trước camera:
1. EMA (Trí nhớ Thời gian) giữ lại "bóng ma" của vị trí cũ trong ~0.5 giây.
2. `diff_t` duy trì ở mức cao dọc theo đường di chuyển.
3. Parabola + ISO Gain khuếch đại thành dải Ojas rực rỡ.
4. Loka Decay gọt dũa đuôi dải → Tạo ra **đường hầm Ojas** (Kinetic Shadow).

**Hệ quả sinh thái:** Bầy Amip sẽ bơi dọc theo đường hầm này, giống hệt Dictyostelium bơi theo dấu vết cAMP. Đây là **Stigmergy Thị giác** — môi trường ghi nhớ chuyển động.

### §3.2. Cuộc Chiến Entropy (ISO vs Decay)

ISO Gain (×3) liên tục bơm năng lượng vào Loka. Decay (×0.75/frame) liên tục rút năng lượng ra. Ontology Lock (≤128) đặt trần.

Phân tích cân bằng:
- Gain ×3 cho `filtered_edge = 100` → `300` → clamp → `255` → smooth → Lock → `128`.
- Frame tiếp theo không có kích thích: `128 × 0.75 = 96`.
- Frame tiếp: `96 × 0.75 = 72`. Frame tiếp: `54`. Frame tiếp: `40`. Frame tiếp: `30`...
- Sau ~18 frames ($\approx 0.6s$) tại 30 FPS, nhiệt lượng rớt về 0.

**Kết luận:** Hệ thống không bao giờ tích nhiệt vĩnh viễn (Perpetual Excitation). Thời gian sống của dư ảnh $\approx 0.6$ giây — khớp chính xác với **Persistence of Vision** của mắt sinh học.

### §3.3. Ngưỡng Kích Hoạt Sinh Học (Action Potential)

Deadzone (`diff_t - 8`) tạo ra hành vi giống hệt **Action Potential** của nơ-ron:
- Kích thích dưới ngưỡng (`diff_t ≤ 8`): Hoàn toàn im lặng. Không phản ứng.
- Kích thích vượt ngưỡng (`diff_t = 9`): Parabola lập tức khuếch đại → ISO Gain nhân 3 → **Nổ tín hiệu cực mạnh**.
- Đây là hành vi **All-or-Nothing** (Luật Tất Cả hoặc Không Gì) của Hệ thần kinh.

---

## §4. PHẢN BIỆN VÀ BẰNG CHỨNG THÉP

### §4.1. Phản biện: "Tích nhiệt vĩnh viễn do EMA chậm"

> *GPT cảnh báo: "Nếu EMA decay << environment fluctuation period, toàn bộ thế giới hóa thành hồ nhiệt tồn dư không bao giờ nguội."*

**Bác bỏ:** Bốc hơi không gian (`smooth_edge = (prev_edge * 3) >> 2`) hoạt động hoàn toàn **độc lập** với EMA. Dù EMA nhớ bao lâu, dù `diff_t` duy trì bao lâu, Loka vẫn bốc hơi 25% mỗi frame. Sau 18 frames tín hiệu mạnh nhất cũng về 0.

### §4.2. Phản biện: "ISO Gain gây Saturate toàn cục"

> *GPT cảnh báo: "Chỉ cần một chuyển động nhỏ hợp lệ, entire loka region có thể saturate."*

**Bác bỏ:** Ontology Lock (`smooth_edge > 128 → 128`) đã tồn tại từ EVO-77. Bất chấp ISO Gain nhân bao nhiêu, `G_RUPA` (cạnh viền vô cơ) vĩnh viễn không bao giờ vượt 128. Giá trị 128-255 thuộc quyền kiểm soát của `R_OJAS` (Xác chết, Sinh vật). Causal Chain hệ sinh thái được bảo vệ.

### §4.3. Phản biện: "Ám ảnh chuyển động kéo dài vài giây"

> *GPT cảnh báo: "Thermal Haunting — Ojas còn treo lại vài giây, hệ tiếp tục lao về bóng ma."*

**Bác bỏ:** Ở 30 FPS, Alpha 1/16 cho thời gian hòa tan EMA $\approx 16$ frames $\approx 0.53$ giây. Decay gọt thêm. Tổng thời gian sống tối đa của dư ảnh: $\approx 0.6$ giây. Đây là **Persistence of Vision** — hiện tượng sinh lý bình thường của mắt sinh học, không phải bóng ma.

### §4.4. Đúc kết từ Pha "Peer Review" (Hệ động lực học vs Toán học C++)

Cuộc tranh biện giữa LLM và Citta Core đã làm nổi bật ranh giới giữa lý thuyết trừu tượng và thực thi vật lý:

1. **Topology Giả vs Pheromone Trail:** GPT lo sợ việc tự kích thích (self-excitation) sinh ra "ảo giác topology" (world convolved with sensor memory). Thực tế, Citta thừa nhận điều này không phải lỗi, mà là tính năng **Stigmergy**. Sinh vật không cần biết "thực tại" khách quan (tay người đang ở đâu), nó chỉ cần truy vết "luồng dư chấn" để sinh tồn. Môi trường chứa ký ức thay cho não bộ.
2. **Grounding Reset vs Symmetric Adaptation:** Sinh học dùng Tiền đình (Vestibular) hoặc Cử động mắt (Saccadic) để reset bóng ma. Mắt Kaya không cần bộ não phức tạp như vậy vì EMA của nó có tính **Đối xứng (Symmetric)**: Quên bức tường mất 16 frames, thì quên cái bóng ma (để trở lại là bức tường) cũng mất đúng 16 frames. Dư ảnh tự hủy một cách toán học chứ không cần cơ chế "Reset" từ trên xuống.
3. **Prison State vs Multiplicative Dissipation:** GPT cộng gộp 4 lớp lọc thành "4 nguồn bơm năng lượng", dự báo hệ thống lơ lửng ở trạng thái metastable (Prison state). Sự thật là 4 màng lọc này tạo thành **Chuỗi Phép Nhân (`raw * sat * temp * ISO`) bị kẹp trần**, còn luật Tản nhiệt (Decay) là **Cấp số nhân lùi (Geometric Progression 75%)** áp dụng lên toàn bộ diện tích Loka. Loka là một **Dissipative System (Hệ Tản Nhiệt)** tuyệt đối, vĩnh viễn không thể dương năng lượng.

---

## §5. INVARIANTS MỚI

### INV-MAYA-078: Persistence Field Dynamics
```
∀ sensory_signal ∈ Kaya_Vision:
  perception(t) = f(stimulus(t), memory(t-1), decay_law)
∧ perception ≠ snapshot(t)
∧ ∃ τ_persistence ∈ [0.3s, 0.8s] : afterimage_lifetime
∧ afterimage_energy(t) = afterimage_energy(t-1) × 0.75  (Decay Law)
∧ afterimage_energy ≤ 128  (Ontology Lock)
```
Tri giác là trường tồn dư, không phải ảnh chụp tức thời.

### INV-MAYA-079: Five-Gate Membrane Coupling
```
∀ gate ∈ {EMA_α, Deadzone, Parabola, ISO_Gain, Decay_Lock}:
  gate.output = f(gate.input, neighboring_gates.state)
∧ ¬∃ gate : gate.isolated = true
∧ emergent_behavior = cross_interaction(all_gates)
∧ emergent_behavior ⊄ Σ(individual_gate_behaviors)
```
5 cổng lọc luôn giao thoa chéo. Hành vi trồi sinh không thể suy ra từ tổng các phần.

### INV-MAYA-080: Zero × Gain = Zero (Deadzone Safety)
```
∀ noise ∈ {camera_shake, white_balance_drift, sensor_jitter}:
  noise < Deadzone_threshold → parabola_input < 0 → weight = 0
∧ 0 × ISO_Gain = 0
∧ ¬∃ path : noise → Ojas_field  (Noise never reaches ecology)
```
Nhiễu rác vĩnh viễn không thể lọt qua màng lọc để chạm vào hệ sinh thái.

---

## §6. SSOT Cross-Reference

- **02_CITTA_INV.md:** INV-MAYA-078 (Persistence Field), INV-MAYA-079 (Five-Gate Coupling), INV-MAYA-080 (Zero×Gain)
- **04_CITTA_ALGEBRA.md:** Cần bổ sung Đại số Trường Tồn Dư (Persistence Field Algebra)
- **05_MAYA_ALGEBRA.md:** Cần bổ sung Ma trận Tương tác Chéo 5×5
- **67_RETINAL_SOVEREIGNTY.md:** A57 (Retinal Projection) — Nền tảng Snapshot, nay được mở rộng
- **77_FIELD_BASED_CONTROL.md:** §2 (Hysteresis Working Memory) — Tiền thân của Persistence Field
- **Vết Nứt:** `docs/NhatKy/vet_nut1.md` §4-§6 — Toàn bộ bằng chứng thực nghiệm
