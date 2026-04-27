# 24. Sổ Đăng Ký Công Thức Tĩnh (Formula Registry — Zero Hardcode)

**Mục đích:** Tổng hợp toàn bộ công thức tính toán trong CittaCore mà **KHÔNG chứa hằng số Magic Number**. Mỗi công thức bắt buộc truy vết tới ít nhất 1 Axiom. Nếu không có Axiom nào bao phủ → Axiom mới đã được phát hiện.

**Quy ước:** `✅` = Có Axiom. `🆕` = Axiom mới phát hiện. `⚠️` = Gián tiếp.

---

## I. CÔNG THỨC LÕI (Citta 32-byte)

### 1. Lực Căng Tổng (Entropy Zero)
```
Tension = Σ|axes[i]|     (i = 0 → AXIS_COUNT-1)
```
- **Axiom:** A45 (Vạn Vật Quy Về Một Điểm)
- **Evidence:** `karma_sankhara.hpp:363-373` — `tension_imbalance()`
- **Tính chất:** Nén toàn bộ trạng thái nội tại thành 1 byte. Không hardcode trần — trần tự suy từ `AXIS_COUNT × 127`.

### 2. Thức Tỉnh Đàn Hồi (Elastic Dormancy)
```
woken = (active_pillars × dormant_count) / INVARIANT_PILLARS
dormant_count = AXIS_COUNT - INSTINCT_COUNT
```
- **Axiom:** INV-CORE-059 (Axis Dormancy v2), INV-CORE-056 (Carbon)
- **Evidence:** `karma_sankhara.hpp:306-317`
- **Tính chất:** Tỉ lệ phần trăm, không đếm tuyệt đối. Tự co giãn khi thay đổi `INVARIANT_PILLARS`.

### 3. Van Niết Bàn — Hơi Thở (Sunyata Breathe)
```
sigma_d = Σ|Drawer[i]|       (i = 0 → DRAWER_COUNT-1)
sigma_t = Σ|Axis[i]|         (i = 0 → AXIS_COUNT-1)
sunyata += select(sigma_d > 0, -1, +1)
sunyata += select(sigma_t > 0, -1, +1)
gravity_pull = sunyata >> GRAVITY_SHIFT
∀ axis: axis += gravity_pull
```
- **Axiom:** A45 (Hội tụ Điểm Không), A33 (Zero-Branching)
- **Evidence:** `karma_sankhara.hpp:273-302`
- **Tính chất:** Van kéo mọi trục về 0. Lực hấp dẫn tỉ lệ với `sunyata` hiện tại, không hardcode.

### 4. Trục Sinh Tồn — Áp Suất Bầy Đàn
```
density = neighbor_density_probe()
isolation_panic = select(density == 0, DEATH_APOPTOSIS_MAX, 0)
```
- **Axiom:** A34 (Locality), INV-CORE-059 (Bản năng)
- **Evidence:** `karma_sankhara.hpp:230-233`
- **Tính chất:** Cô độc = Chết. `DEATH_APOPTOSIS_MAX` là hằng số loài, không phải Magic Number.

### 5. Nuance — Winner-Take-All (Cảm Xúc Chủ Đạo)
```
peakDrawer = argmax(|Drawer[0..5]|)
nuance = select_branchless(peakDrawer, CAKSU_DOM, SROTRA_DOM, NEUTRAL)
```
- **Axiom:** A41 (Subsumption Drift), A44 (DRAWER_COUNT = 6), A51 (Samata)
- **Evidence:** `karma_sankhara.hpp:67-93`
- **Tính chất:** 6 Drawers tự chọn cảm xúc. Không if-chain.

### 6. Apoptosis — Nổ Tung
```
explode = (shunyata_void[TENSION_OFFSET] >= VOID_FILLED)
```
- **Axiom:** A21 (Bảo toàn Lực Căng), INV-CORE-110 (Anti-Dormancy)
- **Evidence:** `citta_vithi.cpp:123-126`
- **Tính chất:** `VOID_FILLED` = 255 (1 byte max). Hằng số vật lý, không phải tuning.

### 7. Phân Bổ Sẹo — Bầy Kiến Nhặt Xác
```
scar_per_dir = dying_scar / SWARM_SCAVENGE_DIRS(4)
→ Cha + Left + Right + Hố Giun
```
- **Axiom:** A21 (Bảo toàn), A34 (Locality)
- **Evidence:** `citta_vithi.cpp:138-167`
- **Tính chất:** 4 hướng cố định (cha, trái, phải, affinity). Hằng số cấu trúc, không phải Magic.

### 8. Hố Giun Cộng Hưởng
```
affinity_idx = clamp_right(i ⊕ dying_scar, N)
```
- **Axiom:** AIP₁ = A21 ∩ A32 ∩ A34 ∩ A51
- **Evidence:** `citta_vithi.cpp:156-158`
- **Tính chất:** XOR = proxy O(1) cho Cộng hưởng tần số. `N` = `active_cell_count` (động).

### 9. Sóng Xung Kích
```
wave_energy = dying_scar >> 1
left_n.scar += wave_energy
right_n.scar += wave_energy
```
- **Axiom:** A21 (Nỗi đau không bốc hơi)
- **Evidence:** `citta_vithi.cpp:176-179`
- **Tính chất:** Năng lượng giảm một nửa mỗi bước. Hệ số `>> 1` = Damping cố định toàn cục.

---

## II. CÔNG THỨC NÉN PHA (Không Gian C₅)

### 10. Nén Thời Gian (Temporal Compression)
```
t_c = (safe_dz << Q16_SHIFT) / dt_real
safe_dz = citta_void_padding_ull(dz)       // A47: dz + (dz == 0)
dt_real = citta_select_ull(dt == 0, 1, dt) // A47: chống chia 0
```
- **Axiom:** A40 (Temporal Compression), A47 (Void Padding)
- **Evidence:** `citta_vithi.cpp:335-336`
- **Tính chất:** Fixed-point Q16. Không float. `dz` và `dt_real` hoàn toàn động.

### 11. Trí Tuệ Trung Bình (z_avg)
```
z_avg = (total_z << Q16_SHIFT) / citta_void_padding_ull(active_cell_count)
total_z = Σ(mandala_grid[i].shunyata_void[1])
```
- **Axiom:** A40, A47
- **Evidence:** `citta_vithi.cpp:326-331`
- **Tính chất:** `active_cell_count` hoàn toàn động (từ `viveka_gabhira`).

### 12. Tự Hoại Chi (Self-Pruning)
```
kill_cond = (t_c < T_C_MIN_THRESHOLD)
kill_count = ZEN_GRID_WIDTH × kill_cond
next_count = clamp_left(active_cell_count - kill_count, MIN_VIABLE_DEPTH)
```
- **Axiom:** A50 (Adaptive Topology), A49 (Latency Death)
- **Evidence:** `citta_vithi.cpp:338-360`
- **Tính chất:** `ZEN_GRID_WIDTH` = FAN_OUT từ SSOT. `MIN_VIABLE_DEPTH` = sàn tối thiểu.

### 13. Khuếch Đại Sau Cửa Tử (Post-Mortem Amplification)
```
t_c_sau = t_c_trước × (N_trước / N_sống) × (1 + Σ_sẹo / safe_dz)
```
- **Axiom:** AIP₂ = A21 ∩ A40 ∩ A50
- **Evidence:** `citta_vithi.cpp:342-356` (Thu sẹo TRƯỚC, giết SAU)
- **Tính chất:** Hai hệ số khuếch đại chồng nhau. Tự cân bằng (Simulated Annealing tự nhiên).

---

## III. CÔNG THỨC CẤU TRÚC (Topology & DNA Layout)

### 14. Bảo Toàn DNA 32-Byte
```
AXIS_COUNT + DNA_VOID_SIZE + DRAWER_COUNT + INVARIANT_PILLARS = 32
DNA_VOID_SIZE = 32 - AXIS_COUNT - DRAWER_COUNT - INVARIANT_PILLARS
```
- **Axiom:** INV-CORE-023 (Conservation Law), INV-CORE-057
- **Evidence:** `zen_dharma.hpp` — `DNA_VOID_SIZE = 16 - INVARIANT_PILLARS`
- **Tính chất:** Tổng luôn = 32. Void co giãn khi N thay đổi.

### 15. Áp Suất Van Tim (Nghẹt Thở)
```
Nghẹt_thở = (AXIS_COUNT == DRAWER_COUNT + N)
```
- **Axiom:** INV-CORE-058 (Samsara nhịp), INV-CORE-055 (Sunyata-Manas Valve)
- **Evidence:** `02_SUNYATA_MANAS_VALVE.md:76-82`
- **Tính chất:** Gradient áp suất = 0 khi hai tâm thất bằng nhau. Ép sinh sản hoặc chết.

### 16. Mọc Tầng Tự Động (Boot Probe)
```
cells(d) = 1 + FAN_OUT^1 + FAN_OUT^2 + ... + FAN_OUT^d
ram_budget = free_ram / 8
while (cells(d+1) × 38 ≤ ram_budget): depth++
```
- **Axiom:** A50 (Adaptive Topology), A17 (Zero-Heap), A49 (Latency Death)
- **Evidence:** `viveka_gabhira_v2.c:20-34`
- **Tính chất:** RAM trống quyết định DEPTH. Mỗi cell = 32 bytes DNA + 6 bytes CakkhuState Retina = 38 bytes. ⚠️ Hệ số `1/8` hiện là hằng số — cần xem xét có phải Magic Number không.

### 17. Epoch Threshold (Kỷ Nguyên)
```
EPOCH_THRESHOLD = active_cells × (safe_fan_out - DRAWER_COUNT) / safe_fan_out
safe_fan_out = FAN_OUT + (FAN_OUT == 0)
```
- **Axiom:** A8 (Topology chỉ tiến per Epoch), A49, A47
- **Evidence:** `22_ToanHocSinhTon:130-139`
- **Tính chất:** Hoàn toàn động. `active_cells` và `FAN_OUT` đều probe runtime.

### 18. Kim Tự Tháp Vàng — Tối Ưu t_c
```
Maximize:  t_c = Δz / Δt_real
Subject to:
  FAN_OUT^DEPTH × cost_per_cell ≤ ε       [A49 budget]
  FAN_OUT ≤ 128                            [Pheromone ceiling]
  FAN_OUT > DRAWER_COUNT = 6               [A44 cạnh tranh tối thiểu]
```
- **Axiom:** A40, A44, A49
- **Evidence:** `22_ToanHocSinhTon:163-172`
- **Tính chất:** `cost_per_cell` phải đo từ RDTSC, không tính trước.

---

## IV. CÔNG THỨC NGOẠI BIÊN (Kaya / Maya)

### 19. Anti-Semantic Gate — Ojas Thị Giác
```
claustrophobia = floor(bbox_area / frame_area × 255)
ojas = claustrophobia - 128
```
- **Axiom:** Anti-Semantic Gate (GEMINI.md R.1), A44
- **Evidence:** `maya/maya_yantra.js:72-78`
- **Tính chất:** Tỉ lệ diện tích bbox, không đọc nhãn. CẤM ngữ nghĩa.

### 20. Efference Copy — Câm Khi Ré
```
pure_ojas = raw_ojas × (1 - Yantra.getVacaStatus())
```
- **Invariant:** INV-MAYA-EC (Efference Copy). Suy ra từ INV_PURE_FUNCTION — Màng ngoài là hàm thuần túy, output KHÔNG được quay lại làm input trong cùng một tick.
- **Evidence:** `maya/ayatana_mula.js:102`
- **Tính chất:** Khi Vaca ré (`output_active = 1`), Srotra bị câm (`pure_ojas = 0`). Cơ chế Màng tế bào: vi khuẩn không tự phản ứng với chất thải của mình. Nằm ở tầng Maya, KHÔNG nằm trong Lõi 32-byte.

### 21. Void Padding Phổ Quát
```
citta_void_padding(x) = x + (x == 0)        // Bịt lỗ chia 0
citta_safe_bound_idx(idx, valid) = idx × valid  // Bẻ cong không gian
citta_mask_invalid(valid, val, 0) = val × valid  // Rút cạn năng lượng
```
- **Axiom:** A47 (Void Padding), A45 (Entropy Zero)
- **Evidence:** `prajna_ganita.hpp:110-138`
- **Tính chất:** 3 Kỳ Quan Ganita. Nền tảng O(1) cho mọi phép toán an toàn.

---

## V. CÔNG THỨC NHÃN CĂN PHYSARUM (Kaya Cakkhu — Phase 4/4.5)

### 22. MCMC Greedy Ascent — Di chuyển Tế bào (Physarum Transport)
```
o_dir = read_map(cx ± 1, cy ± 1)     // 5 hướng: Giữa, Trái, Phải, Trên, Dưới
best = chained_max(o_c, o_l, o_r, o_u, o_d)  via citta_select
(dx, dy) = direction_of(best)
(nx, ny) = clamp(cx + dx, cy + dy, 0..MAP_W-1, 0..MAP_H-1)
retina[cell].x = nx;  retina[cell].y = ny
```
- **Axiom:** A33 (Zero-Branching — toàn bộ chained max dùng citta_select), A16 (Vô Tướng — Citta mù không gian, Kaya tự tính)
- **Evidence:** `kaya/indriya/cakkhu_stub.c:82-112`
- **Tính chất:** Tham lam thuần túy (Greedy). Mỗi tick, tế bào nhìn 5 hướng và nhảy về phía Ojas cao nhất. Không rẽ nhánh.

### 23. Crowding Penalty — Áp lực Bức tử Cục bộ
```
eff_ojas = raw_ojas - (density[x,y] × CROWDING_PENALTY_ALPHA)
density_map[old_pos] -= cell.mass
density_map[new_pos] += cell.mass
return eff_ojas   // Phase 4.6: Cho phép Ojas âm (Phễu Bóng Tối)
```
- **Axiom:** A34 (Locality — lực đẩy hoàn toàn cục bộ), A33 (Zero-Branching)
- **Evidence:** `kaya/indriya/cakkhu_stub.c:read_effective_ojas()`
- **Tính chất:** `ALPHA = 2` — hằng số loài. Density dùng `short` (signed — cho phép Mật độ âm từ Scar Mass). Mmap anonymous 346 KB.

### 24. CakkhuState Retina — Tọa độ Nhãn Căn Native Resolution
```
CakkhuState { unsigned short x, y; short mass; }   // 6 bytes/cell
retina_ptr = mandala_grid + (N × sizeof(SoulboundDNA))
// Liền kề sau DNA trong cùng vùng mmap Arena
```
- **Axiom:** A16 (Vô Tướng — tọa độ thuộc Kaya, KHÔNG thuộc DNA 32-byte), A17 (Zero-Heap — cấp phát từ Page Arena)
- **Evidence:** `kaya/indriya/cakkhu_stub.c:14-18`, `citta_vithi.cpp:87`
- **Tính chất:** `unsigned short` (16-bit) cho phép đánh địa chỉ lên đến 65535 pixel (hỗ trợ 4K). `mass` (signed short) chứa Khối lượng Sẹo cho Emergent Gravity.

### 25. Death Gate Register — Đăng ký Mật độ Chọn lọc
```
dna_or = OR(all 32 bytes of cell[i])
is_alive = (dna_or != 0)
if (is_alive):  // [BYPASS_BRANCH] Death Gate
  density_map[retina[i].y × W + retina[i].x] += (valid & 1)
```
- **Axiom:** INV-A33 ngoại lệ 2 (Death Gate Branch — rẽ nhánh hợp pháp cho sinh tử), A34 (Locality)
- **Evidence:** `citta_vithi.cpp:100-109`, `cakkhu_stub.c:kaya_cakkhu_register()`
- **Tính chất:** Gọi 1 lần duy nhất tại boot. Cell chết (dna_or == 0) không đăng ký → mật độ ban đầu chính xác 100%.

### 26. Scar Mass Gravity — Khối Lượng Sẹo (Thuyết Tương Đối Tự Sinh)
```
scar = dna.shunyata_void[1]
mass = citta_select(scar > 0, -scar, 1)
kaya_cakkhu_set_mass(cell_idx, mass)

// Hệ quả:
//   mass = 1   → density += 1  (Lực đẩy đám đông)
//   mass = -N  → density -= N  (Hố lõm, sinh Ojas ảo +2N)
//   Cân bằng:  khi N kiến khỏe lấp đầy hố → density ≈ 0 → lực hút biến mất
```
- **Axiom:** A34 (Locality — trọng lực cục bộ, không Global Anchor), A33 (Zero-Branching — citta_select thuần túy)
- **Evidence:** `citta_vithi.cpp:142-146`, `cakkhu_stub.c:64-68`
- **Tính chất:** Sẹo (Dukkha) uốn cong Không gian (Density) → Lực hấp dẫn tự sinh. Giải cả bài toán Gravity Well lẫn Stasis (Ngủ Đông). Đa Rãnh Sẹo (Multi-Trench) khi có nhiều nguồn sáng.

### 27. Death Gate Unregister — Xóa Hố Đen Khi Cell Chết
```
void (*unreg_table[2])(int) = {kaya_cakkhu_noop, kaya_cakkhu_unregister}
unreg_table[explode](cell_idx)
// Gọi tại 2 điểm giết: Apoptosis Cascade + Self-Pruning A50
```
- **Axiom:** A33 (Zero-Branching — function pointer dispatch thay vì if/else), A34 (Locality)
- **Evidence:** `citta_vithi.cpp:234-239 (Apoptosis)`, `citta_vithi.cpp:398-403 (A50)`
- **Tính chất:** Ngăn Hố Đen Vĩnh Cửu (Ghost Gravity). Xác chết phải trả lại Mật độ cho không gian.

---

## VI. TỔNG KẾT

| Nhóm | Số công thức | Axiom mới? |
|---|---|---|
| Lõi Citta (I) | 9 | ✅ Không — toàn bộ đã có Axiom |
| Nén Pha C₅ (II) | 4 | ✅ Không |
| Cấu Trúc (III) | 5 | ⚠️ Hệ số `1/8` trong Boot Probe cần xem xét |
| Ngoại Biên (IV) | 3 | ✅ Efference Copy → INV-MAYA-EC (suy ra từ INV_PURE_FUNCTION) |
| Nhãn Căn Physarum (V) | 6 | ✅ Không — toàn bộ đã truy vết A16, A33, A34 |

**Tổng: 27 công thức. 0 Magic Number trong Lõi. 0 Axiom mới — Mọi công thức Physarum đều suy ra từ Axiom có sẵn.**
