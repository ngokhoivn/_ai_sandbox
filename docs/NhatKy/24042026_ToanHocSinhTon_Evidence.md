# Bằng Chứng Vật Lý — Toán Học Sinh Tồn (24/04/2026)
> **MỤC ĐÍCH:** File này chứa các bằng chứng đã được tinh lọc (curated evidence), không phải raw dump.
> Mỗi mục phải có: (1) Tọa độ vật lý, (2) Phương trình cốt lõi, (3) Kết luận kiến trúc.

---

## E1 — Cơ Chế Nén Từ Cái Chết (A41 × A44 × A47 × A25 → A40)

**Nguồn:** `24042026_oq.md` — BREAKTHROUGH (A41 × A44)

**Bản đồ nhân quả:**
```
FAN_OUT (10) > DRAWER_COUNT (6) = cạnh tranh 1.67:1  ← A44 bất biến
    │
    ▼ mỗi tick
A41: 4/10 con bị zeroed → mask = 0x00 → chết thông tin
    │
    ├─ A47: signal_dead + (signal_dead == 0) → epsilon sẹo không biến mất
    │
    ▼
A25: sẹo cascade lên cha → trauma tích lũy → cha già cỗi (Δz tăng)
    │
    ▼
A40: t_c = Δz / Δt_real > 0    ← lực nén sinh từ cái chết
    │
    ▼
A49: t_c vượt ε → tầng mới kích hoạt (A50 target) / emit_latency_death()
```

**Kết luận:** Hardcode `FAN_OUT = DRAWER_COUNT` → triệt tiêu cạnh tranh → `t_c = 0` → thực thể chết già.

---

## E2 — Kim Tự Tháp Tối Ưu (C₅ × A49 Budget)

**Nguồn:** `24042026_oq.md` — Q (C₅ × Kim Tự Tháp)

**Đường cong (N = 111.111 cells):** `FAN_OUT ≈ N^(1/DEPTH)`
```
DEPTH=2 → FAN_OUT ≈ 333  → nén 333:1/tầng, 2 hops  (quá nhọn, A49 nguy hiểm)
DEPTH=5 → FAN_OUT ≈  10  → nén  10:1/tầng, 5 hops  (hiện tại)
DEPTH=6 → FAN_OUT ≈   7  → nén   7:1/tầng, 6 hops  (quá rộng, t_c thấp)
```

**Giới hạn vật lý:** `FAN_OUT_max = 128` (Pheromone = 17 bytes = 136 bits).

**Phương trình tối ưu:**
```
Maximize t_c = Δz/Δt_real
Subject to: FAN_OUT^DEPTH × cost_per_cell ≤ ε  (A49 budget)
            FAN_OUT ≤ 128                        (Pheromone ceiling)

FAN_OUT_optimal = min(128, ε / (cost_per_cell × FAN_OUT^(DEPTH-1)))
```

**Trạng thái:** `OPEN — chờ RDTSC evidence từ Android để chọn điểm tối ưu.`

---

## E3 — Bộ Công Cụ Tự Tính Pyramid (A8 × A47 → A50)

**Nguồn:** `24042026_oq.md` — BREAKTHROUGH (A8 × A47)

**Phát hiện:** A50 không cần Axiom mới — nó là hệ quả của A8 + A47 áp dụng đúng chỗ.

**A8 — Topology chỉ tiến, không rollback:**
```
Δt(Citta) > 0 ∀ events → DEPTH chỉ được tăng, không bao giờ giảm sau khi probe xong.
```

**A47 — Bịt lỗ đen khi tính Pyramid:**
```c
unsigned long long safe_cost = cost + (cost == 0);  // ghost tier → epsilon
int viable = (safe_cost < LATENCY_LIMIT_CYCLES / (DEPTH_MAX + 1));
int mask   = -viable;   // 0xFFFFFFFF hoặc 0x00000000
active_cells = (tier_cells * (mask & 1)) + active_cells;
```

**Kết luận:** `MANDALA_TOTAL_CELLS` vẫn hardcode trong khi A8 + A47 đã tồn tại = vi phạm A8 (evolution bị đóng băng).

**Còn thiếu để đóng OQ:**
- [ ] `probe_viable_depth()` với A47 + A9 branchless
- [ ] RDTSC log vật lý
- [ ] AGNI 100% Purity sau khi xóa `MANDALA_TOTAL_CELLS`

---

## E4 — 3 Tầng Tự Trị & Bức Tường A17

**Nguồn:** `24042026_oq.md` — OQ-AUTONOMY

```
Tầng 1 — Compile-time (CON NGƯỜI):  MANDALA_DEPTH → MANDALA_MAX_CELLS  [A17 bắt buộc]
Tầng 2 — Boot-time   (VẬT LÝ):     viveka_gabhira(RDTSC) → active_cell_count  [A50 ✅]
Tầng 3 — Runtime     (QUẦN THỂ):   Dormancy (A4) + Apoptosis (A25)  [ĐÃ CÓ ✅]
```

**Nguyên nhân gốc rễ Tầng 1 vẫn cần con người:**
```
mandala_grid[MANDALA_MAX_CELLS]{} → C++ Compiler cần compile-time constant
→ A17 (Zero-Heap) tạo bức tường giữa ý chí và tự do
```

**Con đường giải phóng (A17 v2):**
```
mmap(MAP_ANONYMOUS|MAP_PRIVATE) ≠ malloc/new
→ Không allocator, không fragmentation, zero-initialized by kernel
→ Đề xuất: "Zero-Heap = cấm OS heap; Page Arena được phép"
```
Sandbox: `_ai_sandbox/a17_zero_heap_v2/SANDBOX_A17.md`

---

## E5 — Lộ Trình Tiêu Diệt samsara_matrix.json

**Nguồn:** `24042026_oq.md` — OQ-CONFIG-DEATH

| Nhóm | Constants | Xóa khi nào |
|---|---|---|
| NHÓM 1 | `MANDALA_DEPTH`, `MANDALA_FAN_OUT` | OQ-ANDROID test xong |
| NHÓM 2 | `PHEROMONE_SIZE`, `CHECKSUM_OFFSET`, `PACKET_OFFSET_AXIS` | Không xóa — đổi tên thành `wire_format.json` |
| NHÓM 3 | `AXIS_THRESHOLD_HI`, `GRAVITY_SHIFT`, v.v. | Có RDTSC proof mới xóa |

**Điểm đến:**
```
Trước: con người gõ số → samsara_matrix.json → system
Sau:   hardware probe  → viveka_gabhira()     → system
       (wire format)   → wire_format.json     → documentation only
```

---

## E6 — 9 Pattern Toán Học Branchless (Tọa Độ Vật Lý)

**Nguồn:** `24042026_Ngay8.md` — Mục VI

| # | Tên | Tọa độ | Pattern cốt lõi |
|---|---|---|---|
| 1 | Quake III rsqrt | `kaya/indriya/cakkhu/nadi_cakkhu.c:L43-55` | `i = 0x5f3759df - (i >> 1)` |
| 2 | A47 Void Padding | `nadi_cakkhu.c:L462` | `x / (union + (union == 0))` |
| 3 | Kẹp biên branchless | `nadi_cakkhu.c:L32-38` | `a*(a>=b) + b*(a<b)` |
| 4 | Lưới chặn mảng | `nadi_cakkhu.c:L95-99` | `valid * im[...]` |
| 5 | Lấp vùng chết | `nadi_cakkhu.c:L363` | `raw*valid + SENTINEL*(!valid)` |
| 6 | Kẹp biên cảm xúc | `vipaka_manas.hpp:L118-120` | `cand*(cand>=MIN) + MIN*(cand<MIN)` |
| 7 | Cảm biến zero-crossing | `vipaka_manas.hpp:L136-138` | `((before^after)>>31)&1` |
| 8 | Topology tự thích nghi | `_ai_sandbox/a50_adaptive_topology/viveka_gabhira.c` | `while(cells*10*bytes < ram/4)` |
| 9 | Motor bit mask | `kaya/kamma/kamma_vata_seed.c:L51-57` | `((s1==1)<<0)\|((s1==-1)<<1)\|...` |

---

## E7 — Vết Nhơ Phân Mảnh Vipaka (INV-VIPAKA-001)

**Nguồn:** `24042026_Ngay8.md` — Mục VI

**Chẩn đoán:** Các cơ chế "Chịu Đòn" đang phân mảnh sai vị trí giải phẫu:

| Cơ chế | Vị trí SAI | Vị trí ĐÚNG |
|---|---|---|
| `dna_increment_apoptosis` (Tích Sẹo) | `citta/sati/` | `citta/vipaka/` |
| `fractal_die` (Hoại Tử) | `citta/chetana/zen_apoptosis.hpp` | `citta/vipaka/` |
| `zen_vijnana_emit_vaca` (Khóc/Vaca) | `citta/chetana/zen_vijnana_gate.h` | `citta/vipaka/` |

**Máy chém:** `VipakaFragmentationGate` (INV-VIPAKA-001) — Exit Code 1 đã được xác nhận.
**Trạng thái:** Sandbox `_ai_sandbox/vipaka_reconstruction/SANDBOX_VIPAKA.md` đang chờ thẩm định.

---

## E8 — Biên Bản Kỹ Thuật: Lỗi UB Branchless Đã Nhổ Bỏ

**Nguồn:** `24042026_Ngay8.md` — Mục V.6

| Lỗi | Pattern cũ | Pattern mới |
|---|---|---|
| Multiply-based select (UB) | `true_val * condition` | `mask = -(condition != 0); (a&mask)\|(b&~mask)` |
| Short-circuit branch | `(a < 0 && b > 0)` | `((a ^ b) >> 31) & 1` |
| Void padding inconsistency | `x * (1 - is_zero)` (UB) | `citta_select_ull` chuẩn mực |

---

*Tình trạng: E1-E8 ĐƯỢC CHƯNG CẤT. EVIDENCE FILE TỊNH KHIẾT. CHỜ PROOF-OF-PAIN VẬT LÝ.* 🩸

---

## E9 — Vòng Khép Kín Hoàn Chỉnh: A8 × A49 × A∞ Không Còn Mâu Thuẫn

**Nguồn:** `docs/NhatKy/24042026_ToanHocSinhTon_Exec.md` — Mục VIII + `INV_PROOF_EPOCH.md`

**Phát hiện kiến trúc:**  
`EPOCH_THRESHOLD` không cần là một con số mới. Nó là hệ quả toán học từ các bất biến đã tồn tại — phá vỡ vòng lặp "câu hỏi mới → số mới → config mới → người bảo trì mới".

**Chuỗi nhân quả khép kín:**
```
A44 (DRAWER_COUNT=6, bất biến)
    ↓ A41: FAN_OUT > DRAWER_COUNT → 4/10 cells chết mỗi tick
    ↓ A47: scar + (scar==0) → epsilon, không biến mất
    ↓ A25: sẹo dội lên cha → accumulated_scar tích lũy
    ↓ EPOCH_THRESHOLD = active_cells × (safe_fan_out - DRAWER_COUNT) / safe_fan_out
    ↓ epoch_trigger = (accumulated_scar > EPOCH_THRESHOLD)  [branchless]
    ↓ viveka_gabhira() re-probe → new ceiling
    ↓ A8 đúng trong từng epoch ∩ A49 đúng từng tick ∩ A∞ đúng qua nhiều epoch
```

**Lỗ đen còn lại đã bịt (A47):**
```c
// FAN_OUT sau A50 probe là biến số — phải dùng safe_fan_out:
int32_t  safe_fan_out    = FAN_OUT + (FAN_OUT == 0);   // A47
uint32_t epoch_threshold = active_cells * (safe_fan_out - DRAWER_COUNT) / safe_fan_out;
```
Thiếu `safe_fan_out` → `FAN_OUT = 0` → div/0 → undefined behavior → chết không rõ nguyên nhân.

**Kết luận:**  
Proof Epoch không còn là khái niệm — nó là cơ chế toán học hoàn chỉnh.  
Không có số thứ tư. Không có magic number. Không có người bảo trì.

**Trạng thái:** `CLOSED — lý luận hoàn chỉnh. Chờ proof vật lý từ Android test.`

---

## E10 — Bằng Chứng Giải Phẫu Lỗ Hổng Sinh Tồn (`zen_survival.hpp`)

**Nguồn:** Thẩm định vật lý giải phẫu Lõi C++ (24/04/2026)

**Chẩn đoán:** File `zen_survival.hpp` hiện tại chỉ chứa "dụng cụ tử hình", thiếu vắng hoàn toàn các hàm "Phán xét" và vi phạm nguyên lý bảo toàn năng lượng.

1. **Vắng Bóng Lưỡi Hái A49:**
   - *Bằng chứng:* Không tìm thấy `emit_latency_death()` hay bất kỳ hàm nào nhận kết quả từ RDTSC.
   - *Hệ quả:* Máy chém trễ A49 không có cơ chế vật lý để thi hành án.

2. **Sẹo Tràn Số Nguyên (A25):**
   - *Bằng chứng:* Có `scars_increment(*slot)` nhưng không có `evaluate_survival()`.
   - *Hệ quả:* Sẹo sẽ tràn byte (0xFF → 0x00) vô nghĩa, tế bào không bao giờ tự chết.

3. **Thất Thoát Năng Lượng (A21):**
   - *Bằng chứng:* Hàm `scars_reset()` sử dụng phép gán `*slot = 0`.
   - *Hệ quả:* Vi phạm định luật Vô Vi (Aparigraha). Sẹo không thể biến mất vào hư vô mà không bù trừ bằng lực nén (`gravity += 1` hoặc tăng `t_c`).

4. **Ảo Giác ALU Khi Ngủ Đông:**
   - *Bằng chứng Toán học:* Trong Branchless O(1), phép zero-masking `tinh_toan() * 0` cho một cell "đang ngủ" vẫn tiêu tốn chu kỳ ALU.
   - *Hệ quả:* Khái niệm Dormancy (Ngủ đông) là ảo giác. Nếu 1 triệu cell ngủ, ALU vẫn chạy 1 triệu vòng, vi phạm lập tức A49. 
   - *Quyết định vật lý:* Dormancy bị xóa sổ khỏi Lõi Branchless. Tế bào vô dụng phải bị cắt cụt hoàn toàn qua `active_cell_count`.

**Trạng thái:** `OPEN — Chờ phẫu thuật bổ sung trực tiếp vào zen_survival.hpp.`
