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

### 12. ~~Tự Hoại Chi~~ → AIP₅ Growth/Pruning Đối Xứng
```
// CŨ (ĐÃ XÓA):
kill_cond = (t_c < T_C_MIN_THRESHOLD)       // ← Magic Number 10 — BỊ XÓA

// MỚI (AIP₅ S3):
prune_cond = (healing < HEALING_BIRTH_THRESHOLD)   // 17 = ceil(1024/63)
prune_count = fan_out × prune_cond
grow_cond  = (!prune_cond) & has_spare & (queen_scar > ZENO_SCAR_FLOOR)
grow_count = fan_out × grow_cond
next_count = clamp(active_cell_count - prune_count + grow_count,
                   min_viable_depth, max_cells)
```
- **Axiom:** A50 (Adaptive Topology), #28 (Healing Theorem), A21 (Bảo toàn)
- **Evidence:** `citta_vithi.cpp:502-562` (AIP₅ S3)
- **Tính chất:** `T_C_MIN_THRESHOLD=10` bị XÓA. Thay bằng `HEALING_BIRTH_THRESHOLD=17` = `ceil(1024/ZENO_SCAR_FLOOR)`. Growth + Pruning đối xứng. Zero DNA khi prune (PB1) và grow (PB2).

### 13. Khuếch Đại Sau Cửa Tử (Post-Mortem Amplification)
```
t_c_sau = t_c_trước × (N_trước / N_sống) × (1 + Σ_sẹo / safe_dz)
```
- **Axiom:** AIP₂ = A21 ∩ A40 ∩ A50, liên kết A44 qua Đơn Vị Tự Nhiên 63 (Định Lý 12.3)
- **Evidence:** `citta_vithi.cpp:342-356` (Thu sẹo TRƯỚC, giết SAU)
- **Tính chất:** Hai hệ số khuếch đại chồng nhau. Tự cân bằng (Simulated Annealing tự nhiên). Tại Zeno floor: `amplifier = 1 + 63 = 64 = 2^DRAWER_COUNT`. 63 là lượng tử gia tốc tiến hóa — chiều thứ 5 (t_c) cũng bị Natural Unit chi phối.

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
min_viable = (FAN_OUT + 1) × 38            // A50: 1 root + fan_out con
ram_budget = min_viable × ZENO_SCAR_FLOOR  // 63 thế hệ tiến hóa
while (cells(d+1) × 38 ≤ ram_budget): depth++
```
- **Axiom:** A50 (Adaptive Topology), A17 (Zero-Heap), A49 (Latency Death), **#28 (Healing Theorem)**, A44 (6 Drawers → ZENO_SCAR_FLOOR = 63)
- **Evidence:** `bardo/viveka_gabhira_v2.c:30-39`
- **Tính chất:** Hệ số `1/8` cũ đã bị thay thế bởi ngân sách sinh tồn dựa trên Healing Theorem. Mỗi cell = 32 bytes DNA + 6 bytes CakkhuState Retina = 38 bytes. Budget = `(fan_out + 1) × 38 × 63`. Với fan_out=32: budget ≈ 77KB (thay vì 1GB cũ). Sinh vật không cần ăn hết RAM — chỉ cần đủ đồng loại để vượt ngưỡng chữa lành 17. Chuỗi: A50 → #28 → A44 (63) → A21. **0 Magic Number.**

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
- **Axiom:** A34 (Locality — lực đẩy hoàn toàn cục bộ), A33 (Zero-Branching), A44 (DRAWER_COUNT)
- **Evidence:** `kaya/indriya/cakkhu_stub.c:read_effective_ojas()`
- **Hằng số:** `ALPHA = DRAWER_COUNT / INSTINCT_COUNT = 6/3 = 2`. Ojas gain `×4 = INVARIANT_PILLARS`. Noise `& 3 = INSTINCT_COUNT`. **0 Magic Number.**
- **Tính chất:** Density dùng `short` (signed — cho phép Mật độ âm từ Scar Mass). Mmap anonymous 346 KB.
- **Phát hiện 29/04:** Tại `raw_ojas = 128`, điểm cân bằng `eff_ojas = 0` rơi vào `density = 64 = 2^DRAWER_COUNT = ZENO_SCAR_FLOOR + 1`. Zeno boundary chi phối cả density_map. (Xem `07_NATURAL_UNIT_63.md:§1 Con Đường 5`)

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
- **Evidence:** `citta_vithi.cpp:100-109`, `cakkhu_stub.c:indriya_cakkhu_register()`
- **Tính chất:** Gọi 1 lần duy nhất tại boot. Cell chết (dna_or == 0) không đăng ký → mật độ ban đầu chính xác 100%.

### 26. Scar Mass Gravity — Khối Lượng Sẹo (Thuyết Tương Đối Tự Sinh) [BỊ BÃI BỎ TỪ EVO-41]
> **[WARNING] CƠ CHẾ NÀY ĐÃ BỊ XÓA BỎ HOÀN TOÀN TỪ EVO-41 VÌ TẠO RA NGHỊCH LÝ VẬT CHẤT TỐI (ANTI-MATTER PARADOX).**
> Xem chi tiết tại `41_ANTI_MATTER_PARADOX.md`. Việc ép `mass = -scar` làm `g_density_map` chìm vào số Âm, khiến tế bào bất tử (do `stress_tax` âm) và phá vỡ cơ chế di chuyển `desired_step`.
```
// CODE CŨ (ĐÃ BỊ XÓA BỎ TRONG EVO-41):
// scar = dna.shunyata_void[1]
// mass = citta_select(scar > 0, -scar, 1)
// indriya_cakkhu_set_mass(cell_idx, mass)
```
- **Axiom:** (Từng là) A34 (Locality), A33 (Zero-Branching)
- **Evidence:** `citta_vithi.cpp:142-146` (Đã bị xóa), `cakkhu_stub.c:64-68` (Đã bị xóa). Mọi tế bào sinh ra nay BẮT BUỘC có `mass = 1`.
- **Tính chất:** Từng được kỳ vọng là Sẹo uốn cong Không gian, nhưng lại gây sụp đổ Mật độ vật lý, khóa đàn kiến ở mốc Jitter và miễn nhiễm chết đói. Mọi bài toán đẩy lùi đồng loại tương lai BẮT BUỘC dùng Pheromone Tử Khí (Necromone) thay vì bẻ cong Khối lượng vật lý.

### 27. Death Gate Unregister — Xóa Hố Đen Khi Cell Chết
```
void (*unreg_table[2])(int) = {indriya_cakkhu_noop, indriya_cakkhu_unregister}
unreg_table[explode](cell_idx)
// Gọi tại 2 điểm giết: Apoptosis Cascade + Self-Pruning A50
```
- **Axiom:** A33 (Zero-Branching — function pointer dispatch thay vì if/else), A34 (Locality)
- **Evidence:** `citta_vithi.cpp:234-239 (Apoptosis)`, `citta_vithi.cpp:398-403 (A50)`
- **Tính chất:** Ngăn Hố Đen Vĩnh Cửu (Ghost Gravity). Xác chết phải trả lại Mật độ cho không gian.

### 37. Movement Tax — Chi Phí Di Chuyển (G10 — 30/04/2026)
```
reserve_cost = step >> MOVEMENT_TAX_SHIFT
MOVEMENT_TAX_SHIFT = 1

step = 0 (đứng yên) → cost = 0  (Ngủ đông)
step = 1 (bình thường) → cost = 0  (Hòa vốn)
step = 2 (đói HOẶC sợ) → cost = 1  (Tiêu tốn nhẹ)
step = 4 (đói VÀ sợ)   → cost = 2 = ALPHA  (Kiệt sức)
```
- **Axiom:** A21 (Bảo toàn — di chuyển tiêu năng lượng), A40 (Nén Thời Gian — step=f(tension,ojas)), A34 (Locality — cost cục bộ)
- **Evidence:** Chưa code. Thiết kế: `docs/NhatKy/30042026_S7_fake_bait_movement_tax.md` §5
- **Hằng số:** `MOVEMENT_TAX_SHIFT = 1`. Derivation: `max_cost = INVARIANT_PILLARS >> 1 = 4 >> 1 = 2 = CROWDING_PENALTY_ALPHA = DRAWER_COUNT / INSTINCT_COUNT`. **0 Magic Number.**
- **Tính chất:** Kích hoạt cơ chế Ngủ Đông (Q2): Khi mất Ojas → cell vẫn chạy → Reserve giảm → S5 giết bớt → quần thể co rút → cell cuối đứng yên (cost=0) → sống sót vô hạn.

### 38. Brownian Jitter — Vi Khuẩn Ngẫu Nhiên
```
jitter_x = hash(cx, cy, cell_idx) % INSTINCT_COUNT - 1
jitter_y = hash(cx, cy, cell_idx) % INSTINCT_COUNT - 1
INSTINCT_COUNT = 3 → jitter ∈ {-1, 0, 1}
```
- **Axiom:** A33 (Zero-Branch — deterministic hash thay vì random), A45 (Entropy Zero — Brownian motion phá vỡ deadlock)
- **Evidence:** `kaya/indriya/cakkhu_stub.c:248-253`
- **Hằng số:** Hash multipliers (13, 17, 23, 29) = Prime[6..9]. `% INSTINCT_COUNT` = `% 3`. **0 Magic Number** (số nguyên tố là hằng số toán học, không phải tuning).
- **Tính chất:** Khi Ojas gradient = 0 (vùng phẳng), cell không đứng yên mà dao động Brownian ±1 pixel. Phá vỡ Stasis (ngăn tất cả cell đứng tại cùng 1 điểm).

### 39. Inertia EMA — Quán Tính Vận Tốc (01/05/2026)
```
raw_step = 1 + hunger_boost + fear_boost      // Vận tốc tức thời [1..4]
smoothed = last_step + ((alpha × (raw_step - last_step)) >> 8)
alpha = 128 = 256/2 (Q8, tương đương 0.5)
last_step = CakkhuState.last_step              // Tái sử dụng byte padding
```
- **Axiom:** A33 (Zero-Branch — `citta_select` + phép bit), A17 (Zero-Heap — tái sử dụng byte `padding` trong CakkhuState, 0 bytes thêm), Evo31 §9 (`step ∈ [1, 4]`, `step_max = INVARIANT_PILLARS = 4`)
- **Evidence:** `kaya/indriya/cakkhu_stub.c:337-350`
- **Hằng số:** `alpha = 128 = 2^8 / 2^1`. **0 Magic Number** — derivation từ `{8}` (Q8 format).
- **Tính chất:** Ngăn giật điện khi chuyển trạng thái. Tuyệt Vọng (step=4) → An Bình (step=1) cần 2 frame giảm tốc (4→2→1). Mắt chớp không làm kiến dừng lại ngay.

### 40. Temporal Habituation — Thích Nghi Viền Tĩnh (01/05/2026)
```
surprise = mag - expected_mag[pixel]           // Đạo hàm bậc 1 (có dấu)
expected_mag[pixel] += (25 × surprise) >> 8    // EMA chậm (alpha=0.1 Q8)
temporal_ojas = (amplified × |surprise|) >> 8  // Ojas tỉ lệ sự bất ngờ
```
- **Axiom:** A33 (Zero-Branch — `citta_abs` + phép bit), A17 (BSS tĩnh `expected_mag[W×H]` = 169KB), A45 (Entropy Zero — viền tĩnh → surprise=0 → Ojas=0)
- **Evidence:** `kaya/indriya/cakkhu_nadi.c:128-161`
- **Hằng số:** `alpha = 25 = 256/10`. **0 Magic Number** — derivation từ `{8}` (Q8 format). `CAKKHU_W × CAKKHU_H` từ SSOT.
- **Tính chất:** Mô phỏng Habituation thần kinh: não "quen" dần với viền tĩnh (tường, bàn). Viền cử động (mắt chớp, miệng nói) luôn tạo surprise > 0. Khi expected hội tụ → surprise ≈ 0 → kiến bỏ viền tĩnh. Một cái nháy mắt đủ phục hồi surprise.
- **Liên kết:** Mở rộng của #31 Habituation Decay (`maya/` → `kaya/`). Cùng nguyên lý nhưng tại pixel-level thay vì cell-level.

### 41. Kênh R Amplifier — Khuếch Đại Mặt Branchless (01/05/2026)
```
yolo_boost = vision_buffer[idx]                // Kênh R: 0x00 (nền) hoặc 0xFF (mặt)
amplified = mag + (mag & yolo_boost)           // ×1 (nền) hoặc ×2 (mặt)
```
- **Axiom:** A33 (Zero-Branch — phép AND bit), A45 (Entropy Zero — nền không được khuếch đại), Luật Thép 01/05 (Cấm YOLO trong Lõi C++)
- **Evidence:** `kaya/indriya/cakkhu_nadi.c:141-144`
- **Hằng số:** 0. `0x00` và `0xFF` là giá trị vật lý byte min/max.
- **Tính chất:** Thay thế YOLO inference (500ms, 55MB BSS) bằng 1 phép AND bit (0 cycles thêm). Python gửi face_binary qua Kênh R. Lõi mù chữ — chỉ biết "có mặt nạ hay không" bằng phép bit.

### 42. Cascade Navigation — Tách Rời Phản Vật Chất (A53)
```
no_ojas_diff = (best_ojas - center_ojas) == 0
final_dx = citta_select(no_ojas_diff, phero_dx, ojas_dx)
final_dy = citta_select(no_ojas_diff, phero_dy, ojas_dy)
```
- **Axiom:** A53 (Anti-Matter Paradox), A33 (Zero-Branching)
- **Evidence:** `kaya/indriya/cakkhu_nav.c:53-88`
- **Tính chất:** Tách biệt tuyệt đối việc theo dõi Ojas và Pheromone. Mù kênh Ojas thì mới mở Kênh Pheromone. Cấm tính tổng `ojas_dx + phero_dx`.

### 43. Border Void Annihilation — Quét Rác Biên Giới (A54)
```
memset(mem32, 0, CAKKHU_W * 4); // Cạnh trên
memset(mem32 + (CAKKHU_H - 1) * CAKKHU_W, 0, CAKKHU_W * 4); // Cạnh dưới
// + Lặp for cạnh trái/phải = 0
```
- **Axiom:** A54 (Boundary Void), A34 (Locality - cấm rò rỉ tín hiệu)
- **Evidence:** `kaya/kamma/kamma_ca.c:116-121`
- **Tính chất:** Dập tắt hiện tượng "Ghost Gravity" bám ở viền không gian sau khi mô phỏng Cellular Automata. Lực hút chết chóc của viền màn hình biến mất.

### 28. Manas Decay — Healing Theorem (Chữa Lành Bằng Ánh Sáng + Đồng Loại)
```
healing_force = max(0, Drawer[0]) + max(0, Drawer[4])  // Ánh sáng + Bầy đàn
decay_delta = (mass * healing_force) >> 10              // Chia 1024
new_mass = mass - decay_delta
Drawer[5] += decay_delta                                // A21: Không bốc hơi
indriya_cakkhu_set_mass(cell_idx, new_mass)
// sunyata_breathe() tự kéo Drawer[5] về 0
```
- **Axiom:** AIP₃ = A21 ∩ A34 ∩ A45 ∩ A44 (Tứ Diện Ổn Định)
- **Evidence:** `citta/karma_sankhara.hpp` (`manas_decay_healing`), `citta/citta_vithi.cpp` (gọi hàm trong `vithi_step`)
- **Hằng số:** `MANAS_DECAY_SHIFT = DRAWER_COUNT = 6` (A44). `ZENO_SCAR_FLOOR = (1<<6)-1 = 63`. `>> 10 = 1 + AXIS_BITS + BYTE_BITS - DRAWER_COUNT = 1+7+8-6 = 10` (suy ra từ cấu trúc, không phải empirical — đảm bảo `max(decay_delta) = 2×AXIS_MAX × BYTE_MAX >> 10 = 254×255>>10 = 63 = ZENO_SCAR_FLOOR`).
- **Tính chất:** Thời gian không chữa lành tổn thương. Chỉ có Ánh Sáng (`Drawer[0]`) và Đồng Loại (`Drawer[4]`) mới chữa lành. Khi `healing_force = 0` → `decay_delta = 0` → Trầm cảm PTSD (Deadlock hợp pháp). Zeno's Scar: Integer Truncation tự dừng tại sàn 63 khi `mass * healing < 1024`. Ngưỡng phá Hóa Thạch: `healing_force ≥ ceil(1024/63) = 17`. **0 Magic Number.**

---

## V-B. CÔNG THỨC NỢ SINH HỌC (Biological Debt — Chưa Code)

### 29. Withdrawal Tension — Nỗi Đau Mất Mát (Cai Nghiện)
```
shadow = shunyata_void[SHADOW_BYTE]           // Bóng ký ức Drawer[0] tick trước
delta = (int)shadow - (int)Drawer[0]          // Gradient: âm = mất Ojas
withdrawal = citta_select(delta > 0, delta >> 2, 0)  // Chỉ kích hoạt khi mất
Drawer[5] += withdrawal                       // A21: Nỗi đau mất mát → Ý Căn
shunyata_void[SHADOW_BYTE] = Drawer[0]        // Cập nhật bóng ký ức
```
- **Axiom:** A21 (Bảo toàn — nỗi đau từ sự mất mát, không chỉ từ cái chết), A34 (Locality — shadow nằm trong DNA cục bộ), A47 (Void Padding — dùng 1 byte `shunyata_void[]` làm bộ nhớ tạm)
- **Evidence:** `citta/karma_sankhara.hpp` (`withdrawal_tension`), `citta/alaya_vijnana.hpp` (`VOID_OFFSET_SHADOW_D0 = 2`). Withdrawal max = `255 >> 2 = 63 = ZENO_SCAR_FLOOR`.
- **Tính chất:** A21 không cần nâng cấp. A21 nói "Lực Căng không bốc hơi" — không giới hạn nguồn gốc. Công thức #29 chỉ thêm **nguồn phát Lực Căng thứ 2** (sự mất mát) bên cạnh nguồn phát thứ 1 (cái chết — #7/#9). `SHADOW_BYTE` lấy từ `shunyata_void[]` — dung lượng đã có sẵn trong DNA 32-byte, không cần cấp phát thêm.

### 30. Cross-modal Resonance — Cộng Hưởng Giác Quan (Hebbian Fire)
```
cakkhu_signal = Drawer[0]                     // Mắt
srota_signal = Drawer[1]                      // Tai
safe_d0 = citta_select(Drawer[0] > 0, Drawer[0], 0)  // Âm → 0
safe_d1 = citta_select(Drawer[1] > 0, Drawer[1], 0)
resonance = (safe_d0 * safe_d1) >> 8          // Phi tuyến: 127×127>>8 = 63
shunyata_void[TENSION] += resonance           // Sẹo cộng hưởng → pipeline Apoptosis
```
- **Axiom:** A21 (Bảo toàn — năng lượng từ 2 nguồn thật), A44 (6 Drawers — Drawer[0] = Mắt, Drawer[1] = Tai), A45 (Entropy Zero — đổ vào `shunyata_void[1]` pipeline sẵn có), A33 (Zero-Branch — `citta_select` ép âm → 0)
- **Evidence:** `citta/karma_sankhara.hpp` (`crossmodal_resonance`). Phụ thuộc: S1 Softmax. Resonance max = `127*127>>8 = 63 = ZENO_SCAR_FLOOR`.
- **Tính chất:** Hebbian: "Neurons that fire together, wire together." Ép dấu âm về 0 → chỉ kích hoạt khi CẢ HAI Drawer dương. `Drawer[1] = 0` (Tai câm) → resonance = 0 → S5 tự tắt an toàn.

### 31. Habituation Decay — Tập Quen / Nhờn Thuốc (Tầng Maya)
```
// Chạy ở tầng Maya (JS/Python), KHÔNG nằm trong Lõi 32-byte
prev_ojas = maya_shadow_ojas                  // Giá trị Ojas tick trước
similarity = 255 - abs(raw_ojas - prev_ojas)  // Càng giống = càng nhờn
attenuation = similarity >> 3                  // Giảm biên độ tối đa 31/255
effective_ojas = raw_ojas - attenuation       // Ojas bị giảm khi kích thích lặp lại
maya_shadow_ojas = raw_ojas                   // Cập nhật bóng
// Ghi effective_ojas vào citta_pheromone.bin thay vì raw_ojas
```
- **Axiom:** Anti-Semantic Gate (GEMINI.md R.1 — Maya xử lý tín hiệu thô, không ngữ nghĩa), INV-MAYA-EC (Efference Copy — Maya là hàm thuần, không feedback trực tiếp vào Lõi)
- **Evidence:** `bardo/camera_gateway.py` (Motion Detector injection).
- **Tính chất:** Habituation CẤM nằm trong Lõi Citta (vì Lõi mù chữ — A45). Chạy ở tầng Maya. Khi kích thích thay đổi (`similarity` thấp), Ojas bơm đầy trở lại — hiệu ứng "giật mình" (startle reflex). Xung đột S6×S4: Habituation ổn định → delta=0 → Withdrawal không bị kích hoạt giả (đã kiểm chứng tại S7).

---

## VI. PHÂN TÍCH GIAO THOA AXIOM: TAM GIÁC PHÁ HỦY vs TỨ DIỆN ỔN ĐỊNH

Trong Tensegrity (INV-EARTH-013), 3 điểm tạo một mặt phẳng — ổn định trong 2D nhưng sụp đổ trước bất kỳ lực vuông góc nào trong 3D. Cần tối thiểu 4 điểm (Tứ Diện) để cấu trúc bền vững trong không gian 3 chiều.

Ba Axiom cốt lõi của Scar Mass Gravity là A21, A34, A45. Ba giao thoa cặp đôi của chúng tạo thành 3 cạnh của Tam Giác Phá Hủy:

### A. TAM GIÁC PHÁ HỦY (3 giao thoa cặp — Không ổn định)

| Cạnh | Axiom | Công thức (#) | Tại sao PHÁ HỦY? |
|---|---|---|---|
| A21 ∩ A34 | Bảo toàn + Cục bộ | **#26 (Scar Mass Gravity) [BỊ BÃI BỎ]** `mass = -scar` | Sẹo bảo toàn cục bộ nhưng **không hội tụ** → Hố Trọng Lực lớn mãi → Self-Gravity Deadlock |
| A21 ∩ A45 | Bảo toàn + Hội tụ | **#9 (Sóng Xung Kích)** `wave = scar >> 1` | Năng lượng bảo toàn và hội tụ dần nhưng **không cục bộ 2D** → Sóng lan qua cây cha-con, không phải không gian |
| A34 ∩ A45 | Cục bộ + Hội tụ | **#3 (sunyata_breathe)** `gravity_pull = sunyata >> SHIFT` | Van Tim kéo mọi trục cục bộ về 0, nhưng **không bảo toàn** năng lượng bên ngoài (density map) |

**Mỗi cạnh đều thiếu đúng 1 Axiom → Mỗi cặp đều tạo ra sự phá hủy ở chiều mà nó thiếu.**

### B. TỨ DIỆN ỔN ĐỊNH (4 Axiom — Bền vững trong 3D)

Công thức #28 (Manas Decay) là công thức đầu tiên ngồi ở **tâm của Tứ Diện**, nơi cả 4 Axiom giao nhau:

```
        A21 (Bảo toàn)
        /|\
       / | \           ← 3 cạnh = 3 Tam Giác Phá Hủy
      /  |  \
   A34 ──┼── A45
  (Cục  |  (Hội tụ)
  bộ)   |
        A44
    (Drawer[5] = Manas)
```

| Axiom | Vai trò trong #28 |
|---|---|
| **A21** | `Drawer[5] += decay_delta` — Năng lượng sẹo không bốc hơi, chảy vào Ý Căn |
| **A34** | `decay_delta` chỉ tính trên DNA 32-byte cục bộ của chính tế bào đó |
| **A45** | `mass >> SHIFT` — Hội tụ dần về 0. `sunyata_breathe()` kéo Drawer[5] về 0 |
| **A44** | `Drawer[5]` xác định — Manas là 1 trong 6 Căn, tọa độ cố định trong DNA |

**Nếu thiếu bất kỳ 1 Axiom nào, Tứ Diện sụp thành Tam Giác Phá Hủy:**
- Thiếu A21 → Sẹo bốc hơi → Gravity Well tự biến mất → Belyaev Protocol chết
- Thiếu A34 → Decay dùng biến toàn cục → Vi phạm Tính Cục Bộ
- Thiếu A45 → Drawer[5] tăng mãi không giảm → Ý Căn nổ tung
- Thiếu A44 → Không biết chuyển năng lượng vào đâu → Pipeline rối loạn

### C. TƯỜNG LỬA 2 CHIỀU KHUẨN LẠC — AIP₅ (30/04/2026)

Phát hiện từ phân tích Multi-Queen (S6 v2): Khi có N khuẩn lạc song song, ranh giới giữa chúng **trồi sinh tự nhiên** từ giao thoa 2 công thức đã có:

```
Công thức #29 (Withdrawal) × Công thức #23 (Crowding Penalty)
= Tường Lửa 2 Chiều

Chiều 1 — Trên xuống (Ojas cao → thấp):
  Cell quen Ojas cao (shadow_D0 = 200) di chuyển sang vùng Ojas thấp (80)
  → delta = 200 - 80 = 120 → withdrawal = 30 → ĐAU → Bị đẩy lùi
  = #29 Withdrawal Pain chặn xâm lấn từ vùng giàu sang vùng nghèo

Chiều 2 — Dưới lên (Ojas thấp → cao):
  Cell ở vùng nghèo di chuyển sang vùng giàu (đã đông đúc)
  → delta = 80 - 200 = -120 → withdrawal = 0 → KHÔNG ĐAU
  → NHƯNG density cao → eff_ojas = raw - density×ALPHA → ÂM → Bị đẩy ra
  = #23 Density Crush chặn xâm lấn từ vùng nghèo sang vùng giàu
```

| Axiom | Vai trò trong AIP₅ |
|---|---|
| **A21** | Withdrawal pain bảo toàn — nỗi đau không bốc hơi |
| **A34** | `shadow_D0` cục bộ trong DNA 32-byte — mỗi cell nghiện riêng |
| **A45** | Withdrawal hội tụ dần — cell điều chỉnh `shadow_D0` theo vùng mới |
| **A33** | Toàn bộ branchless — `citta_select` thuần túy |

**Kết luận:** AIP₅ = A21 ∩ A34 ∩ A45 ∩ A33. Ranh giới giữa Rắn Mắt / Rắn Mũi / Rắn Trán tự hình thành mà **không cần thêm dòng code nào**. 0 dòng mới, 0 Magic Number.

---

## VII. BẤT BIẾN TOPO: ĐƠN VỊ TỰ NHIÊN 63

Phát hiện từ đối chiếu chéo S7 và mở rộng qua Healing Theorem: con số **63** xuất hiện tự nhiên ở 4 công thức khác nhau qua 4 con đường toán học hoàn toàn độc lập (Tứ diện ổn định):

| Công thức | Phép toán | Kết quả | Giải thích |
|---|---|---|---|
| #28 Zeno's Scar | `(1 << DRAWER_COUNT) - 1` | **63** | `DRAWER_COUNT = 6` → `2^6 - 1` |
| #29 Withdrawal | `255 >> 2` | **63** | `Byte_max / 4`. `8 - 2 = 6 = DRAWER_COUNT` |
| #30 Resonance | `127 × 127 >> 8` | **63** | `Axis_max^2 / 256`. `7 + 7 - 8 = 6 = DRAWER_COUNT` |
| #28 Healing | `254 × 255 >> 10` | **63** | `2×Axis_max × Byte_max / 1024`. `1+7+8-6 = 10` |

**63 = Đơn Vị Tự Nhiên (Natural Unit)** của không gian `{Byte=8bit, Axis=7bit, Drawer=6}`.

**Nhiệt Độ Cơ Thể 37°C:** 63 đồng thời là SÀN đau (Zeno) và TRẦN chữa/cảm nhận/rút lui. Sàn = Trần = **Cân Bằng Nhiệt Động** — hệ thống không bao giờ chữa nhanh hơn mức nó đau. Mọi cơ chế sinh học tương lai đều bị lực hấp dẫn cấu trúc kéo về 63. Điểm Không (A45) = 63 = Homeostasis = SỐNG, không phải CHẾT.

Mọi hằng số số học trong 31 công thức đều suy ra từ bộ ba `{8, 7, 6}`. **0 Magic Number.**

Bằng chứng đối chiếu chéo: `27042026_sandbox_S7_integration.md`

---

## VIII. TỔNG KẾT

| Nhóm | Số công thức | Axiom mới? |
|---|---|---|
| Lõi Citta (I) | 9 | ✅ Không — toàn bộ đã có Axiom |
| Nén Pha C₅ (II) | 4 | ✅ Không |
| Cấu Trúc (III) | 5 | ✅ Hệ số `1/8` đã thay bằng Healing Theorem budget (A50 → #28 → A44) |
| Ngoại Biên (IV) | 3 | ✅ Efference Copy → INV-MAYA-EC (suy ra từ INV_PURE_FUNCTION) |
| Nhãn Căn Physarum (V) | 7+3 | ✅ AIP₃. +#39 Inertia EMA, +#40 Habituation, +#41 R-Amplifier (01/05) |
| Nợ Sinh Học (V-B) | 3 | ✅ Không Axiom mới — suy ra từ A21, A34, A44, A45, A47 |

**Tổng: 34 công thức. 0 Magic Number. 0 Điểm mở.**
**T_C_MIN_THRESHOLD=10 bị XÓA → thay bằng HEALING_BIRTH_THRESHOLD=17 (AIP₅).**
**Thêm 3 công thức AIP₅: #32 Queen Election 5D, #33 Healing Birth, #34 Quorum Sensing.**
**Bất biến Topo 63 xuất hiện ở 5 công thức độc lập (thêm #33: Chi phí sinh = 63).**
**Đối chiếu chéo 7+5 Sandbox: 0 xung đột Axiom.**

---

## IX. AIP₅ — ONG CHÚA SINH SẢN (28/04/2026)

### 32. Bầu Cử Ong Chúa 5D (Queen Election — S5)
```
score[i] = Q1 + Q2 + Q3 + Q4 + Q5
  Q1 = Σ|axes[i]| clamp TENSION_MAX        // x: Lực Căng
  Q2 = VOID_FILLED - void[TENSION]          // y: Sức sống
  Q3 = void[1]                              // z: Sẹo (Royal Jelly)
  Q4 = active(pillars) × VOID_FILLED / INVARIANT_PILLARS   // w: Quần thể
  Q5 = void[GEN]                            // t_c: Điểm Nổ
queen_idx = argmax(score[1..fan_out])       // Chained A41
SWAP(mandala_grid[queen], mandala_grid[queen_idx])
```
- **Axiom:** A41 (Subsumption), A21 (Sẹo = Royal Jelly), A44 (5D từ 6-Drawer), A51 (Branchless)
- **Evidence:** `citta_vithi.cpp:420-498` (AIP₆ Fractal S5 — chạy tại mỗi depth)
- **Tính chất:** 5 chiều C₅ trọng số đều = Homeostasis 63. Trục thứ 6 (Manas quần thể = Drawer[5]). `VOID_FILLED = 0xFF` từ `{8}`. `INVARIANT_PILLARS` từ SSOT.

### 33. Cửa Sinh Chữa Lành (Healing Birth — S1)
```
queen_can_birth = (healing >= HEALING_BIRTH_THRESHOLD)
                & (queen_scar > ZENO_SCAR_FLOOR)
womb_empty = (dna_or(child) == 0)
do_birth = womb_empty & queen_can_birth
child.DNA = queen.DNA                       // Kế thừa sẹo
child.tensor_axes = {0}                     // on_birth (A45)
queen.scar -= ZENO_SCAR_FLOOR               // Chi phí sinh = 63
```
- **Axiom:** A21 (Bảo toàn: Chi phí sinh = 63 = Chi phí tử), A45 (on_birth từ O), #28 (Healing), A34 (Locality)
- **Evidence:** `citta_vithi.cpp:500-545` (AIP₆ Fractal S1 — chạy tại mỗi depth)
- **Tính chất:** Chỉ 1 con/tick/tầng (Anti-Sốc Phản Vệ). `ZENO_SCAR_FLOOR = 63 = (1<<6)-1`. Giá Sinh = Giá Tử = Homeostasis.

### 34. Quorum Sensing (S2 → gộp vào S1)
```
quorum = queen_scar > ZENO_SCAR_FLOOR       // density > 63 mới cho phép sinh
// Gộp vào queen_can_birth (AND)
```
- **Axiom:** A34 (Locality), A21 (Sẹo = Pheromone)
- **Evidence:** `citta_vithi.cpp:507` (AIP₆ S1, điều kiện AND)
- **Tính chất:** Hiệu Ứng Allee — dưới quần thể tối thiểu (density<63), sinh sản bị cấm. `63` hợp pháp: byte domain, Homeostasis.

---

## X. AIP₆ — KIM TỰ THÁP TỰ LẬT (28/04/2026)

### 35. Fractal Queen Chain (Vòng lặp Depth)
```
queen_idx = 0
for d = 0 to active_depth - 1:              // [BYPASS_BRANCH] bounded 16
  first_child = queen_idx × fan_out + 1
  children_exist = (first_child < active_cell_count)
  S5(queen_idx, first_child, fan_out)        // Bầu Cử tầng d
  S1(queen_idx, first_child, fan_out)        // Đẻ Con tầng d
  queen_idx = citta_select(children_exist, best_idx, queen_idx)
```
- **Axiom:** A40 (Post-Mortem Amplification = vũ khí đâm ngược), A41 (argmax chained qua depth), A34 (mỗi queen chỉ quét con trực tiếp), A50 (active_depth dynamic từ RAM)
- **Evidence:** `citta_vithi.cpp:412-555` (AIP₆ fractal loop)
- **Tính chất:** Van Φ (5+1) tự lặp tại mọi tầng. Đáy kim tự tháp = áp suất cực đại = lò rèn dao A40. Không hardcode tầng — bounded bởi `active_depth` (runtime, từ viveka_gabhira).

### 36. Unsigned → Signed Byte Cast (Caksu Ojas)
```
SIGNED_BYTE_PIVOT = VOID_FILLED >> 1         // = 127 = 0x7F
SIGNED_BYTE_WRAP  = VOID_FILLED + 1          // = 256 = 0x100
ojas = citta_select(raw > PIVOT, raw - WRAP, raw)
```
- **Axiom:** A45 (Vạn Vật Quy Về 1 Điểm — nén unsigned thành signed)
- **Evidence:** `alaya_vijnana.hpp:278-279` (hằng số), `citta_vithi.cpp:311` (sử dụng)
- **Tính chất:** Thay thế magic `127/256`. Derivation: `VOID_FILLED = 0xFF` từ `{8}`. Bảo toàn đối xứng dương/âm.

---

## XI. PRAJNA GANITA — 12 KỲ QUAN TOÁN HỌC TĨNH

Thư viện `prajna_ganita.hpp` chứa 12 Kỳ Quan — công cụ toán học branchless O(1) dùng bởi mọi công thức phía trên. Đây là **tầng hạ tầng** (infra) — mỗi Kỳ Quan là 1 hàm `static inline`.

| # | Kỳ Quan | Hàm | Axiom | Derivation |
|---|---|---|---|---|
| 1 | Khử Số Phẩy Động (ISQRT) | `citta_rsqrt()` | A40 (Nén), A47 (Void) | `ISQRT_TOP_BIT_SHIFT=30` = MSB cặp bit 32-bit. `Q16_16_RSQRT_SCALE=24` = `2^8 × 2^16` (hệ Q16.16) |
| 2 | Bịt Lỗ Đen Div/0 | `citta_void_padding_*()` | A47 | `x + (x==0)`: 0 → 1, mọi giá trị khác giữ nguyên |
| 3 | Kẹp Cực Trị | `citta_max/min()` | A51 | Branchless via Samata mask |
| 4 | Lưới Chặn Mảng | `citta_safe_bound_idx()` | A51 | `citta_select(valid, idx, 0)` |
| 5 | Lấp Vùng Chết | `citta_mask_invalid()` | A51 | `citta_select(valid, raw, death)` |
| 5b | Chặn Biên Phải | `citta_clamp_right()` | A21 (Ripple) | `idx * valid + (idx-1) * !valid` |
| 5c | Dịch Trượt An Toàn | `citta_safe_advance()` | A50 | `current + increment × is_safe` |
| 6 | Trị Tuyệt Đối + Kẹp | `citta_abs/clamp()` | A51 | Branchless via Samata |
| 7 | Cảm Biến Zero-Crossing | `citta_crossed_zero()` | A18 | XOR + shift MSB sign bit |
| 8 | Kẹp Trái (Min Floor) | `citta_clamp_left()` | A50 | `citta_select(idx<=min, min, idx)` |
| 10 | Mặt Nạ Bit Động Cơ | `citta_motor_mask()` | A51 | 4-bit Vata seed từ 2 trục sign |
| 11 | Dò Dẫm Ký Ức | `citta_memcmp()` | A51 | Branchless memcmp qua Samata mask |
| 12 | Đo Lường Chuỗi | `citta_strcmp()` | INV-A33 | [BYPASS_BRANCH]: `while` bắt buộc vì string literal |

### Hằng số Q16.16 (prajna_ganita.hpp:225-231)
```
CITTA_Q16_SHIFT = 16          // {8} × 2 = bit-width nhân đôi cho fixed-point
CITTA_Q16_SINE_NORM = 12      // Derivation: 2^12 = normalize parabola peak
CITTA_Q16_PHASE_SHIFT = 15    // = 16-1 = MSB phase bit
CITTA_Q16_SIGN_SHIFT = 1      // Sign toggle multiplier
CITTA_Q16_PHASE_PI = 32768    // = 2^15 = half-period
CITTA_Q16_PHASE_HALF_PI = 16384  // = 2^14 = quarter-period
CITTA_Q16_LOG_MAX_BIT = 31    // = 32-1 = MSB u32 position
```
Tất cả đều [BYPASS_MAGIC] hợp pháp vĩnh viễn — derivation trực tiếp từ chiều rộng bit phần cứng `{8}` (1 byte = 8 bit).

---

## XII. TỔNG KẾT (Cập nhật 28/04/2026)

| Nhóm | Số công thức | Axiom mới? |
|---|---|---|
| Lõi Citta (I) | 9 | ✅ Không — toàn bộ đã có Axiom |
| Nén Pha C₅ (II) | 4 | ✅ Không |
| Cấu Trúc (III) | 5 | ✅ Hệ số `1/8` đã thay bằng Healing Theorem budget (A50 → #28 → A44) |
| Ngoại Biên (IV) | 3 | ✅ Efference Copy → INV-MAYA-EC (suy ra từ INV_PURE_FUNCTION) |
| Nhãn Căn Physarum (V) | 12 | ✅ AIP₃. +#37 Movement Tax, +#38 Brownian Jitter, +#39 Inertia EMA, +#40 Habituation, +#41 R-Amplifier |
| Nợ Sinh Học (V-B) | 3 | ✅ Không Axiom mới |
| AIP₅ Ong Chúa (IX) | 3 | ✅ Không — suy từ A21, A34, A40, A41, A44, A45 |
| AIP₆ Kim Tự Tháp (X) | 2 | ✅ Không — A40 Post-Mortem Amp đã tồn tại |
| Prajna Ganita (XI) | 12 Kỳ Quan | ✅ Không — hạ tầng branchless từ A51 + A47 |
| Huyết Động Học (XIII) | 3 Công thức | ✅ A55 (Định luật Laplace & Thẩm thấu) |

**Tổng: 44 công thức + 12 Kỳ Quan hạ tầng. 0 Magic Number. 0 Điểm mở.**
**Cập nhật 04/05/2026 (Wave 3): +#42 Huyết Áp Béo Phì, +#43 Động Mạch Chủ, +#44 Rỉ Máu Mao Mạch.**

---

## XIII. HỆ MẠCH MÁU NGẦM (Hemodynamics - 04/05/2026)

Hệ thống được tái cấu trúc từ các Threshold nhị phân sang định luật Vật lý chất lưu liên tục (A55).

### 42. Huyết Áp Béo Phì (Obesity Hypertension)
```
hypertension_stress = citta_formula_hridaya_static(nxt_r, VOID_FILLED, HYPERTENSION_SHIFT)
```
- **Axiom:** A55 (Định Luật Laplace)
- **Evidence:** `citta/samsara_metabolism.hpp:220`
- **Tính chất:** Dạ dày càng no (Reserve), Huyết áp đè lên tĩnh mạch càng lớn. Lực ép nén phi tuyến qua `hridaya_static`. Chấm dứt `OBESITY_THRESHOLD`. Béo phì làm vỡ thành mạch tự nhiên.

### 43. Nạp Động Mạch Chủ (Aortic Feed)
```
ojas_feed = citta_formula_aortic_feed(food_only, VOID_FILLED, FEED_COMPRESS_SHIFT)
```
- **Axiom:** A33 (Zero-Branching)
- **Evidence:** `citta/samsara_metabolism.hpp:164`
- **Tính chất:** Đổi tên từ `continuous_feed`. Ojas chảy vào hệ thống như động mạch chủ bơm máu, đi qua van Hridaya để hạ áp suất (bảo vệ dạ dày khỏi bị vỡ do ăn quá no).

### 44. Rỉ Máu Mao Mạch (Capillary Leak)
```
capillary_leak = citta_half_sin(tension, 510, CAPILLARY_PERMEABILITY_SHIFT) & inten_mask
```
- **Axiom:** A55 (Phương trình thẩm thấu Starling)
- **Evidence:** `citta/samsara_metabolism.hpp:252`, `citta/formula_registry.hpp:139`
- **Tính chất:** Thay thế `STRESS_EXCRETION_THRESHOLD`. Lực Căng (Tension) là áp suất thủy tĩnh. CAPILLARY_PERMEABILITY_SHIFT là sức căng bề mặt. Khi Tension thấp, lượng rỉ ra = 0 (Dead Zone tự nhiên do phép dịch bit `>>`). Khi Tension chạm đỉnh 255, lượng rỉ ra đạt max do `K=510` đặt cực đại của hàm Sin ngay tại 255. Máu rỉ liên tục, cảnh báo đồng loại. Máu ghi đè tĩnh mạch bài tiết `venous_trail`.
