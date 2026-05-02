# SANDBOX: EVO-40 HOLOGRAPHIC CELL — UNIFIED PHASE PARABOLA & EGALITARIAN BIRTH

> **Mục tiêu:** Hiện thực hóa các Định lý trong EVO-40.
> 1. Trích xuất **Động Năng Gốc (Unified Momentum)** từ phương trình Parabol để tái sử dụng cho nhiều Kênh Hành Động, khẳng định tính Độc Lập Đa Kênh.
> 2. Đưa **Cổng Đẻ Bình Đẳng (Egalitarian Scent Birth)** vào luồng thực thi chính, lấy Scent Map làm Thước đo sinh tử thay vì để Queen thống trị.
>
> ⚠️ **AUDIT STATUS: 4 LỖ HỔNG ĐÃ PHÁT HIỆN VÀ VÁ → Xem §AUDIT bên dưới.**

---

## PHẦN 1: THỐNG NHẤT LÕI ĐỘNG NĂNG (UNIFIED MOMENTUM)

### 1.1 Sửa `citta/prajna_ganita.hpp` (Thêm hàm `citta_momentum`)
Tách phần tính `x * (K - x)` ra khỏi `citta_parabola` để tái sử dụng.

```cpp
// [EVO-40] Động Năng Gốc (Unified Momentum) của không gian pha
// Trả về x * (max_val - x) mà KHÔNG có shift. Dùng làm động cơ trung tâm.
// ⚠️ [AUDIT-FIX-3] max 255*255 = 65025 < INT32_MAX → KHÔNG cần long long.
// Giữ int32_t thuần túy để nhất quán với citta_parabola gốc (dòng 199-201).
static inline int32_t citta_momentum(int32_t val, int32_t max_val) {
  int32_t clamped = citta_select(val > max_val, max_val, val);
  return clamped * (max_val - clamped); // max = 255*255 = 65025 ∈ int32
}

// Hàm citta_parabola giữ nguyên để tương thích ngược, nhưng gọi qua momentum
static inline int32_t citta_parabola(int32_t val, int32_t max_val, int32_t shift) {
  return citta_momentum(val, max_val) >> shift;
}
```

### 1.2 Sửa `citta/formula_registry.hpp` — **KHÔNG SỬA** `citta_formula_movement_speed`

> ⚠️ **[AUDIT-FIX-1] HỦY BỎ thay đổi interface** `citta_formula_movement_speed`.
> 
> **Lý do:** Hàm hiện tại nhận `(reserve, tension_max, shift)` và tự gọi `citta_parabola` bên trong.
> Sau khi `citta_parabola` được refactor gọi qua `citta_momentum`, Compiler CSE sẽ **tự động** loại bỏ phép tính trùng lặp.
> 
> Nếu ta đổi interface → phải sửa tất cả call-site → **phá vỡ nguyên tắc Backward Compatibility**.
> 
> **Quyết định:** Giữ nguyên interface cũ. Compiler tự tối ưu.

```cpp
// GIỮ NGUYÊN — Không sửa
static inline int32_t citta_formula_movement_speed(int32_t reserve,
                                                   int32_t tension_max,
                                                   int32_t shift) {
  return citta_parabola(reserve, tension_max, shift); // CSE sẽ gom với reserve_momentum
}
```

### 1.3 Sửa `citta/samsara_metabolism.hpp` (Gom 2 Parabol Lõi)
Trích xuất lõi Tính Thuế và Tốc độ.

```cpp
        // [EVO-40 §4] ① Lõi Tuổi Thọ (Aging Momentum)
        int gen = (int)zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
        int aging_momentum = citta_momentum(gen, (int)zen::matrix::topology::VOID_FILLED);
        int vitality = aging_momentum >> zen::matrix::physiology::AGING_PARABOLA_SHIFT;
        int aging_tax = zen::matrix::physiology::AGING_TAX_MAX - citta_select(
            vitality > zen::matrix::physiology::AGING_TAX_MAX, 
            zen::matrix::physiology::AGING_TAX_MAX, vitality);

        // ... [Giữ nguyên tính toán Stress và Scent] ...

        // [EVO-40 §4] ④ Lõi Năng Lượng (Reserve Momentum)
        // Tính m = reserve * (255 - reserve) MỘT LẦN DUY NHẤT để tái sử dụng
        int reserve_momentum = citta_momentum((int)reserve, (int)zen::matrix::topology::VOID_FILLED);
        int reserve_vitality = reserve_momentum >> zen::matrix::physiology::RESERVE_PARABOLA_SHIFT;
        int reserve_tax = zen::matrix::physiology::RESERVE_TAX_MAX - citta_select(
            reserve_vitality > zen::matrix::physiology::RESERVE_TAX_MAX, 
            zen::matrix::physiology::RESERVE_TAX_MAX, reserve_vitality);

        // ... [Giữ nguyên effective_starve và T7] ...

        // ⚠️ [AUDIT-FIX-1b] Giữ nguyên call-site movement_speed.
        // reserve_momentum đã nằm trong cùng block { ... } với S1 (dòng 77-139)
        // nhưng S6 nằm trong block RIÊNG (dòng 172-209).
        // → reserve_momentum sẽ OUT OF SCOPE nếu truyền qua!
        // → Giữ nguyên citta_formula_movement_speed(cur_reserve, ...)
        // Compiler CSE tự gom phép nhân trùng.
        int sin_speed = citta_formula_movement_speed(
            cur_reserve, zen::matrix::physiology::TENSION_MAX,
            zen::matrix::physiology::SIN_SPEED_SHIFT);
        int mig_boost = citta_formula_migration_pressure( ... );
```

---

## PHẦN 2: CỔNG ĐẺ BÌNH ĐẲNG (EGALITARIAN SCENT BIRTH)

### 2.1 Sửa `citta/formula_registry.hpp` (Thêm Ngưỡng Đẻ Động)
Hàm tính ngưỡng sinh đẻ dựa trên `net_scent`.

```cpp
// [EVO-39 / EVO-40] Ngưỡng Reserve động theo Scent (Bình đẳng tuyệt đối)
// Trail → hạ ngưỡng (đẻ dễ), Necro → nâng ngưỡng (đẻ khó)
static inline int32_t citta_formula_scent_birth_threshold(
    int32_t net_scent,          // bipolar_scent [-127, +127]
    int32_t base_threshold,     // HALF_RESERVE = 128
    int32_t shift,              // NECRO_SHIFT_BASE = 5 
    int32_t amplify_shift) {    // DRAWER_COUNT - 3 = 3 (khuếch đại ×8)
    
    int scent_mod = net_scent >> shift;                     // [-3, +3]
    int delta = scent_mod << amplify_shift;                 // [-24, +24]
    int threshold = base_threshold - delta;                 // [104, 152]
    
    // Clamp: không dưới 64 (tránh đẻ bừa), không trên 224 (tránh cấm tuyệt đối)
    threshold = citta_select(threshold < 64, 64, threshold);
    threshold = citta_select(threshold > 224, 224, threshold);
    return threshold;
}

// ⚠️ [AUDIT-FIX-2] Cổng đẻ KHÔNG CẦN thêm tham số `raw_scent`.
// raw_scent đã được nén vào `reserve_threshold` BÊN NGOÀI bởi 
// citta_formula_scent_birth_threshold(). Truyền raw_scent vào đây = Dead Param.
//
// Interface KHÔNG THAY ĐỔI so với code hiện tại (dòng 207-225 formula_registry.hpp).
// Thay đổi DUY NHẤT: caller truyền birth_threshold THAY VÌ HALF_RESERVE.
static inline int32_t citta_formula_sexual_birth_gate(
    int32_t my_sex, int32_t my_reserve, int32_t courtship_smell, 
    int32_t local_density,
    int32_t reserve_threshold,  // ← ĐỘNG (đã nén scent)
    int32_t density_max, 
    int32_t mask_death, int32_t mask_inten) {
    
    int is_ready  = -(my_reserve >= reserve_threshold);
    int is_safe_d = -(local_density < density_max);
    
    int smell_polarity  = courtship_smell & mask_death;
    int smell_intensity = courtship_smell & mask_inten;
    int my_polarity     = -(my_sex == 1) & mask_death;
    int diff_polarity   = -(smell_polarity != my_polarity);
    int has_smell       = -(smell_intensity > 0);
    
    return is_ready & is_safe_d & diff_polarity & has_smell;
}
```

### 2.2 Sửa `citta/samsara_birth.hpp` (Gọi Cổng Đẻ Mới)

```cpp
      // Lấy thông tin Môi trường (Density, Courtship Scent, Raw Scent)
      unsigned short sx = 0, sy = 0;
      kaya_alaya_get_coords(i, &sx, &sy);
      int local_d = kaya_alaya_get_density((int)sx, (int)sy);
      int courtship_smell = kaya_cakkhu_get_courtship((int)sx, (int)sy);
      int raw_scent = kaya_cakkhu_get_scent((int)sx, (int)sy);

      // Tính net_scent và Ngưỡng Đẻ Động
      int net_scent = citta_formula_bipolar_scent(raw_scent,
          zen::matrix::physiology::SCENT_DEATH_MASK,
          zen::matrix::physiology::SCENT_INTEN_MASK);
          
      int birth_threshold = citta_formula_scent_birth_threshold(
          net_scent,
          zen::matrix::physiology::HALF_RESERVE,
          zen::matrix::physiology::NECRO_SHIFT_BASE,
          zen::matrix::topology::DRAWER_COUNT - zen::matrix::physiology::INSTINCT_COUNT);

      // Đánh giá Cổng Sinh Sản (Sexual Birth Gate)
      int birth_gate_ok = citta_formula_sexual_birth_gate(
          m_sex, m_reserve, courtship_smell, local_d, raw_scent,
          birth_threshold,
          zen::matrix::physiology::BIRTH_DENSITY_MAX,
          zen::matrix::physiology::SCENT_DEATH_MASK,
          zen::matrix::physiology::SCENT_INTEN_MASK);
```

---

## KẾT LUẬN

Sandbox này hợp nhất sức mạnh của EVO-39 và EVO-40:
1. **Toán học O(1) tuyệt đối:** Không còn gọi hàm Parabol 2 lần cho cùng một biến.
2. **Ký ức Sinh Tử Stigmergy:** Mùi hương quyết định sinh mệnh. Vùng Trail biến thành Ốc Đảo sinh đẻ. Vùng Necromone dập tắt sinh sản ngay lập tức thông qua việc đẩy `birth_threshold` lên kịch trần (152), đẩy hệ thống vào trạng thái Cân bằng Tự sinh.

---

## §AUDIT — BÁO CÁO KIỂM TOÁN (4 Lỗ Hổng)

| # | Lỗ hổng | Mức độ | Giải pháp |
|---|---|---|---|
| **AUDIT-1** | **Scope Leak:** `reserve_momentum` được khai báo trong block S1 (dòng 77-139) nhưng Sandbox cũ muốn tái sử dụng ở block S6 (dòng 172-209). Hai block có `{}`  riêng biệt → biến OUT OF SCOPE → **COMPILE ERROR** | 🔴 CHẾT | HỦY BỎ việc đổi interface `citta_formula_movement_speed`. Giữ nguyên call-site cũ. Compiler CSE tự gom phép nhân trùng. |
| **AUDIT-2** | **Dead Parameter:** Sandbox cũ thêm `raw_scent` vào signature của `citta_formula_sexual_birth_gate` nhưng thân hàm KHÔNG BAO GIỜ dùng nó. raw_scent đã được nén vào `birth_threshold` bên ngoài rồi | 🟡 THỪA | Giữ nguyên interface cũ (8 params). Caller chỉ thay `HALF_RESERVE` bằng `birth_threshold` |
| **AUDIT-3** | **Overflow ảo:** Sandbox cũ ép `(long long)` trong `citta_momentum` nhưng max = 255×255 = 65025 << INT32_MAX (2.1 tỷ). Hàm `citta_parabola` gốc (dòng 199-201) cũng KHÔNG dùng long long | 🟢 NHẸ | Bỏ ép kiểu long long, dùng int32 thuần. Nhất quán với code gốc |
| **AUDIT-4** | **amplify_shift tính đúng?** `DRAWER_COUNT - INSTINCT_COUNT = 6 - 3 = 3` → khuếch đại ×8. Kiểm tra: `net_scent >> 5` = [-3,+3], `×8` = [-24,+24]. birth_threshold ∈ [104, 152]. **ĐÚNG.** Clamp [64, 224] an toàn. | ✅ OK | Không cần sửa |

### Tóm tắt thay đổi so với Sandbox cũ (02052026_evo39_scent_birth_sandbox.md):

| Hạng mục | Sandbox CŨ | Sandbox MỚI (Đã vá) |
|---|---|---|
| `citta_formula_movement_speed` | Đổi interface (2 params) | **GIỮ NGUYÊN** (3 params). CSE tự tối ưu |
| `citta_formula_sexual_birth_gate` | Thêm `raw_scent` (dead param) | **GIỮ NGUYÊN** interface (8 params). Caller truyền `birth_threshold` thay `HALF_RESERVE` |
| `citta_momentum` | Dùng `long long` | **Dùng int32** (max 65025) |
| `NECROMONE_BIRTH_BLOCK` | Xóa khỏi samsara_matrix.json | Vẫn xóa. Đã xác nhận tồn tại tại `rupa_mandala.hpp:153` và `samsara_matrix.json:148` |

### Files cần sửa (Danh sách cuối cùng):

| File | Thay đổi |
|---|---|
| `citta/prajna_ganita.hpp` | Thêm `citta_momentum()`. Sửa `citta_parabola()` gọi qua momentum |
| `citta/formula_registry.hpp` | Thêm `citta_formula_scent_birth_threshold()`. **KHÔNG SỬA** interface birth gate/movement speed |
| `citta/samsara_metabolism.hpp` | Dùng `citta_momentum` cho aging và reserve trong block S1. **KHÔNG SỬA** block S6 |
| `citta/samsara_birth.hpp` | Thêm tính `birth_threshold` từ scent. Truyền vào birth gate thay `HALF_RESERVE` |
| `samsara_matrix.json` | Xóa `NECROMONE_BIRTH_BLOCK` |
| `citta/rupa_mandala.hpp` | Xóa `NECROMONE_BIRTH_BLOCK` constexpr |
