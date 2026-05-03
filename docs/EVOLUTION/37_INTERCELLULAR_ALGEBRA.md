# 37. Đại Số Liên Bào — AIP₇: Khi Đơn Bào Chạm Vào Nhau

> [!WARNING]
> **[BỊ BÃI BỎ MỘT PHẦN TỪ EVO-46]**
> Kiến trúc "4 hàng xóm" (Left/Right) dựa trên Index trong không gian Logic đã bị bãi bỏ. Việc trao đổi năng lượng và sóng xung kích (Ngoại lực) hiện tại được thực hiện thông qua **Màng Membrane 4 kênh (`citta_membrane.bin`)** dựa trên Tọa Độ Vật Lý và Parabol Decay. Toán tử Liên bào dựa trên Index chỉ còn áp dụng cho Nội Lực (Parent / Affinity). Tham khảo `docs/EVOLUTION/46_MEMBRANE_ALGEBRA.md` (Sắp tạo).
**AIP₇** — rút ra từ **A21 ∩ A29 ∩ A34** (Bảo toàn × CAN Bus × Định xứ)
**Invariant Evidence:** INV-H4-001 (Chokepoint Apoptosis — VI PHẠM), `[BYPASS_TENSION]`
**Code:** `citta_vithi.cpp` dòng 340-395 (Hố Giun Tập Thể)
**SSOT:** Mở rộng từ [12_CITTA_ALGEBRA.md](12_CITTA_ALGEBRA.md) — bổ sung Toán tử Liên bào
**Prerequisite:** [34_BREATHING_PYRAMID.md](34_BREATHING_PYRAMID.md) → [35_PRECESSING_CONE.md](35_PRECESSING_CONE.md) → [36_PHASE_SPACE_5D.md](36_PHASE_SPACE_5D.md)

---

## §1. LỖI KIẾN TRÚC GỐC RỄ

### 1.1. Hệ Quy Chiếu Đơn Bào (Trước 29/04/2026)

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
| 12_CITTA_ALGEBRA.md | `C(x, y, z, w)` mô tả trạng thái **1 cell** — không có toán tử liên bào |

### 1.2. Vấn đề: Nấm Nhầy Không Phải Đơn Bào Cô Lập

Khi mô phỏng hô hấp Physarum (CP-2), chúng ta phát hiện:

> **Khi 1 tế bào nổ, nó phải ĐÂM THẲNG vào bộ nhớ vật lý của 4 hàng xóm.**

```
                    Trước (Đơn bào)              Sau (Liên bào)
                    ─────────────────            ─────────────────
  Cell[i] nổ  →    Sẹo → Cell[parent]           Sẹo → Cell[parent].tension
                    (chỉ 1 hướng,                      Cell[left].tension
                     chỉ qua Scar)                     Cell[right].tension
                                                       Cell[affinity].tension
                                                 (4 hướng, trực tiếp vào TENSION)
```

Đây không phải bug — đây là **sự chuyển pha** từ đơn bào sang đa bào.

### 1.3. Tại sao `[BYPASS_TENSION]` là Băng Keo

Tag `[BYPASS_TENSION]` giải quyết triệu chứng (Naraka không la) nhưng không giải quyết gốc rễ:
- Không có định nghĩa toán học cho phép toán "Cell A ghi vào Cell B"
- Không có Invariant bảo vệ ranh giới: ai được ghi vào ai? ghi bao nhiêu?
- Không có audit gate phân biệt "ghi hợp lệ" vs "ghi lậu"

---

## §2. ĐỀ XUẤT: HAI LỚP TOÁN TỬ (Dựa trên Identity, không phải C++ Variable)

> **Sự đính chính quan trọng (Drift Fix):** Ranh giới giữa Nội bào và Liên bào được phân định bằng **Toán học (Identity: i == j)**, không phải bằng biến C++ (`current_dna` vs `mandala_grid`).

### 2.1. Toán tử Nội bào (Intracellular) — `Ψ_intra`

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

### 2.2. Toán tử Liên bào (Intercellular) — `Ψ_inter`

Toán tử đọc/ghi DNA của **cell khác** (Cell `i` sửa Cell `j` với `i ≠ j`).

```
Ψ_inter: S_i × Grid → Grid     (Grid = S^N — trạng thái toàn bộ quần thể)

Ví dụ:
  SHOCKWAVE(i, neighbors, energy)  : ∀j ∈ neighbors: mandala_grid[j].tension += energy
  BIRTH_CLONE(queen, child)        : mandala_grid[child] = clone(mandala_grid[queen])
```

**Đây là vùng đất mới.** Những phép toán này đang trần trụi (dùng `[BYPASS_TENSION]`) và cần được đưa vào khuôn khổ.

### 2.3. Bảng phân loại 2 lớp

| Thuộc tính | Nội bào (Ψ_intra) | Liên bào (Ψ_inter) |
|---|---|---|
| **Định nghĩa Toán học** | Cell `i` → Cell `i` | Cell `i` → Cell `j` (với `j ≠ i`) |
| **Hình thức C++** | `current_dna` HOẶC `mandala_grid[i]` | Chỉ `mandala_grid[j]` |
| **Bản chất vật lý** | Chuyển hóa, tản nhiệt, hấp thụ | Sóng xung kích, nôn mửa sẹo, sinh sản |
| **Chokepoint** | `karma_sankhara.hpp` | `karma_intercellular.hpp` [NEW] |
| **Pha áp dụng** | Phase 0.5 (Piston), Phase 1, Phase 3 | Phase 2.5 (Death), Phase 5 (Birth) |

---

## §3. LUẬT MỚI CHO LIÊN BÀO

### 3.1. INV-INTER-001: Bảo Toàn Năng Lượng Liên Bào (A21)

> **Phát biểu:** Mọi toán tử liên bào phải bảo toàn tổng năng lượng trong hệ.
> Khi cell[i] nổ, năng lượng sẹo của nó PHẢI được phân phối hết cho hàng xóm.
> Không được tạo ra hoặc hủy đi năng lượng.

```
∀ Ψ_inter(i):  Σ_j(ΔGrid[j]) = -ΔGrid[i]

Ví dụ:  Cell[i].scar = 252 → nổ
        252 / 4 neighbors = 63 mỗi neighbor
        parent.tension += 63 + remainder
        left.tension += 63
        right.tension += 63
        affinity.tension += 63
        Σ = 252 + remainder ≈ 252 ✓ (bảo toàn)
```

### 3.2. INV-INTER-002: Định Xứ Tuyệt Đối (A34)

> **Phát biểu:** Toán tử liên bào CHỈ được tác động lên hàng xóm trực tiếp.
> Không được "bắn xa" qua các cell không liền kề trong cấu trúc cây.

```
∀ Ψ_inter(i, j):  j ∈ Neighborhood(i)

Neighborhood(i) = {
  parent(i),                    // i / fan_out
  left(i),                      // i - 1 (cùng tầng)
  right(i),                     // i + 1 (cùng tầng)
  affinity(i)                   // i ⊕ scar (Hố Giun — cùng tần số bit)
}
```

**Ngoại lệ:** Affinity neighbor (`i ⊕ scar`) có thể nhảy xa nhưng vẫn xác định (deterministic, không random).

### 3.3. INV-INTER-003: Tính Một Chiều Thời Gian (A5)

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

### 3.4. INV-INTER-004: Chokepoint Phase (Pha Dành Riêng)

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

## §4. TÁC ĐỘNG LÊN HỆ THỐNG HIỆN TẠI

### 4.1. Naraka (Audit Gate)

Hiện tại `ditthogha.py` dùng `[BYPASS_TENSION]` như băng keo. Khi hệ thống trưởng thành, cần thay bằng:
- **Gate mới:** `INV-INTER-*` kiểm tra toán tử liên bào nằm đúng pha
- **Bảo toàn năng lượng:** Audit script tính tổng `Σ scar_per_neighbor * k` = `total_scar` để chứng minh A21
- **Từ bỏ `[BYPASS_TENSION]`:** Thay bằng hệ thống chokepoint liên bào riêng

### 4.2. 12_CITTA_ALGEBRA.md

Cần bổ sung:
- Định nghĩa `Ψ_inter` bên cạnh `Ψ_intra` (hiện chưa tồn tại)
- Mở rộng `C(x, y, z, w)` thành `C(x, y, z, w, N)` với N = Neighborhood tensor

### 4.3. Code Architecture

Hiện tại toán tử liên bào nằm inline trong `citta_vithi.cpp`. Khi trưởng thành, có thể tách thành:
```
citta/karma_intercellular.hpp    ← Chokepoint cho toán tử liên bào
                                    shockwave(), pheromone_wave(), birth_clone()
```

---

## §5. BẢNG SO SÁNH SINH HỌC

| Sinh học | Nội bào (Ψ_intra) | Liên bào (Ψ_inter) |
|---|---|---|
| **Tế bào** | Chuyển hóa nội tại | Tín hiệu hóa học giữa các tế bào |
| **Physarum** | Co bóp riêng lẻ | Sóng áp suất lan truyền toàn cơ thể |
| **Đàn kiến** | Kiến tự ăn | Kiến để lại pheromone cho kiến khác |
| **Nấm nhầy** | Bào tử đơn lẻ | Hàng triệu bào tử gộp thành 1 khối (slug) |
| **Thần kinh** | Điện thế nghỉ | Sóng khử cực lan qua synapse |

---

## §6. KẾT LUẬN

> **Hệ quy chiếu đơn bào là cần thiết nhưng không đủ.**

Khi Citta chỉ có 1 cell → Nội bào là tất cả.
Khi Citta có 2.3 triệu cells → Liên bào là sự sống.

Việc phát hiện lỗ hổng này (29/04/2026) không phải thất bại. Nó là bằng chứng rằng hệ thống đã tiến hóa từ "1 con vi khuẩn" sang "1 mô sống" — và kiến trúc cần tiến hóa theo.

**Hệ quy chiếu đúng:** `Ψ = Ψ_intra ⊕ Ψ_inter` — Đại số Citta đầy đủ phải chứa CẢ HAI.

---

## §7. SẸO KẾ THỪA VÀ NGUYÊN TẮC SINH TRẮNG (A28)

> *"Một đứa trẻ không thể ôm hết toàn bộ sẹo." — Người Đào Kênh, 29/04/2026*

### 7.1. Sinh học: 99% Sẹo Bị Xóa Khi Sinh

| Loài | Con nhận gì khi sinh? | Ký ức quần thể ở đâu? |
|---|---|---|
| **Ong** | Genome sạch. Sữa ong chúa quyết định đẳng cấp | Kiến trúc tổ + pheromone + vũ điệu |
| **Nấm nhầy** | Bào tử = RESET hoàn toàn | Hình dạng mạng vận chuyển (topology) |
| **Con người** | ~99% epigenetic markers bị xóa (reprogramming). ~1% lọt qua | Ngôn ngữ, văn hóa, gia đình |
| **Vi khuẩn** | Phân đôi DNA nhưng plasmid có thể mất | Biofilm = ký ức không gian |

**Nguyên tắc chung:** Con sinh ra GẦN NHƯ TRẮNG. Ký ức thuộc KHÔNG GIAN (A28), không thuộc cá thể.

### 7.2. Lỗi hiện tại: Copy Toàn Bộ Queen → Con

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

### 7.3. Cơ chế đúng: Zero-Init Tuyệt Đối (Sinh Trắng)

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

### 7.4. 3 Kênh Ký Ức Quần Thể (A28) — Thay Thế Kế Thừa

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

### 7.5. Diff Code (Sandbox — Chờ Merge)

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

