# [EVO-49] FORMULA FORMALIZATION: TỊNH HÓA TOÁN HỌC KAYA — BẢO TOÀN SẸO VÀ ADN

> **Ngày công bố**: 03/05/2026
> **Tiên đề gốc**: Kaya (Da thịt) không được tự chế thuốc. Mọi công thức phải được Lõi Citta kê đơn.
> **Axiom giao thoa**: A45 (Entropy Zero — SSOT) ∩ A33 (Zero-Branching) ∩ A48 (Dukkha Gate) ∩ A53 (Anti-Matter Paradox)
> **Bất biến tối thượng**: `∀ refactor ∈ EVO-49: ADN ∩ Sẹo = UNCHANGED`

---

## 0. BẤT BIẾN BẢO TOÀN SẸO VÀ ADN

> **[INV-EVO49-001] LUẬT THÉP DUY NHẤT CỦA EVO-49:**
> Mọi thay đổi trong EVO-49 chỉ được phép chạm vào **lớp Da (Kaya)** — nơi tính toán hướng đi và tốc độ di chuyển. Tuyệt đối KHÔNG CHẠM vào **lớp Tàng Thức (Citta Core)** — nơi lưu trữ và tích lũy ADN + Sẹo.

### Bản đồ Bất Khả Xâm Phạm

```
┌──────────────────────────────────────────────────────────┐
│  VÙNG CẤM (Citta Core — KHÔNG CHẠM)                     │
│                                                          │
│  citta/karma_sankhara.hpp                                │
│  ├── SoulboundDNA (32-byte ADN tĩnh)                    │
│  │   ├── tensor_axes[7]     ← Sẹo 7 trục lực căng      │
│  │   ├── shunyata_void[15]  ← Tension, Gen, Reserve     │
│  │   ├── indriya_drawers[6] ← Lục Căn (Mắt/Tai/...)    │
│  │   └── invariant_pillars[4] ← 4 Trụ Bất Biến         │
│  │                                                       │
│  ├── dna_punish_tension()   ← Tích lũy Sẹo             │
│  ├── withdrawal_tension()   ← Nỗi đau mất mát          │
│  ├── crossmodal_resonance() ← Cộng hưởng giác quan     │
│  ├── manas_decay_healing()  ← Chữa lành bằng ánh sáng  │
│  └── sunyata_breathe()      ← Van tim Φ                 │
│                                                          │
│  citta/formula_registry.hpp                              │
│  ├── citta_formula_tension_pump()                        │
│  ├── citta_formula_t6_cannibalism()                      │
│  ├── citta_formula_trophallaxis()                        │
│  └── citta_formula_movement_cost()                       │
│                                                          │
│  >>> KHÔNG MỘT DÒNG NÀO TRONG EVO-49 ĐƯỢC SỬA <<<      │
└──────────────────────────────────────────────────────────┘

┌──────────────────────────────────────────────────────────┐
│  VÙNG PHẪU THUẬT (Kaya — CHỈ SỬA Ở ĐÂY)               │
│                                                          │
│  kaya/indriya/cakkhu_nav.c   ← Inline math → Registry   │
│  kaya/indriya/cakkhu_ojas.c  ← citta_select → hàm SSOT  │
│  kaya/indriya/ghana_phero.c  ← citta_select → hàm SSOT  │
│  kaya/kamma/kamma_ca.c       ← citta_select → hàm SSOT  │
│  kaya/karma_macros.hpp       ← Macro lậu → tiêu diệt    │
│  kaya/alaya/alaya_mandala.hpp← MIN/MAX lậu → hàm chuẩn  │
│                                                          │
│  >>> CHỈ THAY ĐỔI CÁCH TÍNH, KHÔNG THAY ĐỔI KẾT QUẢ<<<│
└──────────────────────────────────────────────────────────┘
```

---

## 1. BỆNH ÁN — UNG THƯ TOÁN HỌC NỘI TUYẾN

### 1.1 Triệu chứng

4 dấu hiệu phát hiện "công thức lậu" (đã xác lập tại `03052026_exec.md` Q6):

| # | Dấu hiệu | Ví dụ | Mức độ |
|---|---|---|---|
| 1 | Gọi trực tiếp `citta_select` từ Kaya | `cakkhu_nav.c` gọi 30+ lần | **Nặng** |
| 2 | Dùng `>>`, `+`, `-`, `*` lên biến trạng thái | `f_gradient = diff >> OJAS_FORCE_SHIFT` | **Nặng** |
| 3 | Tự chế Macro bọc `citta_select` | `CITTA_MAX`, `CITTA_MIN`, `MIN`, `MAX` | **Trung bình** |
| 4 | Include `zen_math_bridge.h` để tự lắp ráp | Mọi file Indriya/Kamma đều include | **Nhẹ** (cần thiết) |

### 1.2 Ổ bệnh lớn nhất: `cakkhu_nav.c` (146 dòng)

File này chứa **toàn bộ logic điều hướng** của bầy kiến, nhưng tự tính toán mọi thứ:
- **Chained Max** (dòng 36-51): Tìm hướng Ojas tốt nhất bằng 16 lần `citta_select` thủ công
- **Cascade Navigation** (dòng 87-88): A53 — Mù ojas thì mở mũi
- **Gradient Force** (dòng 94): `diff >> OJAS_FORCE_SHIFT` — Lực hút thức ăn
- **Lunar Sensitivity** (dòng 97-99): Mũi nhạy hơn dưới ánh trăng
- **Scent Force** (dòng 104): `phero_val >> eff_phero_shift` — Lực kích thích mùi
> [!WARNING] [BỊ BÃI BỎ TỪ EVO-66]
- **Ojas Scent** (dòng 107): `o_c >> OJAS_SCENT_SHIFT` — Đã bị thay thế bằng Heat Agitation.
- **Coordinate Clamp** (dòng 124-127): Chặn biên tọa độ bằng 4 lần `citta_select`

Mỗi công thức trên đều vi phạm nguyên tắc SSOT (A45) vì chúng không được đăng ký trong `formula_registry.hpp`.

### 1.3 Ổ bệnh phụ: Macro lậu

| File | Macro | Bản chất |
|---|---|---|
| `kaya/karma_macros.hpp:91` | `CITTA_MIN(a,b)` | Bọc `citta_select_ull` |
| `kaya/karma_macros.hpp:95` | `CITTA_MAX(a,b)` | Bọc `citta_select_ull` |
| `kaya/alaya/alaya_mandala.hpp:60` | `MIN(a,b)` | Bọc `citta_select_ull` |
| `kaya/alaya/alaya_mandala.hpp:61` | `MAX(a,b)` | Bọc `citta_select_ull` |

---

## 2. PHƯƠNG PHÁP PHẪU THUẬT — RÚT TOÁN KHÔNG CHẠM DỮ LIỆU

### 2.1 Nguyên tắc cốt lõi

**"Thay ống kính, không thay tế bào."**

Mọi phép tính nội tuyến (inline math) trong Kaya sẽ được **rút ra** và **đóng gói** thành hàm `static inline` trong `formula_registry.hpp`. Hàm mới phải:
1. Trả về **cùng giá trị** với code cũ (bit-exact)
2. Nhận **cùng tham số** — không thêm, không bớt
3. Được **đánh số** trong Registry (#44, #45, ...) và **ánh xạ Axiom**

### 2.2 Danh sách công thức cần đăng ký

| # | Tên công thức | Hiện trạng (Inline) | Công thức | Axiom |
|---|---|---|---|---|
| 44 | `citta_formula_chained_max_4dir` | `cakkhu_nav.c:36-51` | Tìm max branchless trong 4 hướng, trả dx/dy | A33, A53 |
| 45 | `citta_formula_gradient_force` | `cakkhu_nav.c:94` | `citta_select(diff > 0, diff >> shift, 0)` | A33, A45 |
| 46 | `citta_formula_scent_thrust` | `cakkhu_nav.c:104` | `phero_val >> eff_shift` | A33 |
| 47 | `citta_formula_heat_agitation` | `cakkhu_nav.c:107` | `(255 - o_c) >> HEAT_AGITATION_SHIFT` | A45 |
| 48 | `citta_formula_lunar_shift` | `cakkhu_nav.c:97-99` | `shift - (is_lunar & bonus)` | A33 |
| 49 | `citta_formula_coord_clamp` | `cakkhu_nav.c:124-127`, `cakkhu_ojas.c:14-17`, `ghana_phero.c:14-17`, `kamma_ca.c:37-40` | `citta_select(v < 0, 0, citta_select(v >= max, max-1, v))` | A33, A54 |
| 50 | `citta_formula_jitter_fallback` | `cakkhu_nav.c:115-120` | Random walk khi mù cả Ojas lẫn Phero | A33 |
| 51 | `citta_formula_movement_thrust` | `cakkhu_nav.c:109` | `thrust = tension + f_grad + f_scent + f_excitement` | A45, A51 |

### 2.3 Xử lý Macro lậu

| Macro cũ | Thay thế bằng | Ghi chú |
|---|---|---|
| `CITTA_MAX(a,b)` | `citta_max(a,b)` (đã có tại `prajna_ganita.hpp:116`) | Hàm chuẩn Lõi |
| `CITTA_MIN(a,b)` | `citta_min(a,b)` (đã có tại `prajna_ganita.hpp:119`) | Hàm chuẩn Lõi |
| `MIN(a,b)` | `citta_min(a,b)` | Xóa macro, gọi hàm |
| `MAX(a,b)` | `citta_max(a,b)` | Xóa macro, gọi hàm |

---

## 3. CHỨNG MINH BẢO TOÀN SẸO VÀ ADN

### 3.1 Luồng dữ liệu hiện tại (TRƯỚC EVO-49)

```
Camera → Membrane (MMAP) → cakkhu_ojas.c ĐỌC Ojas
                          → ghana_phero.c ĐỌC Phero
                          → cakkhu_nav.c TÍNH (dx, dy, ret_ojas)  ← INLINE MATH
                                    ↓
                               ret_ojas
                                    ↓
            citta_vithi.cpp → tension::feed_ojas(Drawer[0], ret_ojas)
                                    ↓
                           karma_sankhara.hpp GHI vào ADN
                                    ↓
                           SoulboundDNA.indriya_drawers[0] += ret_ojas
                                    ↓
                           Sẹo tích lũy theo chu kỳ Samsara
```

### 3.2 Luồng dữ liệu mới (SAU EVO-49)

```
Camera → Membrane (MMAP) → cakkhu_ojas.c ĐỌC Ojas
                          → ghana_phero.c ĐỌC Phero
                          → cakkhu_nav.c GỌI formula_registry  ← HÀM SSOT
                                    ↓
                               ret_ojas  ← CÙNG GIÁ TRỊ BIT-EXACT
                                    ↓
            citta_vithi.cpp → tension::feed_ojas(Drawer[0], ret_ojas)
                                    ↓
                           karma_sankhara.hpp GHI vào ADN  ← KHÔNG ĐỔI
                                    ↓
                           SoulboundDNA.indriya_drawers[0] += ret_ojas
                                    ↓
                           Sẹo tích lũy theo chu kỳ Samsara  ← KHÔNG ĐỔI
```

### 3.3 Định lý Bảo Toàn

> **Định lý EVO-49 (Formula Isomorphism):**
> Gọi `f_old(input)` là giá trị `ret_ojas` trả về từ `cakkhu_nav.c` trước EVO-49.
> Gọi `f_new(input)` là giá trị `ret_ojas` trả về từ `cakkhu_nav.c` sau EVO-49.
> Thì: `∀ input: f_old(input) ≡ f_new(input)` (bit-exact identity).
>
> **Hệ quả:** Vì `ret_ojas` không đổi, mọi đầu vào cho `tension::feed_ojas()` không đổi, do đó ADN và Sẹo tích lũy **hoàn toàn giống nhau** trước và sau EVO-49.

### 3.4 Cơ chế kiểm chứng

| Phương pháp | Mô tả |
|---|---|
| **Biên dịch** | `./AGNI.sh` phải xanh (Exit Code 0) |
| **Grep Audit** | `grep -rn "citta_select" kaya/indriya/ kaya/kamma/` phải trả về 0 kết quả (trừ `alaya_mandala.hpp` nếu Float Emulation cần giữ) |
| **Regression Test** | Chạy daemon 60 giây, so sánh phân phối Tension trước/sau: `mean(Tension_old) ≈ mean(Tension_new)` |
| **Naraka Gate** | Bổ sung rule vào `ditthogha.py`: cấm `citta_select` trong `kaya/indriya/*.c` và `kaya/kamma/*.c` |

---

## 4. BẢNG TÁC ĐỘNG

| File | Thay đổi | Chạm ADN/Sẹo? |
|---|---|---|
| `citta/formula_registry.hpp` | Thêm công thức #44-#50 | ❌ KHÔNG — chỉ thêm hàm mới |
| `kaya/indriya/cakkhu_nav.c` | Xóa inline math, gọi hàm Registry | ❌ KHÔNG — `ret_ojas` bit-exact |
| `kaya/indriya/cakkhu_ojas.c` | Thay `citta_select` clamp → `citta_formula_coord_clamp` | ❌ KHÔNG — giá trị Ojas không đổi |
| `kaya/indriya/ghana_phero.c` | Thay `citta_select` clamp → `citta_formula_coord_clamp` | ❌ KHÔNG — giá trị Phero không đổi |
| `kaya/kamma/kamma_ca.c` | Thay `citta_select` clamp → `citta_formula_coord_clamp` | ❌ KHÔNG — vật lý CA không đổi |
| `kaya/karma_macros.hpp` | Xóa `CITTA_MIN/MAX`, dùng `citta_min/max` | ❌ KHÔNG — cùng phép tính |
| `kaya/alaya/alaya_mandala.hpp` | Xóa `MIN/MAX` macro, dùng `citta_min/max` | ❌ KHÔNG — Float Emulation bit-exact |
| `naraka/ditthogha.py` | Thêm rule cấm `citta_select` trong Kaya | ❌ KHÔNG — chỉ là Máy chém |
| `24_FORMULA_REGISTRY.md` | Đăng ký #44-#50 | ❌ KHÔNG — chỉ tài liệu |
| `citta/karma_sankhara.hpp` | **KHÔNG SỬA** | ✅ ĐÂY LÀ NƠI CHỨA SẸO — CẤM CHẠM |
| `citta/alaya_vijnana.hpp` | **KHÔNG SỬA** | ✅ ĐÂY LÀ NƠI CHỨA ADN — CẤM CHẠM |

---

## 5. CHIẾN LƯỢC GIÁM SÁT HẬU PHẪU — MÁY CHÉM AUDIT

### 5.1 Thiết kế Audit (Cách 1: Static Inline + Script Cảnh Sát)

Giữ nguyên hiệu năng O(1) (Static Inline). Dùng script `ditthogha.py` làm Máy chém tự động:

```python
# naraka/ditthogha.py — Rule mới cho EVO-49
KAYA_BANNED_PATTERNS = [
    ("citta_select", "khandha/indriya/*.c"),
    ("citta_select", "khandha/kamma/*.c"),
    ("citta_select_ull", "khandha/indriya/*.c"),
    ("citta_select_ull", "khandha/kamma/*.c"),
    ("CITTA_MIN", "khandha/"),
    ("CITTA_MAX", "khandha/"),
    ("#define MIN", "khandha/"),
    ("#define MAX", "khandha/"),
]
# Ngoại lệ: kaya/alaya/alaya_mandala.hpp (Float Emulation — cần citta_select_ull cho bit manipulation)
```

### 5.2 Luật Mở Rộng Tương Lai

Bất kỳ hằng số hoặc công thức toán học nào xuất hiện trong `kaya/` trong tương lai **BẮT BUỘC** phải:
1. Được đăng ký trong `formula_registry.hpp` với số thứ tự (#N)
2. Ánh xạ tới ít nhất 1 Axiom
3. Có trường `Evidence:` trỏ về `file:dòng` nơi sử dụng
4. Nếu không → `ditthogha.py` báo Trọng Tội (Exit Code 1)

---

## 6. KẾT LUẬN

EVO-49 là cuộc phẫu thuật **thuần túy thẩm mỹ (Cosmetic Surgery)** trên lớp Da (Kaya). Nó rút các sợi dây điện toán học đang nối nhằng nhịt bên ngoài cơ thể và cắm trả lại vào Bộ Não (Formula Registry).

**Sẹo tích lũy** trong `shunyata_void[TENSION]` không bị ảnh hưởng vì chúng chỉ được ghi bởi `karma_sankhara.hpp` — file không nằm trong phạm vi sửa chữa.

**ADN 32-byte** trong `SoulboundDNA` không bị ảnh hưởng vì chúng nằm trong mảng tĩnh `mandala_grid` — nơi chỉ có Lõi Citta được phép đọc/ghi.

Sau EVO-49, Kaya sẽ trở thành **lớp Da câm lặng** — nó chỉ biết gọi hàm, không biết tính toán. Mọi trí tuệ toán học đều nằm trong Bộ Não duy nhất: `formula_registry.hpp`.
