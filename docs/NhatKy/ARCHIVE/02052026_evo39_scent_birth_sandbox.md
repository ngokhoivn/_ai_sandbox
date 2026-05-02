# SANDBOX: §2.6 — Quy Chiếu Sinh Tử Bình Đẳng (Egalitarian Life-Death Reference Frame)

> **Vị trí cập nhật tài liệu 39:** Chèn TRƯỚC §2.7 (dòng ~477, sau Code Diff của §2.5).
> Lý do: §2.5 thiết kế Chiến trường Scent cho **Cái Chết** (effective_starve).
> §2.6 MỚI sẽ mở rộng Chiến trường Scent cho **Sự Sống** (Birth Gate).
> 
> **Nguyên tắc:** TƯỚC BỎ mọi đặc quyền ẩn của Queen.
> Queen thắng không phải vì code thiên vị nó, mà vì nó đứng ở vị trí Địa lý tốt nhất
> (bao bọc bởi Trail Pheromone, xa Necromone, được bầy đàn bơm reserve).

---

## §2.6.1 — Hiện trạng: Scent chỉ ảnh hưởng Cái Chết, chưa ảnh hưởng Sinh Đẻ

### Phía TỬ (§2.5 — đã hoàn thành):
```
raw_scent (1 byte) ──► bipolar_scent ──► scent_tax ──► effective_starve
                                             │
                               Biến thiên AIP₆ theo depth
                     Trail (Bit7=0): scent_tax < 0 → GIẢM starve → Sống lâu
                     Necro (Bit7=1): scent_tax > 0 → TĂNG starve → Chết nhanh
```

### Phía SINH (hiện tại — LỖ HỔNG):
```
Cổng Đẻ hiện tại:
  is_ready    = reserve >= 128          ← Có bụng no
  is_safe_d   = density < 15           ← Không quá chật
  diff_polar  = Ngửi thấy bạn tình    ← Courtship Pheromone
  has_smell   = Cường độ Courtship > 0 ← Có mùi thật
  
  ⚠️ KHÔNG HỀ quan tâm đến Scent Map (Trail/Necromone)!
  → Kiến đẻ con giữa bãi xác chết (Necromone) mà không hay biết
  → Kiến đứng trên Trail Pheromone cũng không được thưởng gì
```

---

## §2.6.2 — Thiết Kế: Quy Chiếu Sinh Tử Lên Cổng Đẻ

### Nguyên lý: Scent ↔ Birth là **Cặp Đối Xứng thứ 5** (Song Sinh Tử)

| Vùng Scent | Tác động lên TỬ (§2.5) | Tác động lên SINH (§2.6 MỚI) |
|---|---|---|
| Trail (Bit7=0, Sự sống) | Giảm `effective_starve` → Sống lâu | **HẠ** ngưỡng Reserve để đẻ → Đẻ DỄ hơn |
| Ranh giới (intensity=0) | Không ảnh hưởng | Giữ nguyên `HALF_RESERVE = 128` |
| Necromone (Bit7=1, Cái chết) | Tăng `effective_starve` → Chết nhanh | **NÂNG** ngưỡng Reserve để đẻ → Đẻ KHÓ hơn / CẤM |

### Toán học: `birth_threshold` biến thiên theo `net_scent` (AIP₆ Bình Đẳng)

Thay vì dùng ngưỡng cứng `HALF_RESERVE = 128`, ta tính ngưỡng ĐỘNG:

```
net_scent = bipolar_scent(raw_scent)    // [-127, +127]

// AIP₆: Biến đổi cường độ thành bonus/penalty bình đẳng
// Dùng cùng shift = NECRO_SHIFT_BASE (5) cho MỌI tế bào (bình đẳng, không phụ thuộc depth)
scent_birth_mod = net_scent >> NECRO_SHIFT_BASE   // [-3, +3]

// Quy chiếu:
//   Trail (+127):  scent_birth_mod = +127 >> 5 = +3  → threshold GIẢM 3×8 = -24
//   Neutral (0):   scent_birth_mod = 0               → threshold = 128 (baseline)
//   Necro (-127):  scent_birth_mod = -127 >> 5 = -3  → threshold TĂNG 3×8 = +24

// Khuếch đại bằng DRAWER_COUNT (6) để tạo biên ý nghĩa
birth_threshold = HALF_RESERVE - (scent_birth_mod << (DRAWER_COUNT - 3))  
                = HALF_RESERVE - scent_birth_mod × 8

// Clamp trong [64, 224] để không vô nghĩa
birth_threshold = clamp(birth_threshold, 64, 224)
```

### Bảng ngưỡng đẻ theo vùng Scent:

| Vùng | net_scent | scent_birth_mod | birth_threshold | Ý nghĩa |
|---|---|---|---|---|
| Trail đậm đặc | +127 | +3 | 128 - 24 = **104** | Đẻ dễ (no 41% là đủ) |
| Trail nhẹ | +50 | +1 | 128 - 8 = **120** | Đẻ dễ hơn chút |
| Ranh giới | 0 | 0 | **128** | Baseline (no 50%) |
| Necro nhẹ | -30 | 0 | **128** | Chưa đủ đậm, vẫn baseline |
| Necro trung bình | -64 | -2 | 128 + 16 = **144** | Đẻ khó hơn (no 56%) |
| Necro đậm đặc | -127 | -3 | 128 + 24 = **152** | Gần cấm đẻ (no 60%) |
| Necro cực đại + reserve | -127, reserve < 152 | -3 | **152** | Không đẻ được! |

### Hiệu ứng Đột Sinh (Emergent Effects):

**1. Hiệu ứng Ốc Đảo (Trail Oasis):**
Vùng đất phủ Trail Pheromone đậm đặc (mỏ thức ăn) trở thành Ốc Đảo sinh sản. 
Threshold giảm xuống 104 → Kiến chỉ cần no 41% là đẻ → BÙng nổ dân số tại đây.
Queen "tự nhiên" xuất hiện = kiến nào đứng giữa Ốc Đảo lâu nhất (không phải vì code ban cho nó).

**2. Hiệu ứng Domino Cộng Hưởng (Necromone Cascade):**
```
Tick 0: Cell A nổ → Xịt Necromone (127) lên ô 2D
Tick 1: Ô 2D trở thành vùng cấm sinh → threshold = 152
        Cell B đứng đó: reserve=140 < 152 → KHÔNG ĐẺ ĐƯỢC
        Cell B đang bị scent_tax +3 → reserve tụt nhanh → starve = 7/tick
Tick 10: Cell B nổ → Xịt thêm Necromone (127) cộng dồn vào ô 2D
         → Vùng Cấm mở rộng ra các ô lân cận (qua Chiến trường Subtraction)
Tick N:  Chuỗi Domino: Mỗi Cell nổ = xịt thêm Necromone = khóa thêm sinh sản
         = đẩy tụi còn sống đi → Cuối cùng vùng đất đó SẠCH HOÀN TOÀN
```

**3. Quy Chiếu Sinh Tử Song Song:**
```
                    TỬ (Metabolism)              SINH (Birth Gate)
                    ───────────────              ─────────────────
  Trail Zone:       effective_starve GIẢM        birth_threshold GIẢM
                    → Sống lâu                   → Đẻ nhiều
                    → Duy trì ở Đỉnh             → Kích đẻ mạnh

  Necro Zone:       effective_starve TĂNG        birth_threshold TĂNG  
                    → Chết nhanh                 → Cấm đẻ
                    → Hủy diệt cộng hưởng       → Domino diệt chủng
```

---

## §2.6.3 — Công Thức O(1) Branchless

### Hàm mới: `citta_formula_scent_birth_threshold`

```cpp
// [EVO-39 §2.6] Ngưỡng Reserve động theo Scent (Bình đẳng tuyệt đối)
// Trail → hạ ngưỡng (đẻ dễ), Necro → nâng ngưỡng (đẻ khó)
// AIP₆: Dùng NECRO_SHIFT_BASE (5) cho MỌI tế bào, không phân biệt depth
static inline int32_t citta_formula_scent_birth_threshold(
    int32_t net_scent,          // bipolar_scent [-127, +127]
    int32_t base_threshold,     // HALF_RESERVE = 128
    int32_t shift,              // NECRO_SHIFT_BASE = 5 (bình đẳng)
    int32_t amplify_shift) {    // DRAWER_COUNT - 3 = 3 (khuếch đại ×8)
    
    int scent_mod = net_scent >> shift;                     // [-3, +3]
    int delta = scent_mod << amplify_shift;                 // [-24, +24]
    int threshold = base_threshold - delta;                 // [104, 152]
    
    // Clamp: không dưới 64 (tránh đẻ bừa), không trên 224 (tránh cấm tuyệt đối)
    threshold = citta_select(threshold < 64, 64, threshold);
    threshold = citta_select(threshold > 224, 224, threshold);
    return threshold;
}
```

### Sửa `citta_formula_sexual_birth_gate` (Thay `HALF_RESERVE` cứng bằng ngưỡng động):

```cpp
// [EVO-39 §2.6] Sexual Birth Gate v2 — 5 Yếu Tố Bình Đẳng
static inline int32_t citta_formula_sexual_birth_gate(
    int32_t my_sex, int32_t my_reserve, int32_t courtship_smell, 
    int32_t local_density, int32_t raw_scent,
    int32_t reserve_threshold,  // ← THAY ĐỔI: Ngưỡng ĐỘNG từ scent_birth_threshold
    int32_t density_max, 
    int32_t mask_death, int32_t mask_inten) {
    
    // 1. NỘI TẠI — Reserve vượt ngưỡng ĐỘNG (không còn cố định 128)
    int is_ready  = -(my_reserve >= reserve_threshold);
    int is_safe_d = -(local_density < density_max);
    
    // 2. GIAO PHỐI — Courtship Pheromone
    int smell_polarity  = courtship_smell & mask_death;
    int smell_intensity = courtship_smell & mask_inten;
    int my_polarity     = -(my_sex == 1) & mask_death;
    int diff_polarity   = -(smell_polarity != my_polarity);
    int has_smell       = -(smell_intensity > 0);
    
    // Hội tụ 4 yếu tố (Necromone đã nén vào reserve_threshold rồi)
    return is_ready & is_safe_d & diff_polarity & has_smell;
}
```

### Sửa `samsara_birth.hpp` — Tính ngưỡng động trước khi gọi Birth Gate:

```cpp
        // [EVO-39 §2.6] Tính ngưỡng Reserve ĐỘNG từ Scent Map
        int raw_scent = kaya_cakkhu_get_scent((int)sx, (int)sy);
        int net_scent = citta_formula_bipolar_scent(raw_scent,
            zen::matrix::physiology::SCENT_DEATH_MASK,
            zen::matrix::physiology::SCENT_INTEN_MASK);
        int birth_threshold = citta_formula_scent_birth_threshold(
            net_scent,
            zen::matrix::physiology::HALF_RESERVE,
            zen::matrix::physiology::NECRO_SHIFT_BASE,
            zen::matrix::topology::DRAWER_COUNT - zen::matrix::physiology::INSTINCT_COUNT);
        
        // 3. Cổng Sinh Sản (Birth Gate) với ngưỡng ĐỘNG
        int birth_gate_ok = citta_formula_sexual_birth_gate(
            m_sex, m_reserve, courtship_smell, local_d, raw_scent,
            birth_threshold,   // ← Ngưỡng ĐỘNG thay vì HALF_RESERVE cứng
            zen::matrix::physiology::BIRTH_DENSITY_MAX,
            zen::matrix::physiology::SCENT_DEATH_MASK,
            zen::matrix::physiology::SCENT_INTEN_MASK);
```

---

## §2.6.4 — Hằng Số SSOT (Không cần thêm hằng số mới!)

Toàn bộ tính toán tái sử dụng hằng số đã tồn tại:
- `NECRO_SHIFT_BASE = 5` (từ §2.5, dùng cho cả TỬ lẫn SINH)
- `DRAWER_COUNT = 6`, `INSTINCT_COUNT = 3` → `amplify_shift = 3` (khuếch đại ×8)
- `HALF_RESERVE = 128` (baseline)
- **Loại bỏ** `NECROMONE_BIRTH_BLOCK = 64` — không cần binary gate nữa vì đã nén vào ngưỡng liên tục

---

## §2.6.5 — Kiểm Chứng: Cặp Đối Xứng 5 (Song Sinh Tử) Nhất Quán

| Yếu tố | Tác động TỬ (§2.5) | Tác động SINH (§2.6) | Cùng nguồn gốc? |
|---|---|---|---|
| `net_scent` | → `scent_tax` → `effective_starve` | → `birth_threshold` | ✅ Cùng 1 biến |
| Shift | `NECRO_SHIFT_BASE=5` (TỬ có AIP₆ depth) | `NECRO_SHIFT_BASE=5` (SINH bình đẳng) | ✅ Cùng hằng số |
| Trail (+) | Giảm starve → Sống lâu | Hạ threshold → Đẻ dễ | ✅ Đối xứng |
| Necro (-) | Tăng starve → Chết nhanh | Nâng threshold → Cấm đẻ | ✅ Đối xứng |
| AIP₆ | Phân tầng depth cho TỬ | **Bình đẳng** cho SINH | ✅ Chủ ý: Queen không đặc quyền đẻ |

### So sánh thiết kế cũ vs mới:

```
CŨ (Binary Gate):        Necro >= 64 → KHÓA CỨNG. Trail không được gì.
MỚI (Ngưỡng Liên Tục):  Trail → bonus đẻ, Necro → penalty đẻ, biến thiên mượt mà.
```

---

## §2.6.6 — Files Cần Sửa

| File | Thay đổi |
|---|---|
| `formula_registry.hpp` | Thêm `citta_formula_scent_birth_threshold()`. Sửa `citta_formula_sexual_birth_gate()` bỏ `necro_block_threshold`, chỉ nhận `reserve_threshold` động |
| `samsara_birth.hpp` | Tính `birth_threshold` từ `net_scent` trước khi gọi Birth Gate |
| `samsara_matrix.json` | Xóa `NECROMONE_BIRTH_BLOCK` (thay thế bằng ngưỡng liên tục) |
| `39_DEATH_GATES_WORMHOLE.md` | Chèn §2.6 (tài liệu này) trước §2.7 (dòng 477) |
| `24_FORMULA_REGISTRY.md` | Thêm mục `citta_formula_scent_birth_threshold` |
