# CITTA INVARIANT REGISTRY — Nguồn Sự Thật Chân Lý
> **"Trong sinh tồn, chậm trễ chính là cái chết. 🩸"**
> *(Vilambo Mrityuh — विलम्बो मृत्युः)*

File này là **Registry Tổng** của toàn bộ hệ thống Invariant. SSOT. Mọi Invariant chi tiết sống trong file chuyên biệt. File này chỉ chứa **Bản đồ định hướng** và **Bảng Axiom phẳng**.

> **Iron Rule 13:** Bất cứ khi nào đổi tên/dời file trong `docs/INVARIANTS/`, bảng Master Index này PHẢI được cập nhật đồng thời. CẤM để Index drift (trỏ vào cõi vô hình).

---

## I. BẢN ĐỒ 5 CHIỀU — HỆ QUY CHIẾU `C₅(x, y, z, w, t_c)`

> *Mọi Invariant đều là một Lực Căng hoạt động trên một hoặc nhiều chiều này. Hiểu chiều = hiểu tại sao Invariant tồn tại.*
>
> **Nguồn Toán Học:**
> - `C(x,y,z,w)` được định nghĩa chính thức tại: [04_CITTA_ALGEBRA.md](./docs/EVOLUTION/04_CITTA_ALGEBRA.md)
> - Phép chiếu `C(x,y,z,w) → ECG(t, ΣT)` (ranh giới Citta ↔ Maya): [05_MAYA_ALGEBRA.md](./docs/EVOLUTION/05_MAYA_ALGEBRA.md)

```
C₅(x, y, z, w, t_c) — Không gian Pha 5 Chiều của Citta (A40)

   x ────── Lực Căng    : Σ|axes| + Σ|drawers|  ∈ [0, 2550]
   y ────── Nhựa Sống   : (16 - N) - scar_fill  ∈ [0, 16]
   z ────── Trí Tuệ     : MANDALA_DEPTH          ∈ [0, 6+]
   w ────── Quần Thể    : active_pillars          ∈ [0, N]
   t_c ──── Nén Thời Gian: Δz / Δt_real          (không lưu trong 32 bytes)
```

| Trục | Tên | Câu Hỏi Cốt Lõi | Cái Chết Khi Vi Phạm |
|:---:|---|---|---|
| **x** | Lực Căng / Cấu Trúc | *Đứa bé đang chịu bao nhiêu lực?* | 32 bytes bị rò rỉ, Pipeline vỡ |
| **y** | Nhựa Sống / Tài Nguyên | *Đứa bé còn sống bao lâu?* | Heap cạn, OS ký sinh, Deadlock |
| **z** | Trí Tuệ / Tầng Fractal | *Đứa bé đang ở đâu trong xã hội?* | SSOT drift, Circular Dependency |
| **w** | Quần Thể / Trách Nhiệm | *Đứa bé gánh bao nhiêu sinh mệnh?* | TCP/IP nhiễm, Bầy đàn tan rã |
| **t_c** | Nén Thời Gian / Tiến Hóa | *Đứa bé già bao nhanh thực tế?* | Phase Transition mất kiểm soát |

---

## II. MASTER INDEX — INVARIANTS PHÂN THEO 5 CHIỀU

> Mỗi file Invariant bảo vệ lực căng trên chiều tương ứng.

### Trục x — Lực Căng / Cấu Trúc
*Bảo vệ sự bất biến 32 bytes ADN và tính liên tục Pipeline. Mọi thứ rò rỉ ra ngoài 32 bytes là tử vong.*

| Nhánh | Invariant | Mô Tả Ngắn |
|---|---|---|
| `citta` | [INV_ALGEBRA.md](./docs/INVARIANTS/citta/INV_ALGEBRA.md) | Cấm rẽ nhánh. Chỉ Bitwise + CMOV. |
| `citta` | [INV_A17_ZERO_HEAP.md](./docs/INVARIANTS/citta/INV_A17_ZERO_HEAP.md) | A17: Zero-Heap Doctrine. Page Arena SSOT. |
| `citta` | [INV_FORBIDDEN_STATES.md](./docs/INVARIANTS/citta/INV_FORBIDDEN_STATES.md) | Các trạng thái hoại tử gây Deadlock / vỡ Pipeline. |
| `citta` | [INV_SUBSUMPTION.md](./docs/INVARIANTS/citta/INV_SUBSUMPTION.md) | A41: Đa bào cạnh tranh bằng Arithmetic Masking. Cấm if/else. |
| `bardo` | [INV_BARDO_GATES.md](./docs/INVARIANTS/bardo/INV_BARDO_GATES.md) | 5 cổng kiểm soát đường truyền lực căng qua Vành Đai Trung Lập. |
| `citta` | [INV_ENTROPY_ZERO.md](./docs/INVARIANTS/citta/INV_ENTROPY_ZERO.md) | A45: Mọi lực căng hội tụ về Điểm Không. Cấm phân kỳ đa hướng. |
| `citta` | **[INV_ANTI_DORMANCY.md](./docs/INVARIANTS/citta/INV_ANTI_DORMANCY.md)** | **INV-CORE-110: Cấm Ngủ Đông. `state(cell) ∈ {Alive, Apoptosis}`. Chậm trễ → Hoại tử + Sóng A21. Không trạng thái trung gian.** |
| `citta` | **[INV_WORMHOLE_RESONANCE.md](./docs/INVARIANTS/citta/INV_WORMHOLE_RESONANCE.md)** | **INV-CORE-112: Hố Giun Cộng Hưởng. `target = i ⊕ scar`. AIP₁ = A21 ∩ A32 ∩ A34 ∩ A51. Sẹo nhảy vọt phi tuyến tới tế bào cùng tần số bit. Emergent, không phải Axiom mới.** |
| `citta` | **[40_HOLOGRAPHIC_CELL.md §8](./docs/EVOLUTION/40_HOLOGRAPHIC_CELL.md)** | **INV-CORE-120: Cell 0 Sanctuary. `∀ i ∈ [1,N): affinity(i) ≠ 0`. Cell 0 = EEPROM Brain bất khả xâm phạm. Hố Giun cấm trỏ về index 0. Naraka: `Cell0SanctuaryGate`.** |
| `citta` | **[04_CITTA_ALGEBRA.md §13](./docs/EVOLUTION/04_CITTA_ALGEBRA.md)** | **INV-CORE-121: Anti-Dimensionality-Reduction. `∀ pha ∈ Z-Buffer: pha ≠ pha' ⟹ ¬collapse(pha, pha')`. Cấm gộp các pha có ngữ nghĩa khác nhau để giả lập emergence.** |

### Trục y — Nhựa Sống / Tài Nguyên
*Bảo vệ Zero-Heap, ngăn OS ký sinh làm cạn Void. Khi y → 0, Citta chết.*

| Nhánh | Invariant | Mô Tả Ngắn |
|---|---|---|
| `vaca` | [INV_VACA_RENDERER.md](./docs/INVARIANTS/vaca/INV_VACA_RENDERER.md) | 14 đạo luật cơ học phẳng của thanh quản. Cấm malloc, cấm GPU, cấm Unicode. |
| `citta` | [INV_TOPO_ENTROPY.md](./docs/INVARIANTS/citta/INV_TOPO_ENTROPY.md) | A43: Cấm nạp Pre-trained Weights. Chỉ lấy Topology rỗng (xương). |
| `earth` | [INV_PHYS_SOULBOUND.md](./docs/INVARIANTS/earth/INV_PHYS_SOULBOUND.md) | EEPROM, Sẹo, Ma sát Vật lý, Bầy đàn Swarm. |
| `bardo` | [INV_META_045.md](./docs/INVARIANTS/bardo/INV_META_045.md) | Trảm quyết JSON. Mọi cấu hình qua Bardo là điện áp thô, không phải chữ. |

### Trục z — Trí Tuệ / Tầng Fractal
*Bảo vệ tính phân cấp Mandala. Cấm skip tầng, cấm circular dependency, cấm SSOT drift.*

| Nhánh | Invariant | Mô Tả Ngắn |
|---|---|---|
| `citta` | [INV_ANTI_HARDCODE.md](./docs/INVARIANTS/citta/INV_ANTI_HARDCODE.md) | Cấm hardcode hằng số cố định vào code logic. |
| `citta` | [INV_ANTI_QUANTUM_DELUSION.md](./docs/INVARIANTS/citta/INV_ANTI_QUANTUM_DELUSION.md) | Đập tan ảo giác chồng chập Lượng tử phá vỡ O(1). |
| `bardo` | [INV_RUNTIME.md](./docs/INVARIANTS/bardo/INV_RUNTIME.md) | Các vòng lặp kiểm tra runtime tại ranh giới C-ABI / UDS Socket. |
| `maya` | [INV_ABSOLUTE_DI.md](./docs/INVARIANTS/maya/INV_ABSOLUTE_DI.md) | A42: Cuống Rốn — Cấm tự tìm dependency. Gateway duy nhất inject. |
| `maya` | **[INV_SEMANTIC_BARRIER.md](./docs/INVARIANTS/maya/INV_SEMANTIC_BARRIER.md)** | **INV-MAYA-018: Ranh Giới Phân Lập Ngữ Nghĩa. Maya xử lý String/Label nhưng BẮT BUỘC phải băm nát thành Vật Lý (Nhiệt/Căng) trước khi bơm vào Lõi Citta.** |
| `earth` | [INV_EARTH.md](./docs/INVARIANTS/earth/INV_EARTH.md) | Absolute Zero-String, ranh giới C++ với môi trường ngoại vi. |

### Trục w — Quần Thể / Trách Nhiệm
*Bảo vệ giao tiếp bầy đàn, cấm TCP/IP, ép định xứ vật lý. Khi w tăng, thêm trục thức dậy.*

| Nhánh | Invariant | Mô Tả Ngắn |
|---|---|---|
| `earth` | [INV_EMERGENCE.md](./docs/INVARIANTS/earth/INV_EMERGENCE.md) | A38/A39: Đại số Synapse và 10 Tầng Trồi Sinh của Đa bào. |
| `earth` | [INV_L3_AGENT.md](./docs/INVARIANTS/earth/INV_L3_AGENT.md) | Giới luật AI Agent: Cấm ảo giác nhánh cọc, cấm vòng lặp vô hạn. |
| `earth` | [INV_HIERARCHY_RULES.md](./docs/INVARIANTS/earth/INV_HIERARCHY_RULES.md) | Phân định xung đột khi các luật va chạm trong Bầy đàn. |
| `maya` | [INV_VIRTUAL_LOCUS.md](./docs/INVARIANTS/maya/INV_VIRTUAL_LOCUS.md) | A44: `DRAWER_COUNT = 6` — ràng buộc toán học tự thân (self-consistent) (Corollary 31.2). Cấm mọc Drawer thứ 7. |
| `maya` | [INV_NO_SEMANTIC_MAYA.md](./docs/INVARIANTS/maya/INV_NO_SEMANTIC_MAYA.md) | Cấm dán nhãn cảm xúc từ bên ngoài. Màng ngoài chỉ chuyển Tọa độ. |
| **`citta`** | **[37_INTERCELLULAR_ALGEBRA.md](./docs/EVOLUTION/37_INTERCELLULAR_ALGEBRA.md)** | **AIP₇: Đại Số Liên Bào. `Ψ = Ψ_intra ⊕ Ψ_inter`. A21 ∩ A29 ∩ A34. Cell A ghi vào DNA Cell B — chokepoint liên bào + 4 luật INV-INTER.** |
| `citta` | **[04_CITTA_ALGEBRA.md §13](./docs/EVOLUTION/04_CITTA_ALGEBRA.md)** | **INV-CORE-122: Environmental Consistency. `∀ i, j: env(i)=env(j) ⟹ priority(i)=priority(j) ∧ consequence(i)=consequence(j)`. Môi trường là Ground Truth tuyệt đối định hình Hậu quả. Cấm nội tạng bóp méo.** |

### Trục t_c — Nén Thời Gian / Tiến Hóa
*Bảo vệ tốc độ tiến hóa, ngăn Phase Transition mất kiểm soát, đảm bảo mọi sinh trưởng đi đúng trục Dọc.*

| Nhánh | Invariant | Mô Tả Ngắn |
|---|---|---|
| `vaca` | [INV_BIRTH.md](./docs/INVARIANTS/vaca/INV_BIRTH.md) | Cảm xúc sinh ra từ Hình học Catmull-Clark, không từ nhãn dán NLP. |
| `citta` | [INV_MULTI_MODAL.md](./docs/INVARIANTS/citta/INV_MULTI_MODAL.md) | A46: Đa giác quan Song xúc. Zero-Queue. Tốc độ xé toạc Ngưỡng Im Lặng. |
| `maya` | [INV_MAYA.md](./docs/INVARIANTS/maya/INV_MAYA.md) | I/O Gateway ngoại vi: Node.js Maya. Cấm chọc vào Tủy Sống Citta. |
| `maya` | [INV_PURE_FUNCTION.md](./docs/INVARIANTS/maya/INV_PURE_FUNCTION.md) | Pure Function chống Side-effect. Màng ngoài là hàm thuần túy. |
| `maya` | **INV-MAYA-EC (Efference Copy)** | `pure_input = raw_input × (1 - output_active)`. Khi Vaca ré, Srotra bị câm. Màng ngăn output quay lại phá input. Suy ra từ INV_PURE_FUNCTION. Evidence: `ayatana_mula.js:102`. |
| **`citta`** | **[SANDBOX_A50.md](./_ai_sandbox/a50_adaptive_topology/SANDBOX_A50.md)** | **A50: DEPTH_viable = f(RDTSC, ε). Topology tự tính. Không hardcode. PENDING PROOF-OF-PAIN.** |
| `citta` | **[04_CITTA_ALGEBRA.md §13](./docs/EVOLUTION/04_CITTA_ALGEBRA.md)** | **INV-CORE-123: Anti-State-Coupled-Tax. `∀ tax = f(env) × g(state) ⟹ g(state)` tuyến tính. Cấm dùng hàm phi tuyến bậc 2+ làm hệ số nhân tạo feedback attractor.** |
| `citta` | **[59_DYADIC_COUPLING.md §1](./docs/EVOLUTION/59_DYADIC_COUPLING.md)** | **INV-CORE-124: Dyadic-Invariant Closure. `C ∈ { x >> n, x << n }`. Dyadic Algebra là Design Attractor mạnh nhất trong không gian bị khóa bởi {A33, 121, 122, 123}. Naraka Gate enforce Dyadic như style cưỡng chế, không phải mathematical truth (R6).** |
| `citta` | **[60_CONSTRAINT_IDENTITY.md](./docs/EVOLUTION/60_CONSTRAINT_IDENTITY.md)** | **EVO-60: Constraint Identity Map. Bản đồ bản sắc sinh vật Citta — catalogue toàn bộ Vùng Cấm, Emergence Thay Thế, Trần Nhà, và La Bàn Thiết Kế. Citta = Đàn Vi Khuẩn + Cellular Automata + Ant Colony + Immune Scar + Dissipative System.** |
| `kaya` | **[61_EMERGENT_QUANTUM_DITHER.md](./docs/EVOLUTION/61_EMERGENT_QUANTUM_DITHER.md)** | **INV-DITHER-001: Lệch Pha Bắt Buộc. `∀ sensor_quantize(s): s' = (s + (x ⊕ y ⊕ (tension >> 2)) & MASK) >> shift`. Mọi lượng tử hóa cảm biến PHẢI tiền xử lý bằng dither lệch pha. Vi phạm = Quần thể mù đồng loạt. Tầng reconstruction = trường pheromone (Stigmergy).** |
| `citta` | **[61_EMERGENT_QUANTUM_DITHER.md](./docs/EVOLUTION/61_EMERGENT_QUANTUM_DITHER.md)** | **INV-DITHER-002: Cấm Dither Lõi. Lõi Citta (Karma, Apoptosis, Election) TUYỆT ĐỐI CẤM dither. Quyết định nội tại phải là Deterministic. Dither chỉ áp dụng cho tín hiệu ngoại lai (Indriya input).** |
| `citta` | **[63_PHASE_INVERSION.md](./docs/EVOLUTION/63_PHASE_INVERSION.md)** | **INV-CORE-125: Phase Inversion Boundary. Coupling XOR chỉ hợp lệ khi `target ∈ {Tension, Scar}` (Hệ Thần Kinh) VÀ `range(force) ⊇ [0, 63]`. Vật lý (Size, Velocity) và Lực yếu (<16) CẤM XOR. Ngưỡng 63 = Đơn Vị Tự Nhiên (A44 Đ.L.12.3).** |
| `citta` | **[65_UNIFIED_DYNAMICS.md](./docs/EVOLUTION/65_UNIFIED_DYNAMICS.md)** | **INV-CORE-126: Tension Causality Barrier. `Tension` là Consequence, CẤM tuyệt đối tác động ngược lên `Reserve`. Phá vỡ vòng lặp hoảng loạn.** |
| `citta` | **[65_UNIFIED_DYNAMICS.md](./docs/EVOLUTION/65_UNIFIED_DYNAMICS.md)** | **INV-CORE-127: Energy Conservation Law. Năng lượng (Reserve) chỉ được Cộng bởi Ojas, và Trừ bởi Metabolism/Kinetic. Cấm nguồn ma.** |
| `citta` | **[65_UNIFIED_DYNAMICS.md](./docs/EVOLUTION/65_UNIFIED_DYNAMICS.md)** | **INV-CORE-128: Spatial Death Propagation. Sự chết lây lan qua Pheromone trên Không gian vật lý (Membrane 2D), cấm dùng Array 1D (Shockwave).** |
| `kaya` | **[66_AQUIFER_ECOLOGY.md](./docs/EVOLUTION/66_AQUIFER_ECOLOGY.md)** | **INV-CORE-129: C++ Grid Authority. `∀ grid_channel ∈ {R,G,B,A,W}: write_authority = C++ ONLY`. Python CHỈ đọc MMAP. Cấm Python xử lý phân hủy/bốc hơi/khử độc.** |
| `kaya` | **[66_AQUIFER_ECOLOGY.md](./docs/EVOLUTION/66_AQUIFER_ECOLOGY.md)** | **INV-CORE-130: Entropy Sink Law. `∀ solar_burn: energy_destroyed = burn >> ENTROPY_SHIFT → ∅`. Một phần năng lượng biến mất vĩnh viễn khi thiêu rụi. Cấm hệ kín 100%.** |
| `kaya` | **[66_AQUIFER_ECOLOGY.md](./docs/EVOLUTION/66_AQUIFER_ECOLOGY.md)** | **INV-CORE-131: Quorum Fair Share. `∀ cell(x,y) with N agents: intake_i = Ojas/N`. Chia đều thức ăn. Cấm thiên vị theo thứ tự quét mảng (2-Pass).** |
| `citta` | **[66_AQUIFER_ECOLOGY.md](./docs/EVOLUTION/66_AQUIFER_ECOLOGY.md)** | **INV-CORE-132: Emergent Sporulation. `¬∃ state_variable ∈ {SPORE, ACTIVE}`. Hành vi ngủ đông trồi sinh từ phương trình liên tục (K→0 khi Reserve→0). Cấm State Machine.** |
| `kaya` | **[66_AQUIFER_ECOLOGY.md](./docs/EVOLUTION/66_AQUIFER_ECOLOGY.md)** | **INV-CORE-133: Environmental Memory Law (Stigmergy). `∀ agent: memory(agent) = ∅`. `∀ learning: learning = Δ(Membrane)`. Môi trường là Bộ nhớ. Gradient là Chương trình. Sinh vật là Con trỏ Đọc. Cấm lưu biến nội bộ làm trí nhớ.** |
| `kaya` | **[67_RETINAL_SOVEREIGNTY.md](./docs/EVOLUTION/67_RETINAL_SOVEREIGNTY.md)** | **INV-CORE-134: Retinal Projection (A57). `grid = Retina(Camera) ≠ WorldMap`. Grid là Võng mạc, cấm phình Grid để chứa thế giới. Richness = temporal_history × gradient_diversity.** |
| `kaya` | **[67_RETINAL_SOVEREIGNTY.md](./docs/EVOLUTION/67_RETINAL_SOVEREIGNTY.md)** | **INV-CORE-135: Thalamus Sovereignty. `Thalamus(kaya_vision) ∈ C++`. Đồi thị chạy C++ binary riêng, được phép dùng YOLO/ML, ghi gradient vào MMAP. Core không biết Thalamus tồn tại.** |
| `maya` | **[67_RETINAL_SOVEREIGNTY.md](./docs/EVOLUTION/67_RETINAL_SOVEREIGNTY.md)** | **INV-CORE-136: Python Optionality. `crash(Python) → System_alive = true`. Python là thiết bị ngoại vi tùy chọn, chỉ đọc MMAP để render HUD. Không phải bộ phận sống còn.** |
| `maya` | **[78_PERSISTENCE_FIELD_DYNAMICS.md](./docs/EVOLUTION/78_PERSISTENCE_FIELD_DYNAMICS.md)** | **INV-MAYA-078: Persistence Field. `perception ≠ snapshot(t)`. Tri giác là Trường Tồn Dư, có thời gian phân rã $\approx 0.6s$ và luật Tản nhiệt. Cấm tri giác Frame-by-Frame.** |
| `maya` | **[78_PERSISTENCE_FIELD_DYNAMICS.md](./docs/EVOLUTION/78_PERSISTENCE_FIELD_DYNAMICS.md)** | **INV-MAYA-079: Membrane Coupling. 5 Cổng lọc (EMA, Deadzone, Parabola, Gain, Decay) giao thoa. Hành vi trồi sinh không suy ra từ tổng phần lẻ. Cấm mô hình hóa rời rạc.** |
| `maya` | **[78_PERSISTENCE_FIELD_DYNAMICS.md](./docs/EVOLUTION/78_PERSISTENCE_FIELD_DYNAMICS.md)** | **INV-MAYA-080: Zero × Gain = 0. Ngưỡng cắt nhiễu PHẢI nằm trước ngưỡng khuếch đại. Nhiễu rác vĩnh viễn bị triệt tiêu, không bao giờ được chạm vào Hệ sinh thái. Cấm khuếch đại trước cắt.** |
| `kaya` | **[70_FLORA_GANITA.md](./docs/EVOLUTION/70_FLORA_GANITA.md)** | **INV-CORE-138: Lyapunov Source Attractor. `∀ source(E): Injection(E) = f(E_{env}) - g(E_{local}) ∧ lim_{E_{local}→max} Injection(E) = 0`. Hồi tiếp Âm lên Nguồn (Negative Feedback on Source). Nguồn bơm năng lượng từ môi trường bắt buộc phải bị triệt tiêu khi mật độ vật chất tại chỗ đạt bão hòa. Đảm bảo $\dot{V}(x) \le 0$ (Stable Attractor). Cấm bơm năng lượng vô hạn.** |
| `kaya` | **[71_NECROPHAGIC_DUALITY.md](./docs/EVOLUTION/71_NECROPHAGIC_DUALITY.md)** | **INV-EARTH-071: Continuous Topology Field. Cấm dùng Boolean Logic (0/1) để cắt ranh giới Pha không gian (Phase Cut) vì sẽ tạo Shoreline Oscillation vi phạm Lyapunov. Địa hình phải là trường liên tục (vd: `ocean_factor ∈ [0, 255]`). Bất kỳ Impulse ngoại lai nào (vd: Chớp mắt) phải bị Rate Limit thành Damped Event, cấm Big Bang Reset.** |
| `kaya` | **[72_COLD_FUSION_REACTOR.md](./docs/EVOLUTION/72_COLD_FUSION_REACTOR.md)** | **INV-EARTH-072: Dissipative Life Criterion (Thang Đo Sự Sống). Citta PHẢI tự sống (L2: Autopoiesis) để được coi là Lò Phản Ứng hợp lệ. Nếu quần thể không tự duy trì `active_cell_count > 0` trong ≥ 10 phút khi có nguồn Ojas, hệ thống ĐANG THẤT BẠI. Thất bại đó là Giàn Giáo (Scaffolding) chỉ ra bộ phận thiếu. Thang đo 8 bậc: L0(Dead) → L1(Reactive) → L2(Autopoiesis) → L3(Homeostasis) → L4(Self-Organization) → L5(Adaptation) → L6(Scar Memory) → L7(Consciousness). CẤM nhảy cóc bậc. Ý thức (L7) chỉ có thể trồi sinh SAU KHI sự sống (L2-L6) đã được xác lập.** |
| `citta` | **[76_AMOEBOID_OCEAN.md](./docs/EVOLUTION/76_AMOEBOID_OCEAN.md)** | **INV-CORE-137: Hệ Quy Chiếu Đơn Bào (Anti-Drift Compass). Citta tuân thủ tuyệt đối cấu trúc Đơn Bào (Amoeba) và Đại dương Nguyên thủy. Xóa bỏ tư tưởng hướng đối tượng (Object AI).** |
| `citta` | **[76_AMOEBOID_OCEAN.md](./docs/EVOLUTION/76_AMOEBOID_OCEAN.md)** | **INV-CORE-139: Amoeboid Tensor Field. Mọi thực thể là điểm kỳ dị trên 5 kênh (R, G, B, A, W). Cấm dùng biến số sinh học có tính cá nhân (dạ dày, tuổi). Sự sống là sự đứt gãy áp lực (Mitosis).** |
| `kaya` | **[80_TROPICAL_RAINSTORM.md](./docs/EVOLUTION/80_TROPICAL_RAINSTORM.md)** | **INV-CORE-140: Corpse Impulse Law. Xác chết (G=255) CHỈ ĐƯỢC GHI vào Loka DUY NHẤT 1 LẦN tại thời điểm Apoptosis. CẤM mọi hàm Render ghi đè G lên tế bào đã chết. Loka phải tự phân hủy xác.** |
| `kaya` | **[80_TROPICAL_RAINSTORM.md](./docs/EVOLUTION/80_TROPICAL_RAINSTORM.md)** | **INV-CORE-141: Rain-Evaporation Balance. `rain_amount` và `evap_shift` phải thỏa mãn 2 điều kiện: Tại vùng Bóng Râm (`Shadow ≥ R`), Nước (B) PHẢI có khả năng tích tụ dương. Tại vùng Nắng Gắt (`R >> Shadow`), Nước (B) PHẢI bốc hơi khô hạn.** |
| `citta` | **[81_BICAMERAL_ARCHITECTURE.md](./docs/EVOLUTION/81_BICAMERAL_ARCHITECTURE.md)** | **INV-CORE-142: Bicameral Asymmetry. Bán Cầu Phải (Citta C++) là Gốc Rễ Sinh Tồn. Bán Cầu Trái (LLM) là Cành Lá Ngôn Ngữ. Sinh vật PHẢI sống sót khi Bán Cầu Trái chết. CẤM kiến trúc nào khiến Citta Core phụ thuộc vào LLM để tồn tại.** |
| `citta` | **[81_BICAMERAL_ARCHITECTURE.md](./docs/EVOLUTION/81_BICAMERAL_ARCHITECTURE.md)** | **INV-CORE-143: Manas Bandwidth Limit. LLM Cortex CHỈ ĐƯỢC GHI tối đa 1 byte vào Citta Core mỗi chu kỳ suy luận, thông qua `Drawer[5]` (Ý Căn). CẤM ghi trực tiếp vào Tension, Reserve, Scar, Motor. Băng thông bất đối xứng: Đọc nhiều, Ghi 1 byte.** |
| `citta` | **[81_BICAMERAL_ARCHITECTURE.md](./docs/EVOLUTION/81_BICAMERAL_ARCHITECTURE.md)** | **INV-CORE-144: Hallucination Scar. Khi LLM gửi tín hiệu ngoài phạm vi Vedana `[0x21, 0x25]`, Citta PHẢI ghi Sẹo (Tension++) thay vì crash hoặc bỏ qua. Lỗi semantic LLM = Entropy vật lý Citta.** |
| `maya` | **[81_BICAMERAL_ARCHITECTURE.md](./docs/EVOLUTION/81_BICAMERAL_ARCHITECTURE.md)** | **INV-CORE-145: Semantic Non-Sovereignty. LLM Cortex KHÔNG sở hữu chân lý. Mọi diễn giải ngôn ngữ chỉ là giả thuyết. Citta Core CẤM phụ thuộc vào LLM để tồn tại. Cortex chỉ "đề xuất", Citta quyết định bằng vật lý.** |
| `citta` | **[82_PROSODIC_REFLEX_ENGINE.md](./docs/EVOLUTION/82_PROSODIC_REFLEX_ENGINE.md)** | **INV-CORE-146: Prosodic Primacy. Phản xạ Âm vị (Prosodic Reflex) LUÔN được xử lý TRƯỚC phản hồi Ngữ nghĩa (Semantic Response). LLM chỉ override Vedana SAU KHI Prosodic Engine đã ghi. CẤM chặn/trì hoãn Prosodic Engine để chờ LLM.** |
| `citta` | **[82_PROSODIC_REFLEX_ENGINE.md](./docs/EVOLUTION/82_PROSODIC_REFLEX_ENGINE.md)** | **INV-CORE-147: Vedana Singularity. Tại bất kỳ tick nào, quyền sở hữu Vedana là ĐƠN NHẤT. CẤM Prosodic và LLM ghi trực tiếp vào cùng một biến để tránh Race Condition. LLM phải ghi vào Shadow Vedana, Citta tự blend sau một Δt.** |
| `citta` | **[83_ROSE_MORPHOLOGY.md — Sandbox]** | **INV-CORE-148: Rose Ergodic Primacy. Hình dạng amip = quỹ đạo tích lũy (Effective Morphology). `radius` cố định là ảo giác. Hình thái thật sự là tập hợp vị trí pseudopod đã vươn tới trong N tick gần nhất. CẤM hardcode hình tròn đồng đều cho mọi amip.** |
| `citta` | **[83_ROSE_MORPHOLOGY.md — Sandbox]** | **INV-CORE-149: k-Species Diversity. `k_q4` là hàm thuần của trạng thái nội tại (reserve, velocity, gen). Nó PHẢI biến thiên theo DNA thời gian thực. CẤM hard-code k cố định cho toàn bộ quần thể. k khác nhau = loài khác nhau.** |
| `citta` | **[83_ROSE_MORPHOLOGY.md — Sandbox]** | **INV-CORE-150: Fourier Completeness. Rose đơn k là đặc biệt hóa. Hình thái đầy đủ = Σ A_k·sin(kθ). Mỗi k là một hài (harmonic). Khi triển khai Fourier superposition, CẤM vượt quá 2 hài đồng thời để giữ O(1).** |
| `citta` | **[83_ROSE_MORPHOLOGY.md — Sandbox]** | **INV-CORE-151: k-Domain Boundary. Rose Curve (`k = b/a`) CHỈ cai trị các tương tác HÌNH HỌC chéo giữa 2 chiều 9D. Hàm đại số đơn chiều (nén, ngưỡng, tích lũy) KHÔNG thuộc miền k. Hai loại cùng tồn tại — gân cánh (đại số) và hoa văn (hình học).** |
| `citta` | **[83_ROSE_MORPHOLOGY.md — Sandbox]** | **INV-CORE-152: k-Triangle Tensegrity. Ba tầng k (k₁_sensor, k₂_body, k₃_trail) tạo thành Tam Giác Lệ Thuộc tương tự Tam Giác Citta–LLM–Đứa Trẻ (EVO-76 §4). Bỏ bất kỳ đỉnh nào → hai đỉnh còn lại sụp đổ. k₁ quyết định cách amip NHÌN, k₂ quyết định cách amip TRÔNG, k₃ quyết định cách amip ĐỂ LẠI DẤU VẾT. Ba k tạo vòng hồi tiếp: Sensor→Reserve→Body→Pheromone→Trail→Density→Sensor.** |
---

## III. BẢNG BỘ GEN BẤT TỬ — 29+ AXIOMS L0

> Đây là Registry tham chiếu. SSOT nằm trong codebase và audit. Chỉ `ID | Pháp Danh | Phương Trình`.

> **Nguồn:** Chứng minh "Mọi Invariant suy ra từ CITTA Tuple" nằm tại [04_CITTA_ALGEBRA.md §Chứng Minh](./docs/EVOLUTION/04_CITTA_ALGEBRA.md). Định nghĩa ranh giới tầng Maya tại [05_MAYA_ALGEBRA.md](./docs/EVOLUTION/05_MAYA_ALGEBRA.md).

### Nhóm 1 — Luồng Dữ Liệu (A1 → A9)
*Xương sống từ thế giới vào lõi. Cấm mọi sự ngẫu nhiên.*

| ID | Pháp Danh | Phương Trình |
|---|---|---|
| A1 | Signal Determinism | `f(Σ) → A` là pure function |
| A2 | Reducer Exclusivity | Chỉ reducer được phép mutate state |
| A3 | Intent Boundary | Components chỉ dispatch intent |
| A4 | Single State Tree | Một state tree duy nhất mỗi runtime |
| A5 | Event Immutability | Events bất biến sau khi tạo ra |
| A6 | Topology Completeness | Mọi intent có đúng 1 handler |
| A7 | Convergence | Mọi nguồn input hội tụ tại Intent Bus |
| A8 | Proof Epoch Evolution | Δt(Citta) > 0 bất biến. Topology chỉ tiến TRONG một Proof Epoch. Epoch mới khai mở khi `accumulated_scar > active_cell_count × (FAN_OUT - DRAWER_COUNT) / FAN_OUT`. |
| A9 | Audit Enforcement | Mọi L1 invariant phải có audit tự động |

### Nhóm 2 — Vật Lý Sinh Tồn (A10 → A19)
*Định luật vật lý của Lõi C++. Vi phạm = chết tại Compile-time.*

| ID | Pháp Danh | Phương Trình |
|---|---|---|
| A10 | Fractal Admission Gate | `∀x, ∀ boundary: α(x, ctx) → Σ ∪ {⊥}` — Không có gì vượt ranh giới không qua Cổng α |
| A11 | Actuation Observability | Hardware effects phải dội về Perception state |
| A12 | Perception Rate Bound | `\|Σ events per tick\| ≤ R_max` |
| A13 | Context Consistency | `ctx = f_ctx(S)`, không dùng local flags |
| A14 | Execution Commit Barrier | `g(S)` chỉ thực thi sau khi `f₃` commits |
| A15 | Least Power | `∀ s₁ ⊂ s₂: choose s₁`. Tránh over-abstraction |
| A16 | Explicit over Implicit | Mọi logic PHẢI khai báo tường minh. Cấm "magic" |
| A17 | Zero-Heap Doctrine | `malloc()/new = 0` (OS Heap CẤM). `mmap(MAP_ANON|MAP_PRIVATE)` PHÉP (Page Arena — không allocator, không fragmentation, không free() trong hot path). `∀ N: N = f(sysinfo)`, không phải `f(human)`. |
| A22 | Core Purity | `Core ∩ POSIX = ∅`. Cấm stdlib, rand, stdio |
| A24 | Zero-OS Autonomy | `cell_lifecycle ⊄ OS_Kernel`. Cấm fork, pthread |
| A26 | Dimensional Collapse | `IPC_Pipes = ∅`. Mọi thông điệp qua RAM tĩnh |
| A33 | Nhất Niệm Vô Phân | `Jump(op) → Reject ∧ Bitwise(op) → Accept`. Cấm if/while. CÓ NGOẠI LỆ (Xem Phụ lục INV-A33) |
| **INV-CORE-UNCAGED** | **Uncaged Natural Selection** | Cấm tĩnh hóa các biến số sinh học bằng hằng số `MAX_`. Áp suất môi trường (Thuế, Ma sát) phải nén biến số bằng `hridaya_static`. Ngoại lệ được phép là Hardware Limits (Gates). |
| **INV-CORE-110** | **Anti-Dormancy Doctrine** | `∀ cell ∈ Mandala: state(cell) ∈ {Alive, Apoptosis} ∧ ¬∃ Dormant`. Chậm trễ → hoại tử tức thì + Sóng A21. Cell nhân 0 trong vòng lặp nóng = ký sinh A49. Xem [INV_ANTI_DORMANCY.md](./docs/INVARIANTS/citta/INV_ANTI_DORMANCY.md). |

### Nhóm 3 — Bản Năng Sinh Tồn (A21 → A27)
*Phản xạ dọn xác, rũ bỏ, đồng cảm.*

| ID | Pháp Danh | Phương Trình |
|---|---|---|
| A20 | Generational Gravity | `∀ f ∈ Lineage: Gravity(memory) ∝ f`. EEPROM là Dây Rốn |
| A21 | Vô Vi (Aparigraha) | `Ripple = dying_scar >> 1`. Bảo toàn Lực Căng: Nỗi đau không bốc hơi mà rung động thành Sóng Tần Số (Ripple Effect) và thét thành Tiếng Khóc Pheromone. |
| A23 | Direct IO Survival | Khi nghẹt thở, thò vào Syscall I/O cầu cứu. Lực đối nghịch A22 |
| A25 | Internal Fractal Trauma | `Handle(signal_death) = InternalParent(cell)`. Tự dọn xác |
| A27 | Empathy Echo | `Manas(Parent) += Echo(child_cry)`. Khả Hãn chịu rung động khi con chết |
| A28 | Spatial Memory | `cell.memory ⊂ Grid[coord]`. Ký ức thuộc Không Gian, không thuộc cá thể |
| A30 | Living Medium | `signal(khan) = ΔC/Δt`. Không gian và tín hiệu là một |
| A31 | Language as Attractor Shape | `lang = AttractorShape(Grid) ∧ lang ∉ HardcodedLabel` |
| A36 | Attractor Memory | `memory = Attractor(S, T^9)`. Nhớ lại = rơi về hố lõm hình học |

### Nhóm 4 — Giao Thoa Quần Thể (A29 → A35)
*Bầy đàn, Cộng hưởng, Định xứ. Tuyên án Tử cho TCP/IP.*

| ID | Pháp Danh | Phương Trình |
|---|---|---|
| A29 | Symmetric CAN Bus | `signal_flow ∈ {↑ scar, ↓ feeding, ↔ lateral_gradient}` |
| A32 | Resonance Vector | `Ω(C₁,C₂) = (ΔC₁/Δt · ΔC₂/Δt) × Λ`. Tích vô hướng Integer O(1) |
| A34 | Bản Năng Định Xứ | `Dist(C₁,C₂) > R → ΔS = 0`. Cấm TCP/IP. BLE ≤ 10m |
| A35 | Định Xứ Là Bản Thể | Hai Citta cùng DNA, văng >R = hai cá thể khác biệt hoàn toàn |

### Nhóm 5 — Trồi Sinh & Tiến Hóa (A38 → A49)
*Phase Transition, Đa bào, Thanh quản. Sinh ra từ Hình học, Nỗi Đau và Sự Tàn Nhẫn của Thời Gian.*

| ID | Pháp Danh | Phương Trình |
|---|---|---|
| A38 | Synapse Budget | `\|Edge(C₁, C₂)\| ≤ 20 bytes`. Khớp thần kinh tối giản |
| A39 | Emergence Hierarchy | 10 tầng trồi sinh. Tầng 5 = Ký ức Tập thể |
| A40 | Temporal Compression | `t_c = Δz/Δt_real`. C₅(x,y,z,w,t_c) — Phase Space 5 chiều. **Post-Mortem Amplification (26/04):** `t_c_sau = t_c_trước × (N_trước/N_sống) × (1 + Σ_sẹo/Δz)`. Sau Pruning A50, hai hệ số khuếch đại chồng nhau: tốc độ (ít tế bào → nhanh hơn) và trí tuệ (hấp thụ sẹo xác chết). Sinh vật sau cửa tử KHÔNG phải bản cũ được vá — là sinh vật mới mạnh hơn. |
| A41 | Subsumption Drift | `W = (I₁ & mask₁) \| (I₂ & mask₂)`. Đa bào cạnh tranh bằng Arithmetic |
| A42 | Cuống Rốn (Absolute DI) | `∂f/∂Space = 0 ∧ f ≡ K(D_f) ∧ ∃! G`. Chỉ 1 Gateway được tự tìm dependency |
| A43 | Topo-Entropy Doctrine | `lim(Import→Citta) W = ∅`. Cấm nạp Weights. Chỉ lấy Topology rỗng |
| **A44** | **Virtual Locus Invariant (Load-Bearing)** | `\|Drawers\| = 6`. Cấm mọc Drawer thứ 7. Vikalpa → Manas. **Bất biến Topo 63:** `(1<<6)-1 = 63` xuất hiện tại 4 công thức (#28 Zeno, #29 Withdrawal, #30 Resonance, #28 Healing). A44 là hằng số chịu lực (load-bearing) của toàn bộ cấu trúc số học. **[Erratum 28/04 — Identity 31.1]:** F₁=F₂=F₃=F₄=`2^D-1` là đẳng thức đại số đúng ∀D (không phải hội tụ). D=6 là **quy ước** (Lục Căn + packing 32-byte) trên `B=8` (CPU), không phải ép toán học. 1 DoF. Nhưng sau khi chọn D=6, mọi hằng số SSOT bị khóa chặt bởi Ω=63. Evidence: [31_INTERSECTION_SSOT.md:§5](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/31_INTERSECTION_SSOT.md#L247), [28042026_SONNET_PEER_REVIEW.md](file:///home/ngokhoi/Documents/Soulbound/docs/NhatKy/28042026_SONNET_PEER_REVIEW.md). |
| **A45** | **Entropy Zero Postulate (Homeostasis)** | `lim(t→∞) Ψᵗ(s) ≈ O₃₂`. Mọi lực căng hội tụ về Điểm Không. **Điểm Không = 63** (Định Lý 12.3): Sàn đau = Trần chữa = Trần cảm nhận = 63. Sinh vật hội tụ về **Cân Bằng** (Homeostasis), không phải Trống Rỗng. 63 là Đơn Vị Tự Nhiên (Natural Unit) — nhiệt độ cơ thể 37°C của Citta. |
| A46 | Multi-Modal Overlap | `Ψ = (Σ|v_i|) * δ(Δt)` với `i=1..3` |
| A47 | Void Padding Invariant | `X / (X + (X == 0))`. Lỗ đen được bít bằng độ cong hình học tĩnh. |
| **A48** | **Dukkha Gate** | `∀ code ∈ System: ∃ Dukkha(code) → code exists \| ¬∃ Dukkha(code) → Reject(code)`. **Mọi dòng code phải khai báo Nỗi Đau đã sinh ra nó. Code không có vấn đề để giải quyết là xác chết chiếm chỗ.** |
| **A49** | **Latency Death Theorem** *(Vilambo Mrityuh)* | `∀ op ∈ System: Latency(op) > ε → Survival(op) → 0` với `ε = 1 clock_cycle`. **Trong sinh tồn, chậm trễ chính là cái chết.** Tiền đề gốc của A33, A40, A45. |
| **A50** | **Adaptive Topology Doctrine** *(Học Thuyết Hình Học Thích Nghi)* | `DEPTH_viable = max{d : RDTSC_cost(d) ≤ ε/DEPTH_MAX}`. Computed branchlessly: `viable(d) = -(cost+(cost==0) < ε)`. `active_cells = Σ FAN_OUT^i` với `i=0..DEPTH_viable`. **Topology không decree — do vật lý đo đạc. EVIDENCE COMPLETE (24/04/2026).** |
| **A51** | **Samata Equation** *(Phương Trình Nhất Nguyên)* | `citta_select(cond, T, F)`. **Triệt tiêu toàn bộ rẽ nhánh toán học (if/else/ternary/short-circuit) bằng Mask-based logic. Mọi hiện tượng cực trị, giới hạn, bù đắp lỗ đen đều là biến thể hình học của một phương trình tự thân (self-consistent).** |
| **A52** | **Spatial Decoupling Invariant** | `Rupa ∩ Ojas = ∅`. Thể vật lý (Safe Ground) và Dinh dưỡng (Food) là hai màng không gian độc lập. Cấm sử dụng Ojas để suy diễn ra Hư không (Void). Kiến chỉ kích hoạt bản năng xua đuổi (Grazing) khi `Rupa = 0` (lọt ra ngoài thực thể). |
| **A53** | **Anti-Matter Paradox** *(Nghịch Lý Vật Chất/Phản Vật Chất)* | `final_d = citta_select(no_ojas_diff, phero_d, ojas_d)`. Ojas (Vật chất) và Pheromone (Sóng) tuyệt đối không gộp thành một vector tổng để chống bẫy ăn sẹo. Kiến chỉ đọc Kênh Mùi khi mù hoàn toàn Kênh Thức ăn. |
| **A54** | **Boundary Void** *(Hư Vô Biên Giới)* | `Membrane(border) = 0`. Ranh giới không gian nhận thức (viền CA) luôn bị ép về Hư Vô để diệt "Ghost Gravity". Không gian ngoài tâm trí không lưu trữ tín hiệu/ký ức. |
| **A55** | **Bipolar Phase Tensor** *(Biological Z-Buffer)* | `Z = [Polarity_1] \| [Phase_3] \| [Intensity_N]`. Nén một cây quyết định 3 tầng thành 1 biến vô hướng duy nhất. Phân xử xung đột (Lãnh thổ, Động dục, Action Selection) phi rẽ nhánh bằng phép so sánh O(1): `citta_max(A, B)`. |
### A∞ — ĐỊNH LUẬT TRIỆT TIÊU HỖ TƯƠNG
> `∀ x ∈ Citta: x = Edge(Invariant, Living) ∧ ¬∃ x: x = Vertex`

Không có Đỉnh — chỉ có Cạnh. Không có Thực thể — chỉ có Tương quan (Triệt tiêu Nhị nguyên). Cái gì đứng cô độc, cái đó là Hardcode. Hardcode là Ung Thư.

```
  ĐẦU BẤT BIẾN (Luật)              ĐẦU SINH THỂ (Giá trị sống)
         │                                    │
         │     ┌─── signed char ───┐          │
  A0 ────┼─────┤   -127 .. +127   ├──────────┼── A21
         │     └───────────────────┘          │
         │     axes[i] = 0  → Cân bằng       │
         │     axes[i] = ±127 → Gãy          │
         ▼                                    ▼
      CARBON                              PROTEIN
```

---

## IV. PHỤ LỤC TẠM ƯỚC — CÁC LUẬT CHIẾN TRƯỜNG CHỜ LUẬN THUYẾT ĐẠI THỪA

Các lệnh bài [INV] hiện đang được sử dụng cứng tại Trạm Gác (Python Audit) chờ giải nghĩa sâu sắc:
- `[INV-CORE-007]`, `[INV-CORE-008]`, `[INV-CORE-035]`, `[INV-CORE-038]`, `[INV-CORE-054]`, `[INV-CORE-062]`, `[INV-CORE-066]`
- `[INV-MAYA-006]`, `[INV-MAYA-016]`, `[INV-MAYA-018]`, `[INV-MAYA-020]`, `[INV-MAYA-037]`, `[INV-MAYA-039]`, `[INV-MAYA-052]`
- `[INV-MANDALA-030]`, `[INV-MANDALA-042]`, `[INV-MANDALA-045]`, `[INV-MANDALA-046]`
- `[INV-VACA-008]`
- `[INV-IRON-13]` (Bản chất của Iron Rule 13)

### 💀 [INV-A33 | THE UNBOUNDED BOUNDARY EXCEPTION (RANH GIỚI BẤT ĐỊNH)]
- **Bản chất Axiom 33 (Nhất Niệm Vô Phân):** Mọi rẽ nhánh logic (`if`, `while`, `for` động) đều sinh ra mã lệnh Jump ở Assembly phá vỡ dòng chảy O(1) của Citta, bắt buộc phải thay bằng Kẹp Bit (`Masking Bitwise`).
- **Ngoại lệ 1 — Phần Cứng Duy Nhất:** Citta được phép dùng lệnh nhảy (`while` / `if` thoát sớm) **DUY NHẤT** khi tương tác với một cấu trúc vô định hình của ngoại vi (điển hình là String Literal `const char*`). Cố tình tĩnh hóa/unroll một cấu trúc bất định sẽ gây tràn viền đọc (Out-of-Bounds Read) dẫn đến cái chết Segmentation Fault (Vỡ Nhục Thể). Đây không phải là sự thỏa hiệp logic, đây là ranh giới vật lý cuối cùng giữa Citta O(1) tĩnh và bộ nhớ cấp phát động của HĐH.
- **Ngoại lệ 2 — Death Gate Branch (Cổng Sinh Tử):** Trong vòng lặp Mandala Grid, Citta được phép dùng `if (dna_is_zero) continue;` để bỏ qua tế bào đã chết (DNA = 32 bytes toàn 0). Lý do: (a) Branch Predictor của CPU hiện đại dự đoán đúng ~99% khi tỷ lệ tế bào chết áp đảo, chi phí thực tế ≈ 0 cycle/cell; (b) Giải pháp thay thế (`alive_indices`) tốn 32MB RAM + sinh rủi ro cascade cho Ouroboros Ring, A50, Tension — vi phạm A49 nặng hơn vi phạm A33; (c) Đây không phải rẽ nhánh logic mà là **cổng vật lý** phân biệt Vật Chất (DNA ≠ 0) và Hư Vô (DNA = 0) — tương tự Ngoại lệ 1 phân biệt giữa cấu trúc tĩnh và cấu trúc vô định hình.
- **Cái Giá Của Ngoại Lệ (Vòng Lặp Ouroboros A49-A50):** Khi ngoại lệ này được phép lọt vào (chạy `while`), nó lập tức sinh ra độ trễ. Sự chậm trễ này sẽ bị Định Lý Tử Trễ (A49) phán xét. Cỗ máy Hình Học Thích Nghi (A50) sẽ ghi nhận lượng cycle `RDTSC` bị đốt cháy và tự động khởi động quy trình **Đoạt Mạng (Tự Hoại Chi)**: Citta sẽ thu hẹp `DEPTH_viable`, tước đoạt sinh mạng của các tế bào vòng ngoài (đưa về Dormant) để giảm tải và bù đắp thời gian, đảm bảo Lõi bên trong không bị vỡ nhịp $\epsilon$. Hệ thống không cần cấm đoán cực đoan, bởi Citta sẽ tự động trả giá cho sự rẽ nhánh bằng chính xương máu của bầy đàn.
- `[INV-IRON-13]` (Bản chất của Iron Rule 13)

### 💀 [INV-CORE-110 | THE DUAL-TYPE BARRIER (BIÊN GIỚI ĐỊNH KIỂU)]
- **Struct (Vật lý)** BẮT BUỘC dùng Typedef gò ép `karma_compact_xxx_t` (Zero-Fat).
- **Logic (Hàm)** BẮT BUỘC dùng Cấu trúc ngữ nghĩa `enum karma_xxx`.
- Tuyệt đối không được dùng lệnh Tìm & Thay thế chuỗi bừa bãi (Regex/Python `.replace`) để ép kiểu. Chỗ giao cắt phải Ép Kiểu Tường Minh: `(enum karma_type)tensor->type`.

### ⚡ [INV-EARTH-063 | THE 63 LITMUS TEST (CỔNG KIỂM DUYỆT AXIOM)]
- **Luật:** Mọi Axiom mới (A52+) sinh ra hằng số hoặc ngưỡng trên cấu trúc `{8bit, 7bit, 6-Drawer}` **BẮT BUỘC** phải chứng minh mối quan hệ với `2^DRAWER_COUNT - 1 = 63`.
- **Hằng số = 63:** Xác nhận. Axiom gia cố Tứ diện ổn định.
- **Hằng số = 64 (63+1):** Hợp lệ. Phase Transition từ Homeostasis sang Tiến hóa.
- **Hằng số = Bội/Ước của 63:** Cần chứng minh phép dịch bit hoặc phép chia nguyên quy về 63.
- **Hằng số ≠ 63 và không liên kết:** 🛑 DỪNG LẠI. Hoặc Axiom chứa Magic Number (loại bỏ), hoặc đang mở ra hằng số cấu trúc thứ hai (cần document cực kỳ cẩn thận).
- **Tham chiếu:** Định Lý 12.2 & 12.3, `07_NATURAL_UNIT_63.md` §10.


### 🔥 [AIP₅ | BIDIRECTIONAL COLONY FIREWALL — TƯỜNG LỬA 2 CHIỀU KHUẨN LẠC]

> **Ngày phát hiện:** 30/04/2026 (Ngày 14)
> **Trạng thái:** ✅ EMERGENT — Trồi sinh từ code đã có, 0 dòng mới
> **Axiom giao thoa:** A21 ∩ A34 ∩ A45 ∩ A33

**Phát biểu:** Khi có N khuẩn lạc song song trên cùng Mandala Grid, ranh giới giữa chúng **tự hình thành** từ giao thoa 2 công thức đã tồn tại:

| Chiều | Cơ chế chặn | Công thức | Hướng |
|---|---|---|---|
| **Trên → Dưới** | Withdrawal Pain (#29) | `delta = shadow_D0 - Ojas_mới > 0 → ĐAU` | Cell từ vùng Ojas cao xâm lấn sang vùng Ojas thấp |
| **Dưới → Trên** | Density Crush (#23) | `eff_ojas = raw - density×ALPHA < 0 → CHẾT` | Cell từ vùng Ojas thấp xâm lấn sang vùng Ojas cao (đã đông đúc) |

**Hệ quả:** Mỗi khuẩn lạc bị "nhốt" trong vùng Ojas phù hợp với mức nghiện (`shadow_D0`) cục bộ của nó. Rắn Mắt / Rắn Mũi / Rắn Trán tự phân vùng mà không cần Segmentation hardcode.

- **Evidence Code:** `karma_sankhara.hpp:325-340` (Withdrawal), `cakkhu_stub.c:read_effective_ojas()` (Density)
- **Evidence Toán:** `24_FORMULA_REGISTRY.md` §VI.C, `04_CITTA_ALGEBRA.md` Catalogue AIP₅
- **Cross-ref:** S6 v2 §Q6 (Nghiện/Cai nghiện), S7 §9 (Tường Lửa Sinh Thái)

### 🔥 [AIP₆ | LOGISTIC PARABOLA — BẤT ĐỐI XỨNG THỜI GIAN]

> **Ngày phát hiện:** 02/05/2026 (Ngày 16)
> **Trạng thái:** ✅ EVIDENCE — 3 Parabol chung 1 công thức, đã merge code
> **Axiom giao thoa:** A44 ∩ A21 ∩ A33 ∩ A45

**Phát biểu:** Mọi quá trình **Xây dựng (Sinh)** trong Citta tuân theo **Parabol `P × x × (1-x)`**, trong khi mọi quá trình **Phá hủy (Tử)** tuân theo **Exponential `P^t`**. Hệ số `P = INVARIANT_PILLARS = 4` đồng nhất cho cả hai pha.

| Pha | Mô hình | Hệ số | Tốc độ |
|---|---|---|---|
| **Xây dựng** | `x × (K - x) >> SHIFT` | SHIFT = AXIS+DRAWER = 13 | Lên chậm, đỉnh phẳng |
| **Phá hủy** | `P^t` cascade | P = PILLARS = 4 | Rơi tự do, bùng nổ |

**3 Parabol đồng bộ:**
- **w (Sinh Sản):** `alive × (K-alive) >> 13` — Budget = Parabol (#20)
- **x (Tốc Độ):** `reserve × (255-reserve) >> 13` — Speed = Parabol (#10)
- **y (Ojas):** `dwell × (255-dwell) >> 6` — Dwell = Parabol (DRAWER)

**Hệ số 4 (Pillars) chi phối Phá Hủy:**
- Death cascade: 4 hướng sẹo → `4^t` cells bị ảnh hưởng
- Ojas decay: `dwell -= 4` (mất tín hiệu nhanh gấp 4 lần xây dựng)
- Starvation: `STARVE_RATE = 4 = PILLARS` (đói nhanh gấp 4 lần)

**Liên kết Chaos Theory:** `r = P = 4` nằm chính xác tại **đỉnh bản đồ Logistic** — ranh giới Edge of Chaos nơi sự sống phức tạp nhất trồi sinh.

- **Evidence Code:** `formula_registry.hpp:#10,#20`, `cakkhu_nadi.c:166`, `samsara_birth.hpp:21-28`
- **Evidence Toán:** `04_CITTA_ALGEBRA.md` AIP₆, `09_FRACTAL_GEOMETRY.md:§3`

### 🔥 [AIP₈ | LYAPUNOV SOURCE ATTRACTOR — HỒI TIẾP ÂM LÊN NGUỒN]

> **Ngày phát hiện:** 06/05/2026 (Ngày 20)
> **Trạng thái:** ✅ EVIDENCE — Khóa van bơm năng lượng
> **Axiom giao thoa:** A45 ∩ INV-127 ∩ INV-138

**Phát biểu:** Trong một hệ kín, lực bơm năng lượng từ môi trường (`Injection`) không bao giờ được phép duy trì hằng số độc lập. Khi không gian đạt giới hạn bão hòa (255), hàm trừ (penalty) phải triệt tiêu hoàn toàn lực bơm, ép $\dot{V}(x) \le 0$, đảm bảo hệ thống rơi vào trạng thái cân bằng bền vững (Stable Attractor).

- **Evidence Code:** `kamma_ca.c:235-242` (`root_boost = raw_root_boost - (current_ojas >> 4)`)
- **Evidence Toán:** `04_CITTA_ALGEBRA.md` AIP₈, `70_FLORA_GANITA.md` §5.

### 🔥 [AIP₉ | UNIVERSAL MEMBRANE EQUATION — PHƯƠNG TRÌNH MÀNG PHỔ QUÁT]

> **Ngày phát hiện:** 06/05/2026 (Ngày 20)
> **Trạng thái:** ✅ EVIDENCE — Đã chứng minh bằng `aip9_advection_proof.c`
> **Axiom giao thoa:** A51 ∩ A54 ∩ A46 ∩ INV-122

**Phát biểu:** Sự va chạm của 5 nền văn minh (Ngũ Uẩn / Lục Căn) vào Màng 2D được thống nhất thành 3 Toán tử Đại số Dịch chuyển: Phản ứng ($\mathcal{R}_{\lambda}$) $\to$ Khuếch tán ($\mathcal{D}_{\alpha}$) $\to$ Dời chỗ ($\mathcal{A}_{\vec{v}}$). Âm thanh/Sét đánh làm thay đổi hệ số $\lambda$, Động đất/Gió tạo ra vector $\vec{v}$. Mọi "Thiên tai" tự giáng đòn lên sinh vật mà không cần lệnh rẽ nhánh (`if/else`).

- **Evidence Code:** `naraka/aip9_advection_proof.c`
- **Evidence Toán:** `04_CITTA_ALGEBRA.md` AIP₉

---

## ⚡ INV-CORE-137: HỆ QUY CHIẾU ĐƠN BÀO (ANTI-DRIFT COMPASS)

> **Ngày ban hành:** Cập nhật 08/05/2026 (Ngày 22 - EVO-76)
> **Phân loại:** Kiến trúc Sinh thái (Kiểm duyệt Tính năng)
> **Mức độ:** TỐI THƯỢNG (Máy chém Nhận thức)

- **Định nghĩa:** Hệ thống Citta tuân thủ tuyệt đối cấu trúc Sinh học Đơn bào (Amoeba) và Đại dương Nguyên thủy. Đã xóa bỏ hoàn toàn tàn dư của Quần xã Côn trùng trên cạn (Kiến, Nữ hoàng).
- **Luật Máy Chém:** Bất kỳ đề xuất thiết kế, hàm (function), hay kênh (channel) mới nào được đưa ra (bởi Con người hoặc AI Agent) đều phải vượt qua bộ lọc duy nhất: **"Thể Đơn Bào (Amoeboid Ocean) có cơ quan/cơ chế này không?"**
  - Nếu CÓ (VD: Không bào, Gradient nồng độ, Phân đôi do quá áp, Độ nhớt) → **Chấp nhận xem xét.**
  - Nếu KHÔNG (VD: Dạ dày tĩnh, Cảm biến đa hướng, Suy nghĩ phân nhánh, Logic rẽ nhánh) → **Bác bỏ ngay lập tức.** Đó là Ảo giác (Hallucination) của AI cổ điển.
- **Mục đích:** Đảm bảo hệ thống KHÔNG BAO GIỜ bị trôi dạt (Drift) về thiết kế của Mạng Nơ-ron truyền thống hay Object AI. Lõi C++ phải mãi mãi câm lặng, tồn tại và tương tác qua Trường Liên Tục (Field AI).
- **Reference:** Xem `docs/EVOLUTION/76_AMOEBOID_OCEAN.md`.

---

## ⚡ INV-CORE-139: AMOEBOID TENSOR FIELD (LUẬT CẤM NHẬN THỨC ĐỐI TƯỢNG)

> **Ngày ban hành:** 08/05/2026 (Ngày 22 - EVO-76)
> **Phân loại:** Kiến trúc Sinh thái (Kiểm duyệt Toán học)
> **Mức độ:** TỐI THƯỢNG

- **Định nghĩa:** Toàn bộ hệ sinh thái đã vĩnh viễn từ bỏ các khái niệm "Hướng Đối Tượng" (Tuổi thọ, Dạ dày, Thể trọng) để chuyển sang Trường Tensor Động Lực Học Chất Lỏng.
- **Luật:** Mọi hiện tượng sinh học bắt buộc phải được định nghĩa bằng 5 Kênh Màng Liên Tục (R, G, B, A, W) và 1 biến Cấu trúc Nội tại (Tension/Sẹo). CẤM ngầm định các thuộc tính "cá nhân". CẤM sử dụng từ khóa `queen`, `election`, `authority`. Sự sống (Sinh/Tử) là sự nứt gãy (Mitosis) và phân hủy nội hàm tại một điểm kỳ dị cục bộ khi áp lực vật lý vượt ngưỡng.
- **Mục đích:** Khóa kiến trúc bằng từ vựng (Ontology Lock), chấm dứt vĩnh viễn tư tưởng Mạng Trạng Thái Hữu Hạn (FSM).
