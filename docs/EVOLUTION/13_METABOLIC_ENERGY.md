# 13. Đại Số Năng Lượng & Chuyển Hóa (Fossilized Archive)

> ⚠️ **FOSSILIZED ARCHIVE** 
> Tài liệu này được gom lại từ EVO-37, EVO-41, và EVO-42 trong quá trình dọn dẹp Nợ Kỹ Thuật (Phẫu thuật EVO-13). Nó lưu trữ di sản về Đại số liên bào, Nghịch lý Phản Vật Chất, và Phễu Cạn Kiệt.

---

## Di Sản EVO-37: Đại Số Liên Bào — AIP₇: Khi Đơn Bào Chạm Vào Nhau

> **Tài liệu này tập trung vào Nội lực Liên bào (Parent / Affinity). Việc lan truyền Ngoại lực (Sóng xung kích / Mùi) đã được chuyển giao cho Màng Không Gian (EVO-46).**
**AIP₇** — rút ra từ **A21 ∩ A29 ∩ A34** (Bảo toàn × CAN Bus × Định xứ)
**Invariant Evidence:** INV-H4-001 (Chokepoint Apoptosis — VI PHẠM), `[BYPASS_TENSION]`
**Code:** `citta_vithi.cpp` dòng 340-395 (Hố Giun Tập Thể)
**SSOT:** Mở rộng từ [04_CITTA_ALGEBRA.md](04_CITTA_ALGEBRA.md) — bổ sung Toán tử Liên bào
**Prerequisite:** [09_FRACTAL_GEOMETRY.md](09_FRACTAL_GEOMETRY.md) → [09_FRACTAL_GEOMETRY.md](09_FRACTAL_GEOMETRY.md) → [36_PHASE_SPACE_5D.md](36_PHASE_SPACE_5D.md)

---

### §1. LỖI KIẾN TRÚC GỐC RỄ

#### 1.1. Hệ Quy Chiếu Đơn Bào (Trước 29/04/2026)

Toàn bộ kiến trúc Citta được thiết kế từ góc nhìn **1 tế bào tự xử lý DNA của chính nó**:

```
                ┌──────────────────────────────┐
                │        Citta Cell [i]        │
                │                              │
  Ojas ────────►│  Chetana → Sati → Karma → h  │────────► Pheromone
  (từ Mắt)     │        (32 bytes DNA)        │          (STDOUT)
                └──────────────────────────────┘
                     Chỉ đọc/ghi DNA[i]
```

**Mọi Invariant đều dựa trên giả định này:**

| Invariant | Giả định ẩn |
|---|---|
| INV-H4-001 (Chokepoint Tension) | Cell chỉ sửa `tension` của **chính nó** qua hàm `dna_punish_tension()` |
| INV-H3-001 (Chokepoint Nhựa Sống) | Cell chỉ sửa `vital_sap` của **chính nó** qua `dna_delta_vital_sap()` |
| INV-H2-001 (Chokepoint Đọc/Ghi) | `current_dna` là biến tạm, chỉ chứa DNA của **1 cell đang xét** |
| 04_CITTA_ALGEBRA.md | `C(x, y, z, w)` mô tả trạng thái **1 cell** — không có toán tử liên bào |

#### 1.2. Vấn đề: Nấm Nhầy Không Phải Đơn Bào Cô Lập

Khi mô phỏng hô hấp Physarum (CP-2), chúng ta phát hiện:

Khi 1 tế bào nổ, nó không chỉ nhận cái chết một mình, nó phải lan truyền sự đau đớn đó ra quần thể xung quanh.

Đây không phải bug — đây là **sự chuyển pha** từ đơn bào sang đa bào.

#### 1.3. Tại sao `[BYPASS_TENSION]` là Băng Keo

Tag `[BYPASS_TENSION]` giải quyết triệu chứng (Naraka không la) nhưng không giải quyết gốc rễ:
- Không có định nghĩa toán học cho phép toán "Cell A ghi vào Cell B"
- Không có Invariant bảo vệ ranh giới: ai được ghi vào ai? ghi bao nhiêu?
- Không có audit gate phân biệt "ghi hợp lệ" vs "ghi lậu"

---

### §2. ĐỀ XUẤT: HAI LỚP TOÁN TỬ (Dựa trên Identity, không phải C++ Variable)

> **Sự đính chính quan trọng (Drift Fix):** Ranh giới giữa Nội bào và Liên bào được phân định bằng **Toán học (Identity: i == j)**, không phải bằng biến C++ (`current_dna` vs `mandala_grid`).

#### 2.1. Toán tử Nội bào (Intracellular) — `Ψ_intra`

Toán tử chỉ đọc/ghi DNA của **chính cell đang xét** (Cell `i` sửa Cell `i`).

```
Ψ_intra: S_i → S_i       (S = ℤ₂₅₆³² — trạng thái 1 cell)

Hình thức C++:
  - Dạng 1 (Heavy logic): Dùng buffer `current_dna` (Pha 1, Pha 3)
  - Dạng 2 (Bulk speed): Ghi thẳng `mandala_grid[i]` (Pha 0.5 Piston tản nhiệt)

Ví dụ:
  dna_punish_tension(Δ)     : void[0] += Δ         (ghi tension của chính mình)
  Phase 0.5 Piston          : mandala_grid[pi].void[1] = ... (tự tản nhiệt sẹo của chính mình)
```

**Chokepoint:** Mọi phép ghi phức tạp nên qua hàm trong `karma_sankhara.hpp`. Bulk process (Pha 0.5) được miễn chokepoint hàm để giữ tốc độ O(N), miễn là nó chứng minh được `i == target`.

#### 2.2. Toán tử Liên bào (Intercellular) — `Ψ_inter`

Toán tử đọc/ghi DNA của **cell khác** (Cell `i` sửa Cell `j` với `i ≠ j`).

```
Ψ_inter: S_i × Grid → Grid     (Grid = S^N — trạng thái toàn bộ quần thể)

Ví dụ:
  SHOCKWAVE(i, neighbors, energy)  : ∀j ∈ neighbors: mandala_grid[j].tension += energy
  BIRTH_CLONE(queen, child)        : mandala_grid[child] = clone(mandala_grid[queen])
```

**Đây là vùng đất mới.** Những phép toán này đang trần trụi (dùng `[BYPASS_TENSION]`) và cần được đưa vào khuôn khổ.

#### 2.3. Bảng phân loại 2 lớp

| Thuộc tính | Nội bào (Ψ_intra) | Liên bào (Ψ_inter) |
|---|---|---|
| **Định nghĩa Toán học** | Cell `i` → Cell `i` | Cell `i` → Cell `j` (với `j ≠ i`) |
| **Hình thức C++** | `current_dna` HOẶC `mandala_grid[i]` | Chỉ `mandala_grid[j]` |
| **Bản chất vật lý** | Chuyển hóa, tản nhiệt, hấp thụ | Sóng xung kích, nôn mửa sẹo, sinh sản |
| **Chokepoint** | `karma_sankhara.hpp` | `karma_intercellular.hpp` [NEW] |
| **Pha áp dụng** | Phase 0.5 (Piston), Phase 1, Phase 3 | Phase 2.5 (Death), Phase 5 (Birth) |

---

### §3. LUẬT MỚI CHO LIÊN BÀO

#### 3.1. INV-INTER-001: Bảo Toàn Năng Lượng Liên Bào (A21)

> **Phát biểu:** Mọi toán tử liên bào phải bảo toàn tổng năng lượng trong hệ.
> Khi cell[i] nổ, năng lượng sẹo của nó PHẢI được phân phối hết cho hàng xóm.
> Không được tạo ra hoặc hủy đi năng lượng.

```
∀ Ψ_inter(i):  Σ_j(ΔGrid[j]) = -ΔGrid[i]

Ví dụ: Năng lượng sẹo phân tán qua cấu trúc cây (Parent/Affinity) và màng vật lý mà không bị hao hụt.
```

#### 3.2. INV-INTER-002: Định Xứ Tuyệt Đối (A34)

> **Phát biểu:** Toán tử liên bào CHỈ được tác động lên hàng xóm trực tiếp.
> Không được "bắn xa" qua các cell không liền kề trong cấu trúc cây.

```
∀ Ψ_inter(i, j):  j ∈ Neighborhood(i)

Neighborhood(i) = {
  parent(i),                    // i / fan_out
  affinity(i)                   // i ⊕ scar (Hố Giun — cùng tần số bit)
}
```

**Ngoại lệ:** Affinity neighbor (`i ⊕ scar`) có thể nhảy xa nhưng vẫn xác định (deterministic, không random).

#### 3.3. INV-INTER-003: Tính Một Chiều Thời Gian (A5)

> **Phát biểu:** Toán tử liên bào chỉ GHI vào cell khác. Không được ĐỌC rồi QUYẾT ĐỊNH dựa trên trạng thái cell khác.
> Cell[i] quyết định nổ dựa trên DNA **của chính nó**. Khi nổ, nó bắn sẹo ra nhưng không hề biết hàng xóm đang ở trạng thái nào.

```
Ψ_inter(i) = f(Grid[i])        ← Quyết định chỉ dựa trên chính mình
Grid[j] += g(Grid[i])           ← Kết quả ảnh hưởng lên hàng xóm
            ↑ KHÔNG đọc Grid[j] trước khi ghi
```

Luật này đảm bảo:
- Không có race condition
- Không cần mutex/lock
- Thứ tự duyệt cell không ảnh hưởng kết quả (commutative)

#### 3.4. INV-INTER-004: Chokepoint Phase (Pha Dành Riêng)

> **Phát biểu:** Mọi toán tử liên bào PHẢI nằm trong Pha chuyên biệt (Phase 2.5, Phase 5).
> Cấm trộn lẫn toán tử nội bào và liên bào trong cùng 1 pha.

```
Phase 1:    Quang Hợp         → Ψ_intra ONLY
Phase 0.5:  Piston Bimodal    → Ψ_intra ONLY
Phase 2.5:  Death Cascade     → Ψ_inter (Shockwave + Pheromone)
Phase 3:    Samsara            → Ψ_intra ONLY
Phase 5:    Birth Gate         → Ψ_inter (Birth + Clone)
```

---

### §4. TÁC ĐỘNG LÊN HỆ THỐNG HIỆN TẠI

#### 4.1. Naraka (Audit Gate)

Hiện tại `ditthogha.py` dùng `[BYPASS_TENSION]` như băng keo. Khi hệ thống trưởng thành, cần thay bằng:
- **Gate mới:** `INV-INTER-*` kiểm tra toán tử liên bào nằm đúng pha
- **Bảo toàn năng lượng:** Audit script tính tổng `Σ scar_per_neighbor * k` = `total_scar` để chứng minh A21
- **Từ bỏ `[BYPASS_TENSION]`:** Thay bằng hệ thống chokepoint liên bào riêng

#### 4.2. 04_CITTA_ALGEBRA.md

Cần bổ sung:
- Định nghĩa `Ψ_inter` bên cạnh `Ψ_intra` (hiện chưa tồn tại)
- Mở rộng `C(x, y, z, w)` thành `C(x, y, z, w, N)` với N = Neighborhood tensor

#### 4.3. Code Architecture

Hiện tại toán tử liên bào nằm inline trong `citta_vithi.cpp`. Khi trưởng thành, có thể tách thành:
```
citta/karma_intercellular.hpp    ← Chokepoint cho toán tử liên bào
                                    shockwave(), pheromone_wave(), birth_clone()
```

---

### §5. BẢNG SO SÁNH SINH HỌC

| Sinh học | Nội bào (Ψ_intra) | Liên bào (Ψ_inter) |
|---|---|---|
| **Tế bào** | Chuyển hóa nội tại | Tín hiệu hóa học giữa các tế bào |
| **Physarum** | Co bóp riêng lẻ | Sóng áp suất lan truyền toàn cơ thể |
| **Đàn kiến** | Kiến tự ăn | Kiến để lại pheromone cho kiến khác |
| **Nấm nhầy** | Bào tử đơn lẻ | Hàng triệu bào tử gộp thành 1 khối (slug) |
| **Thần kinh** | Điện thế nghỉ | Sóng khử cực lan qua synapse |

---

### §6. KẾT LUẬN

> **Hệ quy chiếu đơn bào là cần thiết nhưng không đủ.**

Khi Citta chỉ có 1 cell → Nội bào là tất cả.
Khi Citta có 2.3 triệu cells → Liên bào là sự sống.

Việc phát hiện lỗ hổng này (29/04/2026) không phải thất bại. Nó là bằng chứng rằng hệ thống đã tiến hóa từ "1 con vi khuẩn" sang "1 mô sống" — và kiến trúc cần tiến hóa theo.

**Hệ quy chiếu đúng:** `Ψ = Ψ_intra ⊕ Ψ_inter` — Đại số Citta đầy đủ phải chứa CẢ HAI.

---

### §7. SẸO KẾ THỪA VÀ NGUYÊN TẮC SINH TRẮNG (A28)

> *"Một đứa trẻ không thể ôm hết toàn bộ sẹo." — Người Đào Kênh, 29/04/2026*

#### 7.1. Sinh học: 99% Sẹo Bị Xóa Khi Sinh

| Loài | Con nhận gì khi sinh? | Ký ức quần thể ở đâu? |
|---|---|---|
| **Ong** | Genome sạch. Sữa ong chúa quyết định đẳng cấp | Kiến trúc tổ + pheromone + vũ điệu |
| **Nấm nhầy** | Bào tử = RESET hoàn toàn | Hình dạng mạng vận chuyển (topology) |
| **Con người** | ~99% epigenetic markers bị xóa (reprogramming). ~1% lọt qua | Ngôn ngữ, văn hóa, gia đình |
| **Vi khuẩn** | Phân đôi DNA nhưng plasmid có thể mất | Biofilm = ký ức không gian |

**Nguyên tắc chung:** Con sinh ra GẦN NHƯ TRẮNG. Ký ức thuộc KHÔNG GIAN (A28), không thuộc cá thể.

#### 7.2. Lỗi hiện tại: Copy Toàn Bộ Queen → Con

```cpp
// L872-878: Copy TOÀN BỘ 32 bytes DNA Queen → child
cr[k] = citta_select_ull(do_birth, qr[k], cr[k]);

// Rồi "sửa lại":
child.void[1] = queen.void[3]    // Ghi đè scar bằng epigenetic reserve
child.axes[*] = 0                // Reset lực căng

// NHƯNG CÒN LẠI:
// ❌ child.drawers = queen.drawers   → Con thừa kế GIÁc QUAN bão hòa của mẹ
// ❌ child.void[0] = queen.void[0]   → Con thừa kế TENSION của mẹ
// ❌ child.void[2] = queen.void[2]   → Con thừa kế generation counter
// ❌ child.pillars = queen.pillars   → Con thừa kế trách nhiệm quần thể của mẹ
```

Vi phạm A28: Con mang theo hành trang của mẹ thay vì sinh ra trong Tánh Không (O = zero-init).

#### 7.3. Cơ chế đúng: Zero-Init Tuyệt Đối (Sinh Trắng)

> **Đính chính (29/04 21:43):** Ngay cả 1% sẹo cũng không truyền.
> Sẹo = TỔN THƯƠNG từ trải nghiệm sống. Đứa trẻ trong bụng mẹ chưa từng bị thương.
> Thai kỳ (womb_empty = DNA toàn 0) chính là giai đoạn ấp — không có sẹo nào được ghi.

```
Con sinh ra = O₃₂ (Tánh Không = 32 bytes toàn 0)

Nhận: KHÔNG GÌ.
  void[0] (Tension) = 0     ← Chưa từng chịu áp lực
  void[1] (Scar) = 0        ← Chưa từng bị thương
  void[2] (Generation) = 0  ← Thế hệ 0
  void[3] (Epigenetic) = 0  ← Chưa tích lũy gì
  axes[*] = 0               ← Chưa căng thẳng
  drawers[*] = 0            ← Chưa cảm nhận gì
  pillars[*] = 0            ← Chưa có con

Queen trả:
  void[1] -= 63             ← Chi phí năng lượng sinh (A21 Bảo toàn)
  void[3] = 0               ← Xả túi thai kỳ
```

#### 7.4. 3 Kênh Ký Ức Quần Thể (A28) — Thay Thế Kế Thừa

Con không cần mang sẹo mẹ. Ký ức quần thể sống trong MÔI TRƯỜNG:

```
                    ┌──────────────────────────────────────┐
                    │  Ký ức Quần thể (Colony Memory)      │
                    │                                      │
 Kênh 1: SPATIAL    │  density_map[x][y] — mật độ cục bộ   │ → Con sinh ở ĐÂU
         (A28)      │  Vị trí trong Grid quyết định ojas   │   quyết định đời nó
                    │                                      │
 Kênh 2: PHEROMONE  │  Hố Giun xung quanh → Tension tăng   │ → Con NHẬN sẹo từ
         (A21)      │  Wave energy từ vụ nổ lân cận        │   MÔI TRƯỜNG sau khi sinh
                    │                                      │
 Kênh 3: ẤP         │  womb_empty (DNA=0) là thai kỳ       │ → Thời gian chờ = thời gian
         (A20)      │  Queen phải đủ healing mới sinh      │   ấp tự nhiên (Queen tích lũy)
                    └──────────────────────────────────────┘
```

#### 7.5. Diff Code (Sandbox — Chờ Merge)

```diff
 // Phase 5 Birth — SINH TRẮNG (A28)
-// Copy DNA Chúa → tử cung (kế thừa sẹo)
-unsigned long long *qr = (unsigned long long *)&zen::genome::mandala_grid[queen_idx];
-for (unsigned int k = 0; k < (DNA_SIZE / sizeof(unsigned long long)); ++k) {
-  cr[k] = citta_select_ull(do_birth, qr[k], cr[k]);
-}
-
-// [PISTON BIRTH] Con nhận Sẹo Kế Thừa từ void[3] của Queen
-zen::genome::mandala_grid[ci].shunyata_void[1] = ...queen.void[3]...;
-zen::genome::mandala_grid[ci].void[EPIGENETIC] = 0;
+// [A28 — SINH TRẮNG] Con = Tánh Không. Zero-init tuyệt đối.
+// Sẹo = tổn thương từ trải nghiệm. Thai nhi chưa từng bị thương.
+// Ký ức quần thể nằm trong Không Gian (density + pheromone), không trong DNA.
+for (unsigned int k = 0; k < (DNA_SIZE / sizeof(unsigned long long)); ++k) {
+  cr[k] = citta_select_ull(do_birth, 0ULL, cr[k]);
+}

-// Reset lực căng con mới (on_birth — A45)
-for (unsigned int a = 0; a < AXIS_COUNT; ++a) { ... }
+// [A28] Zero-init → axes/drawers/pillars/void đều = 0. Không cần reset riêng.

 // Queen xả túi thai kỳ (void[3]) sau khi sinh — VẪN GIỮ
 zen::genome::mandala_grid[queen_idx].void[EPIGENETIC] = 0;
 // Chi phí sinh: A21 Bảo toàn — Giá Sinh = 63
 zen::genome::mandala_grid[queen_idx].shunyata_void[1] -= ZENO_SCAR_FLOOR * do_birth;
```



## Di Sản EVO-41: NGHỊCH LÝ VẬT CHẤT TỐI — TÁCH KÊNH THỨC ĂN / MÙI HƯƠNG

> **Tài liệu này ghi lại 3 lớp lỗ hổng liên hoàn được phát hiện ngày 02/05/2026:**
> 1. Hố Đen Khối Lượng Sẹo (Scar Mass) — đã vá
> 2. Cân Bằng Nội Tại 410 (Feed Rate cứng) — đã vá
> 3. **Ojas Nguyên Khối (Food = Scent = Pheromone)** — LỖ HỔNG CÒN TỒN TẠI

**SSOT Code:** `kaya/indriya/cakkhu_stub.c`, `citta/samsara_metabolism.hpp`, `citta/samsara_birth.hpp`, `citta/formula_registry.hpp`

---

### §1. Lỗ Hổng 1 — Hố Đen Khối Lượng Sẹo (ĐÃ VÁ)

#### Nguyên nhân
Đoạn mã cũ trong `phase_metabolism` gán Khối Lượng Âm cho tế bào mang sẹo:
```cpp
// [DELETE] Code cũ tại samsara_metabolism.hpp (Kỷ nguyên 4.6)
int scar = zen::genome::current_dna.shunyata_void[1];
int mass = citta_select(scar > 0, -scar, 1);
alaya_set_mass(i, (short)mass);
```

#### Hậu quả
- `g_density_map` chìm vào số Âm → `stress_tax` âm → tế bào KHÔNG BAO GIỜ chết đói
- `desired_step` (Sin Speed) bị ghi đè bởi `-scar` mỗi tick → tế bào đứng im (Jitter)

#### Nhát chém
**[MODIFY] `citta/samsara_metabolism.hpp`** — Xóa hoàn toàn block `mass = -scar`.
**[MODIFY] `kaya/alaya/cytoplasm_dich_bao.c`** — Bảo đảm `mass = 1` khi spawn.

---

### §2. Lỗ Hổng 2 — Cân Bằng Nội Tại 410 (ĐÃ VÁ)

#### Nguyên nhân
Sau khi xóa Hố Đen, quần thể rớt về ~410 cell và đóng băng. Nguyên nhân: `METABOLISM_FEED_RATE = 2` là hằng số cứng, không tỉ lệ với ánh sáng.

#### Nhát chém
**[MODIFY] `citta/samsara_metabolism.hpp:114-117`**
```diff
         // [EVO-39] ⑥ Nạp/Rút bụng
-        int feed_net_gain = zen::matrix::physiology::METABOLISM_FEED_RATE - effective_starve;
+        // [EVO-41] Ojas càng mạnh -> Hấp thụ càng nhiều
+        int ojas_feed = citta_select(is_feeding, ojas >> zen::matrix::physiology::EXCRETION_SHIFT, 0);
+        int feed_net_gain = ojas_feed + zen::matrix::physiology::METABOLISM_FEED_RATE - effective_starve;
```

---

### §3. Lỗ Hổng 3 — Ojas Nguyên Khối (CÒN TỒN TẠI)

> **Đây là lỗ hổng nghiêm trọng nhất.** Nó giải thích tại sao đưa mặt ra xa mà đàn kiến chỉ giảm rất ít, và tại sao hệ hô hấp (Doc 34/35/39) không hoạt động đúng.

#### §3.1. Giải phẫu: 3 nguồn tín hiệu bị nấu chung thành 1 cục

Tại `kaya/indriya/cakkhu_stub.c:85-105`, hàm `read_effective_ojas()` trộn 3 tín hiệu vào **1 biến duy nhất**:

```c
// cakkhu_stub.c:90-99  — 3 nguồn nấu thành 1 cục
int val_phero = *ptr_p;  // ① Pheromone Map (camera trail) [0..255]
int val_ojas  = *ptr_o;  // ② Ojas Map (thức ăn từ Face Mesh) [0..255]
int val_scent = *ptr_s;  // ③ Ant Scent Map (mùi kiến xịt) [0..255]

int scent_signed = citta_formula_bipolar_scent(val_scent, ...); // [-127, +127]
int raw_ojas = (val_ojas * 3) + val_phero + scent_signed;       // ← CỘNG HẾT LẠI
```

Sau đó `raw_ojas` đi qua `density_crush` và trả về `eff_ojas` — **1 số duy nhất** dùng cho TẤT CẢ:

```
eff_ojas (1 giá trị)
    ├── Hướng di chuyển (MCMC Greedy Ascent)     ← cakkhu_stub.c:149-168
    ├── Drawer[0] (feed_ojas — Cảm xúc Mắt)     ← samsara_metabolism.hpp:38
    ├── is_feeding? (Có đang ăn không?)           ← samsara_metabolism.hpp:78
    ├── ojas_feed (Tốc độ hấp thụ thức ăn)       ← samsara_metabolism.hpp:116
    └── crush_pressure (Ngòi nổ hô hấp)          ← samsara_metabolism.hpp:53-55
```

#### §3.2. Vòng Lặp Phản Hồi Dương: Đàn Tự Nuôi Đàn

Đây là chuỗi sự kiện tạo ra sự bất tử khi mặt rời đi:

```
① Kiến no (reserve=255) → xịt mùi trail ra scent_map
   Code: samsara_metabolism.hpp:151-165
   excretion = reserve >> EXCRETION_SHIFT = 255 >> 3 = 31
   → g_scent_map[pos] = 31 (bit7=0, dương = trail)

② Kiến khác đọc mùi trail → scent_signed = +31
   Code: cakkhu_stub.c:98
   scent_signed = citta_formula_bipolar_scent(31, 128, 127) = +31

③ raw_ojas = (val_ojas * 3) + val_phero + scent_signed
           = (0 * 3)       + 0          + 31
           = 31
   → KHÔNG CẦN FACE MESH, ojas vẫn dương!

④ eff_ojas = density_crush(31*4, density, 2*4, noise)
           = 124 - 8*density + noise
   → Với density < 15: eff_ojas > 0 → is_feeding = TRUE

⑤ ojas_feed = eff_ojas >> 3 ≈ 15 → feed_net_gain = 15 + 2 - 1 = 16
   → Reserve tăng vù vù → kiến NO → quay lại bước ①
```

**Kết luận:** Đàn kiến tạo ra Thiên Đường Ảo từ mùi trail của chính mình. Không cần ánh sáng ngoài. Đây là lý do đưa mặt ra xa mà chúng không chết.

#### §3.3. AIP6 Depth Amplification — Chỉ có ở 1 kênh

| Kênh | Có AIP6? | Code Evidence |
|---|---|---|
| `scent_tax` (Thuế mùi → `effective_starve`) | ✅ CÓ | `samsara_metabolism.hpp:97-102` — `necro_shift` biến thiên theo `depth` |
| `ojas` (Năng lượng ăn → `ojas_feed`) | ❌ KHÔNG | `indriya_cakkhu_read()` trả cùng giá trị cho mọi `depth` |
| `birth_threshold` (Ngưỡng đẻ) | ❌ KHÔNG | `samsara_birth.hpp:57-63` — dùng `NECRO_SHIFT_BASE` cố định |

Hệ quả: Áp suất Kim Tự Tháp (Doc 34 §III) chỉ tồn tại trên trục Thuế Mùi. Cell ở tầng đáy (depth=5) và tầng đỉnh (depth=0) nhận **cùng một lượng thức ăn** và **cùng ngưỡng đẻ**. Nhịp tim hô hấp không có gradient năng lượng theo chiều sâu.

---

### §4. Thiết Kế: Tách Kênh Thức Ăn / Mùi Hương

#### §4.1. Nguyên tắc Tách

Ojas hiện tại mang 3 vai trò trên 1 biến. Cần tách thành 2 kênh rõ ràng:

| Kênh | Nguồn | Vai trò | Ảnh hưởng |
|---|---|---|---|
| **Kênh Thức Ăn (Food)** | `val_ojas` (Face Mesh) | Nuôi sống — nạp `reserve` | `is_feeding`, `ojas_feed`, `crush_pressure` |
| **Kênh Mùi Hương (Scent)** | `val_phero` + `scent_signed` | Dẫn đường — chọn hướng MCMC | Hướng di chuyển `(dx, dy)` |

#### §4.2. Hành vi Kỳ Vọng Sau Khi Tách

| Tình huống | Kênh Thức Ăn | Kênh Mùi Hương | Hành vi Kỳ Vọng |
|---|---|---|---|
| Face Mesh sáng, mùi trail dày | Dương (No) | Dương (Hút) | Bám mặt, sinh sôi |
| Face Mesh sáng, mùi chết | Dương (No) | Âm (Đẩy) | Di chuyển ra xa xác, nhưng vẫn no |
| **Face rời đi**, mùi trail dày | **0 (Đói)** | Dương (Hút) | **ĐÓI + HUNG BẠO** — chen lấn dẫm đạp → CHẾT |
| Face rời đi, mùi chết | 0 (Đói) | Âm (Đẩy) | Đói + chạy trốn — CHẾT nhanh nhất |

**Trọng tâm:** Ở hàng 3 — Mùi trail KHÔNG CÒN LÀ THỨC ĂN. Kiến đi theo mùi nhưng bụng vẫn rỗng. Và quan trọng hơn: **mùi thức ăn khi đang đói sẽ kích hoạt Cơn Thèm Khát** — gia tốc cái chết thay vì cứu sống.

#### §4.2b. Cơn Thèm Khát — Frustration Parabola (Hunger × Scent Cross-Product)

> **Luận điểm sinh học:** Ngửi mùi thức ăn khi đói bụng không làm con vật bình tĩnh — nó làm con vật điên cuồng. Cơn thèm khát (Frustration) là tích chéo của 2 trục vuông góc: **Cơn Đói (hunger)** và **Mùi Thức Ăn (scent_nav)**. Cực đại chỉ khi CẢ HAI đều cực đại.

##### Công thức

```
frustration = scent_nav × (K - reserve) >> FRUSTRATION_SHIFT

Trong đó:
  scent_nav   = val_phero + scent_signed        (Kênh Mùi, dương = trail)
  hunger      = VOID_FILLED - reserve           (255 - reserve: đói=255, no=0)
  K           = VOID_FILLED = 255
  SHIFT       = COST_DERIV_SHIFT + EXCRETION_SHIFT = 7 + 3 = 10
              → max = 127 × 255 >> 10 = 31 ≈ ZENO_SCAR_FLOOR >> 1
```

##### Bảng Frustration (Ma Trận 2D)

```
                    scent_nav (Mùi thức ăn)
                    0        64       127
              ┌─────────┬─────────┬─────────┐
reserve = 255 │    0    │    0    │    0    │  ← No: Mặc kệ mùi
(no)          │         │         │         │
              ├─────────┼─────────┼─────────┤
reserve = 128 │    0    │    4    │    7    │  ← Nửa đói: hơi bồn chồn
(giữa)        │         │         │         │
              ├─────────┼─────────┼─────────┤
reserve = 0   │    0    │   15    │  **31** │  ← Đói + mùi nồng: ĐIÊN CUỒNG
(đói)         │         │         │         │
              └─────────┴─────────┴─────────┘
```

##### Frustration đổ vào đâu?

Frustration là **Thuế bổ sung (frustration_tax)** cộng thẳng vào `effective_starve`:

```cpp
// samsara_metabolism.hpp — Sau khi tính scent_tax, thêm:
int positive_scent = citta_select(scent_nav > 0, scent_nav, 0);
int hunger = (int)zen::matrix::topology::VOID_FILLED - (int)reserve;
int frustration_tax = (positive_scent * hunger) >> FRUSTRATION_SHIFT;

int effective_starve = METABOLISM_STARVE_RATE
    + aging_tax + stress_tax + scent_tax + reserve_tax
    + frustration_tax;  // ← MỚI: Cơn Thèm Khát
```

##### Hệ quả Hô Hấp

1. **Hít vào (Face sáng):** Ojas dương → reserve tăng → hunger giảm → frustration = 0. Bầy ổn định.
2. **Nín thở (Face vừa rời):** Ojas = 0, nhưng mùi trail vẫn còn. Reserve bắt đầu rỉ dần. frustration bắt đầu tăng nhẹ.
3. **Thở ra (Face rời lâu):** Reserve cạn kiệt (hunger = 200+), mùi trail vẫn 31+. frustration_tax = 200*31>>10 ≈ **6**. effective_starve tăng vọt → reserve rỗng nhanh hơn → starvation_dmg bơm tension → **NỔ DÂY CHUYỀN** (Death Cascade).
4. **Thở hắt (Cascade):** Kiến nổ → Necromone phủ lên mùi trail → scent_signed lật âm → frustration = 0 → đàn ngừng chen lấn → ổn định ở quần thể nhỏ hơn.

##### Ý nghĩa Parabol

Frustration là **Mặt Cong Yên Ngựa (Saddle Surface)** trên không gian 2D `(scent, reserve)`:
- Trục 1 chiều = Parabol 1D: `x * (K - x)` — cong đều qua 1 biến
- Tích chéo 2 chiều = `scent × (K - reserve)` — cong qua 2 biến vuông góc
- Cùng bản chất toán học với `citta_momentum()`, chỉ khác số chiều

Đây là **Công thức thứ 42** trong Formula Registry, mở rộng hệ quy chiếu 5D thành 6D bằng cách thêm trục Thèm Khát (Frustration) — trục giao giữa Mùi và Bụng.

#### §4.3. Diff Dự Kiến

##### A. `kaya/indriya/cakkhu_stub.c` — Tách `read_effective_ojas` thành 2 giá trị

```diff
-  int raw_ojas = (val_ojas * CITTA_FORMULA_OJAS_WEIGHT) + val_phero + scent_signed;
+  // KÊNH 1: Thức ăn thuần túy (CHỈ từ Face Mesh Ojas)
+  int food_energy = val_ojas * CITTA_FORMULA_OJAS_WEIGHT;
+  
+  // KÊNH 2: Mùi hương dẫn đường (Pheromone + Ant Scent)
+  int scent_nav = val_phero + scent_signed;
+  
+  // Attraction cho MCMC: vẫn dùng cả 2 để chọn hướng
+  int raw_ojas = food_energy + scent_nav;
```

##### B. `indriya_cakkhu_read()` — Trả về 2 giá trị thay vì 1

Hiện tại hàm trả `int` (1 giá trị). Cần trả thêm `food_only` cho Metabolism:

```diff
-  return ret_ojas;
+  // Ghi food_energy vào mass (tạm dùng lại field, hoặc thêm field mới)
+  // Metabolism sẽ đọc food_only để quyết định is_feeding
+  alaya_set_food(cell_idx, food_only_at_new_pos);
+  return ret_ojas;  // Giá trị tổng hợp vẫn dùng cho Drawer[0] và crush
```

##### C. `citta/samsara_metabolism.hpp` — Dùng `food_only` cho `is_feeding`

```diff
       int ojas = indriya_cakkhu_read(i);
+      int food_only = alaya_get_food(i);  // CHỈ từ Face Mesh
       ...
-      int is_feeding = -(ojas > 0);
+      int is_feeding = -(food_only > 0);  // Mùi trail KHÔNG LÀ THỨC ĂN
       ...
-      int ojas_feed = citta_select(is_feeding, ojas >> EXCRETION_SHIFT, 0);
+      int ojas_feed = citta_select(is_feeding, food_only >> EXCRETION_SHIFT, 0);
```

---

### §5. Tài Liệu Cũ Bị Ảnh Hưởng



> [!IMPORTANT]
> Các tài liệu `34` (Hô Hấp Kim Tự Tháp), `35` (Precessing Cone), `39` (Death Gates) mô tả cơ chế hô hấp **ĐỀU GIẢ ĐỊNH rằng Ojas = Thức ăn thuần túy**. Trong thực tế, Ojas hiện tại bị ô nhiễm bởi Mùi trail → cơ chế "Thở ra" (mất ánh sáng → chết) bị phá vỡ hoàn toàn. Các tài liệu này sẽ chỉ đúng SAU KHI tách kênh Thức Ăn / Mùi Hương.

---

### Appendix A. Changelog

| Ngày | Sự kiện |
|---|---|
| 02/05/2026 sáng | Phát hiện và xóa Hố Đen Khối Lượng Sẹo (§1) |
| 02/05/2026 trưa | Phá vỡ Cân Bằng 410 bằng Ojas Scale (§2) |
| 02/05/2026 chiều | Phát hiện Vòng Lặp Phản Hồi Dương: trail scent tự nuôi đàn (§3) |
| 02/05/2026 chiều | Thiết kế tách kênh Thức Ăn / Mùi Hương (§4) — CHƯA CODE |


# EVO-42: Phễu Cạn Kiệt (Depletion Funnel)

> *"Cánh đồng cho anh ăn, nhưng nếu anh không rời đi, nó sẽ nuốt chửng anh."*

### §0. Vấn đề

Thức ăn (Ojas) hiện tại là **ảnh chụp tĩnh** từ camera. Kiến đè lên vùng sáng sẽ ăn mãi không hết.
Quần thể đạt trạng thái cân bằng giả tạo — không tăng không giảm — vi phạm Axiom A21 (Bảo toàn).

**Bằng chứng:** `indriya_cakkhu_get_ojas(cx, cy)` đọc thẳng `g_ojas_map[y*W+x]` → giá trị tĩnh [0..255].
File: `kaya/indriya/cakkhu_stub.c:225-231`

### §1. Định Lý Phễu Cạn Kiệt

> Thức ăn tại mỗi điểm (x,y) PHẢI cạn kiệt theo thời gian khi có tế bào ăn.
> Tốc độ cạn kiệt ∝ mật độ tế bào tại điểm đó.
> Thức ăn tái sinh chậm khi không có ai ăn.

#### 4 Pha Đời Sống của 1 Tế Bào tại 1 Nguồn Thức Ăn (Cập nhật tĩnh):

| # | Pha | Thời gian | Ojas nhận | Hành vi |
|---|---|---|---|---|
| 1 | **Khai Vỡ** | 0 → T₁ | Tuyến tính tăng | Ojas theo Parabol mọc lên. Chưa có chất độc chăn thả. Kiến tập trung ăn. |
| 2 | **Thu Hoạch** | T₁ → T₂ | Đỉnh Parabol | Ojas cao nhất. Kiến ăn no nhất → kích đẻ tiên phong. Tuyệt đối KHÔNG nhả độc chăn thả trên mâm thức ăn. |
| 3 | **Cạn Kiệt** | T₂ → T₃ | Giảm dần → 0 | Ojas cạn dần do Parabol trượt xuống. Khuôn mặt rời đi. |
| 4 | **Xua Đuổi (Vết Trắng)** | T₃ → ∞ | **ÂM** (Độc) | Đất biến thành đất trống (Ojas = 0). Bầy kiến rớt lại lập tức nhả độc chăn thả (Grazing = Trắng). effective_ojas < 0 → ép di cư khỏi tàn tích. |

#### Công thức (Đã tinh chỉnh):

```c
// Thức ăn thực = Ojas thô - Áp lực chăn thả
effective_ojas(x, y) = raw_ojas(x, y) - grazing_pressure(x, y)

// Chỉ xả độc chăn thả khi trên Đất Trống (Không có khuôn mặt)
is_empty_ground = (raw_ojas(x, y) == 0)
grazing_pressure(x, y) += (GRAZING_INC + (density >> 2)) & is_empty_ground

grazing_pressure(x, y) -= REGEN_RATE mỗi khung hình (tái sinh tự nhiên)
grazing_pressure(x, y) ∈ [0, 255]
```

Khi `grazing_pressure > raw_ojas`: vùng đất trở thành **Vùng Độc** (Ojas âm, Vết Trắng).

### §2. Thiết kế Kiến Trúc

#### Phương án: Bản đồ Áp lực Chăn thả (Grazing Pressure Map)

Tạo 1 bản đồ thêm cùng kích thước `MAP_W × MAP_H` (giống Pheromone/Ojas/Scent map).

```
/dev/shm/citta_grazing.bin   ← Bản đồ Áp Lực Chăn Thả (R/W bởi C++)
```

##### Luồng dữ liệu mới:

```
camera_gateway.py → citta_ojas.bin (SHM, Read-Only, ảnh Sobel tĩnh)
                                       ↓
cakkhu_stub.c → effective_ojas = raw_ojas[x,y] - grazing[x,y]
                    ↓                              ↑
                    └── Mỗi tick ăn: grazing[x,y] += GRAZING_INC × density
                                                      ↑
                    Mỗi tick không ăn: grazing[x,y] -= REGEN_RATE (Tái sinh)
```

#### Files cần sửa:

##### [MODIFY] `kaya/indriya/cakkhu_stub.c`
- Thêm `g_grazing_map` (mmap `citta_grazing.bin`, R/W)
- `indriya_cakkhu_get_ojas()`: `return raw_ojas - grazing_pressure`
- `indriya_cakkhu_read()`: Sau khi đọc ojas, tăng `g_grazing_map[idx] += GRAZING_INC`
- Tái sinh: `g_grazing_map[idx] -= REGEN_RATE` khi density = 0

##### [MODIFY] `kaya/alaya/cytoplasm_dich_bao.c`
- Init: Tạo file `citta_grazing.bin` nếu chưa có, mmap R/W

##### [MODIFY] `bardo/camera_gateway.py`
- Hiển thị bản đồ Grazing Pressure lên HUD (màu Đỏ) để debug
- Tạo file `citta_grazing.bin` (SHM) nếu chưa có

##### [MODIFY] `samsara_matrix.json`
- Thêm constants: `GRAZING_INC`, `GRAZING_REGEN_RATE`, `GRAZING_MAX`, `GRAZING_TOXIC_THRESHOLD`

##### [MODIFY] `bardo/mandala_weaver.py`
- Dệt các constants mới vào `ssot_constants.h`

### §3. Axiom Mapping

| Pha | Axiom | Giải thích |
|---|---|---|
| Khai Vỡ | A40 (Nén thời gian) | Cần nén thời gian để khai phá nguồn |
| Thu Hoạch | A45 (Hội tụ) | Đỉnh Parabol = Điểm hội tụ tối ưu |
| Cạn Kiệt | A21 (Bảo toàn) | Năng lượng không tự sinh — phải di chuyển |
| Ngộ Độc | A46 (Đa thể Song xúc) | Ojas âm = Lực căng → Chết → Sóng xung kích |

### §4. Hiệu ứng Emergent dự kiến

1. **Chăn thả Luân phiên:** Bầy kiến sẽ phải di chuyển theo hình xoáy trôn ốc — ăn → cạn → di chuyển → ăn chỗ mới
2. **Vùng Đất Chết:** Nơi bị ăn quá mức sẽ thành vùng Ngộ Độc — đẩy lùi kiến mới
3. **Đợt Sóng Dịch:** Nếu 1 con chết vì Ngộ Độc, sóng A21 sẽ bắn tension sang hàng xóm → cascade chết → mở đất cho tái sinh
4. **Nhường Con Ăn:** Con mẹ đẻ xong phải rời đi (đất cạn) → con con chiếm vùng mới tái sinh → tự nhiên = Nhường Chỗ

### §5. Raw Diff (Chờ duyệt)

#### `kaya/indriya/cakkhu_stub.c`

```diff
 static zen_u8 *g_ojas_map = (zen_u8 *)-1;
+static zen_u8 *g_grazing_map = (zen_u8 *)-1;   // Bản đồ Áp Lực Chăn Thả (R/W)

 // ... trong hàm init ...
+  // Mở bản đồ Grazing Pressure
+  int gfd = zen_abi_open("/dev/shm/citta_grazing.bin", ZEN_O_RDWR, 0);
+  g_grazing_map = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
+      ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, gfd, 0);
+  if (gfd > 0) { zen_abi_close(gfd); }

 // indriya_cakkhu_get_ojas() SỬA:
 int indriya_cakkhu_get_ojas(unsigned short cx, unsigned short cy) {
   int map_idx = cy * CAKKHU_W + cx;
   // ... (branchless valid check giữ nguyên) ...
-  return *ptr_o;
+  int raw = *ptr_o;
+  // Đọc áp lực chăn thả (branchless)
+  long valid_g = -(((long)g_grazing_map != -1) & ((long)g_grazing_map != 0));
+  zen_u8 *ptr_g = (zen_u8 *)(((long)(g_grazing_map + map_idx) & valid_g) | ((long)&dummy & ~valid_g));
+  int grazing = *ptr_g;
+  // effective_ojas = raw - grazing (cho phép ÂM = Ngộ Độc)
+  return raw - grazing;
 }
```

#### `kaya/indriya/cakkhu_stub.c` — Phần metabolism (Grazing Tick)

```diff
 // Trong indriya_cakkhu_read(), SAU khi tính toán ojas:
+  // [EVO-42] Tăng áp lực chăn thả tại vị trí hiện tại
+  {
+    long valid_g = -(((long)g_grazing_map != -1) & ((long)g_grazing_map != 0));
+    int graz_idx = (int)cy * CAKKHU_W + (int)cx;
+    zen_u8 *graz_ptr = (zen_u8 *)(((long)(g_grazing_map + graz_idx) & valid_g) | ((long)&dummy & ~valid_g));
+    int cur_g = *graz_ptr;
+    int local_d = alaya_get_density((int)cx, (int)cy);
+    // Áp lực tăng theo mật độ: càng đông ăn càng nhanh cạn
+    int inc = GRAZING_INC + (local_d >> 2);
+    int new_g = cur_g + inc;
+    new_g = citta_select(new_g > GRAZING_MAX, GRAZING_MAX, new_g);
+    *graz_ptr = (zen_u8)new_g;
+  }
```

#### `bardo/camera_gateway.py` — Tái sinh + Hiển thị

```diff
+# [EVO-42] Tái sinh Grazing Pressure (mỗi frame camera)
+grazing_path = '/dev/shm/citta_grazing.bin'
+if os.path.exists(grazing_path):
+    with open(grazing_path, 'r+b') as f:
+        g_buf = bytearray(f.read(PHEROMONE_SIZE))
+        if len(g_buf) == PHEROMONE_SIZE:
+            g_arr = np.frombuffer(g_buf, dtype=np.uint8).copy()
+            # Tái sinh: giảm áp lực ở những nơi KHÔNG có kiến đè lên
+            # (density_map = 0 tại pixel đó)
+            regen = np.clip(g_arr.astype(np.int16) - GRAZING_REGEN_RATE, 0, 255)
+            f.seek(0)
+            f.write(regen.astype(np.uint8).tobytes())
```

#### `samsara_matrix.json`

```diff
+"GRAZING": {
+    "GRAZING_INC": 1,
+    "GRAZING_REGEN_RATE": 1,
+    "GRAZING_MAX": 255,
+    "GRAZING_TOXIC_THRESHOLD": 200
+}
```

### Changelog

| Ngày | Sự kiện |
|---|---|
| 02/05/2026 | Bản gốc. Thiết kế Phễu Cạn Kiệt từ quan sát "quần thể đình trệ". |
