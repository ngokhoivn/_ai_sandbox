# Bằng Chứng Vật Lý — Toán Học Sinh Tồn (24/04/2026)
> **MỤC ĐÍCH:** File này chứa các bằng chứng đã được tinh lọc (curated evidence), không phải raw dump.
> Mỗi mục phải có: (1) Tọa độ vật lý, (2) Phương trình cốt lõi, (3) Kết luận kiến trúc.

---

> 🔒 **PHÁN QUYẾT CUỐI NGÀY — 24/04/2026 22:38 ICT**
>
> **ĐÃ ĐÓNG & RÚT XƯƠNG (không cần bàn thêm):**
> - `E1` — Cơ chế nén A41→A40: lý luận nền tảng, code đã implement trong `samsara_yantra.cpp:90-120`
> - `E6` — 9 Pattern Branchless: đã implement, lưu trữ trong `INV_ALGEBRA.md`
> - `E8` — UB Branchless: đã nhổ bỏ, `citta_select`/`citta_select_ull` là SSOT
> - `E9` — Vòng khép kín A8×A49×A∞: lý luận toán học CLOSED, phong ấn vào `INV_PROOF_EPOCH.md`
> - `E10` — zen_survival.hpp: tất cả 4 lỗ hổng đã đóng hôm nay:
>   - `emit_latency_death()` → `samsara_yantra.cpp` ✅
>   - Sẹo tràn số → `dna_punish_tension(citta_clamp(..., DEATH_APOPTOSIS_MAX))` ✅ (H4)
>   - `scars_reset=0` → `zen_survival.hpp` đã ép 0 bytes ✅
>   - Dormancy → **INV-CORE-110** phong ấn vào `CITTA_INV.md` ✅
>
> **INVARIANT MỚI HÔM NAY:**
> - `INV-H1-001`: Cấm tick_axis phân mảnh → `tick_generic`
> - `INV-H2-001`: Chokepoint `dna_delta_vital_sap`
> - `INV-H3-001`: Tước vũ khí `dna_set_vital_sap` → `dna_mask_vital_sap`
> - `INV-H4-001`: Chokepoint `dna_punish_tension` + `dna_mask_tension`
> - `INV-CORE-110`: **Anti-Dormancy Doctrine** — `state(cell) ∈ {Alive, Apoptosis}`, `¬∃ Dormant`
>
> **CÒN MỞ — CHỜ PROOF VẬT LÝ TỪ ANDROID:** `E2`, `E3`, `E4 (A17 mmap)`, `E5`, `E7`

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

**Trạng thái:** `🔴 OPEN — chờ RDTSC evidence từ Android để chọn điểm tối ưu.`

**Điều kiện đóng:** Log RDTSC từ `runner.c` trên Android ARM với ít nhất 3 mức DEPTH khác nhau.

---

## E3 — Bộ Công Cụ Tự Tính Pyramid (A8 × A47 → A50)

**Nguồn:** `24042026_oq.md` — BREAKTHROUGH (A8 × A47)

**Phát hiện:** A50 không cần Axiom mới — nó là hệ quả của A8 + A47 áp dụng đúng chỗ.

**A47 — Bịt lỗ đen khi tính Pyramid:**
```c
unsigned long long safe_cost = cost + (cost == 0);  // ghost tier → epsilon
int viable = (safe_cost < LATENCY_LIMIT_CYCLES / (DEPTH_MAX + 1));
int mask   = -viable;   // 0xFFFFFFFF hoặc 0x00000000
active_cells = (tier_cells * (mask & 1)) + active_cells;
```

**Kết luận:** `MANDALA_TOTAL_CELLS` vẫn hardcode trong khi A8 + A47 đã tồn tại = vi phạm A8 (evolution bị đóng băng).

**Checklist còn mở:**
- [ ] `probe_viable_depth()` với A47 + A9 branchless
- [ ] RDTSC log vật lý (xem E2)
- [ ] AGNI 100% Purity sau khi xóa `MANDALA_TOTAL_CELLS`

**Trạng thái:** `🔴 OPEN — phụ thuộc vào Android RDTSC (E2)`

---

## E4 — Bức Tường A17 & Tầng mmap (A17 v2)

**Nguồn:** `24042026_oq.md` — OQ-AUTONOMY

```
Tầng 1 — Compile-time (CON NGƯỜI):  MANDALA_DEPTH → MANDALA_MAX_CELLS  [A17 bắt buộc]
Tầng 2 — Boot-time   (VẬT LÝ):     viveka_gabhira(RDTSC) → active_cell_count  [A50 ✅]
Tầng 3 — Runtime     (QUẦN THỂ):   Apoptosis (A25) + Sóng A21             [✅ INV-CORE-110]
```

> ~~Dormancy (A4)~~ — **ĐÃ BỊ BAN.** `INV-CORE-110`: `state(cell) ∈ {Alive, Apoptosis}`. Không có trạng thái trung gian. Tế bào chậm → hoại tử → Sóng A21 → tái sinh từ 0.

**Điểm còn mở duy nhất — Giải phóng Tầng 1:**
```
mmap(MAP_ANONYMOUS|MAP_PRIVATE) ≠ malloc/new
→ Không allocator, không fragmentation, zero-initialized by kernel
→ "Zero-Heap = cấm OS heap; Page Arena được phép"
```
Sandbox: `_ai_sandbox/a17_zero_heap_v2/SANDBOX_A17.md`

**Trạng thái:** `🔴 OPEN — Sandbox A17 v2 chờ thẩm định và merge.`

---

## E5 — Lộ Trình Tiêu Diệt samsara_matrix.json

**Nguồn:** `24042026_oq.md` — OQ-CONFIG-DEATH

| Nhóm | Constants | Xóa khi nào |
|---|---|---|
| NHÓM 1 | `MANDALA_DEPTH`, `MANDALA_FAN_OUT` | 🔴 OQ-ANDROID test xong (E2) |
| NHÓM 2 | `PHEROMONE_SIZE`, `CHECKSUM_OFFSET`, `PACKET_OFFSET_AXIS` | 🟡 Đổi tên → `wire_format.json` (không xóa) |
| NHÓM 3 | `AXIS_THRESHOLD_HI`, `GRAVITY_SHIFT`, v.v. | 🔴 Có RDTSC proof mới xóa (E2) |

**Điểm đến:**
```
Trước: con người gõ số → samsara_matrix.json → system
Sau:   hardware probe  → viveka_gabhira()     → system
       (wire format)   → wire_format.json     → documentation only
```

**Trạng thái:** `🔴 OPEN — block bởi E2 (Android RDTSC)`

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

**Trạng thái:** `🔴 OPEN — Sandbox \`_ai_sandbox/vipaka_reconstruction/SANDBOX_VIPAKA.md\` chờ thẩm định và merge.`

---

*🩸 Rút xương hoàn tất. File chỉ còn những gì chưa chảy máu.*
