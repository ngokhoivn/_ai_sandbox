# 🏜️ Bãi Thử: Trụ 4 - Môi Trường Tàn Khốc (The Grid Authority) — v2 RÀ SOÁT

Dưới đây là các `raw diff` để thực thi Trụ 4, đã được rà soát lần cuối.

## 0. BẢNG LỖ HỔNG ĐÃ PHÁT HIỆN & VÁ

| # | Lỗ Hổng | File | Giải Pháp |
|---|---|---|---|
| 1 | Khai báo trùng `cur_w`, `nxt_w` (L222-224 đã có sẵn) | `kamma_ca.c` | **GỘP** Solar Evap vào phép trừ `water_cost` hiện có, KHÔNG khai báo biến mới |
| 2 | Quorum gọi `kaya_alaya_get_coords` lần 2 (L42 đã gọi rồi) | `metabolism.hpp` | **TÁI SỬ DỤNG** `t6_sx, t6_sy` đã có sẵn |
| 3 | Quorum chỉ chia `calm_amount` nhưng KHÔNG chia `food_only` (L87) — lượng thức ăn thực sự bị hút | `metabolism.hpp` | **Áp Quorum vào `food_only`** trước khi tính `aortic_feed`, `toxic_dose`, `is_feeding` |
| 4 | Quorum khai báo `cx, cy` mới ở block con — `t6_sx, t6_sy` đã có sẵn ở cùng scope | `metabolism.hpp` | Xóa khai báo thừa, dùng `t6_sx, t6_sy` |

---

## 1. RAW DIFF: Thiêu Rụi & Bốc Hơi (`kaya/kamma/kamma_ca.c`)

Sửa lỗ hổng #1: Gộp Solar Evaporation vào phép trừ `water_cost` hiện có (L221-224).

**Trước:**
```cpp
            // Tiêu hao Nước (INV-CORE-127: Bảo toàn — rửa độc tốn nước)
            int water_cost = (wash_amt + g_decomp) >> 1;
            int cur_w = w_buffer[idx];
            int nxt_w = cur_w - water_cost;
            w_buffer[idx] = (zen_u8)(nxt_w & -(nxt_w > 0));

            // Ghi ngược 3 kênh R,G,B (giữ nguyên A)
            rgba_mem[idx] = ((zen_u32)(rgba_mem[idx] & 0xFF000000))
                          | ((zen_u32)new_b << 16)
                          | ((zen_u32)new_g << 8)
                          | (zen_u32)new_ojas;
```

**Sau:**
```cpp
            // ════════════════════════════════════════════════════════════
            // [EVO-66 Phase C] Tiêu hao Nước + SOLAR HEAT
            // INV-CORE-127 (Bảo toàn) + INV-CORE-129 (Entropy Sink)
            // Nước bốc hơi SOLAR_EVAP mỗi tick (Mũi tên thời gian)
            // ════════════════════════════════════════════════════════════
            int water_cost = (wash_amt + g_decomp) >> 1;
            int cur_w = w_buffer[idx];
            int nxt_w = cur_w - water_cost - SOLAR_EVAP; // [EVO-66] Bốc hơi
            w_buffer[idx] = (zen_u8)(nxt_w & -(nxt_w > 0));

            // [EVO-66 Phase C] Mồi khô héo nếu không có Nước bảo vệ
            int is_dry = -(w_buffer[idx] == 0);
            int burn_ojas = new_ojas - (SOLAR_BURN & is_dry);
            new_ojas = burn_ojas & -(burn_ojas > 0); // Clamp >= 0

            // Ghi ngược 3 kênh R,G,B (giữ nguyên A)
            rgba_mem[idx] = ((zen_u32)(rgba_mem[idx] & 0xFF000000))
                          | ((zen_u32)new_b << 16)
                          | ((zen_u32)new_g << 8)
                          | (zen_u32)new_ojas;
```

**Hằng số `SOLAR_EVAP` và `SOLAR_BURN` cần khai báo ở đầu file `kamma_ca.c`:**
```cpp
// [EVO-66 Phase C] Solar Heat Constants
#define SOLAR_EVAP 2  // Nước bốc hơi 2 đơn vị/tick (toàn cục)
#define SOLAR_BURN 1  // Mồi khô héo 1 đơn vị/tick (chỉ khi Water=0)
```

---

## 2. RAW DIFF: Quorum 2-Pass (`citta/samsara_metabolism.hpp`)

Sửa lỗ hổng #2, #3, #4: Áp Quorum vào `food_only` trước khi tính toán.

### 2a. Khai báo Quorum Grid (Đầu hàm `phase_metabolism`)

Vị trí: **trước vòng lặp for chính** (trước dòng `for (long i = 0; i < zen::genome::active_cell_count; ++i)`).

```cpp
  // ════════════════════════════════════════════════════════
  // [EVO-66 §Trụ4] QUORUM 2-PASS: Chia mồi công bằng (INV-CORE-131)
  // Pass 1: Đếm số kiến trên mỗi ô lưới
  // ════════════════════════════════════════════════════════
  static unsigned char quorum_grid[CAKKHU_H * CAKKHU_W]; // 16KB tĩnh
  __builtin_memset(quorum_grid, 0, sizeof(quorum_grid));
  for (long qi = 0; qi < zen::genome::active_cell_count; ++qi) {
    zen::genome::current_dna = zen::genome::mandala_grid[qi];
    int qi_gen = (int)zen::genome::current_dna
                     .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
    int qi_alive = -(qi_gen > 0);
    unsigned short qx = 0, qy = 0;
    kaya_alaya_get_coords(qi, &qx, &qy);
    int safe_qx = citta_formula_coord_clamp(qx, CAKKHU_W);
    int safe_qy = citta_formula_coord_clamp(qy, CAKKHU_H);
    int q_idx = safe_qy * CAKKHU_W + safe_qx;
    int q_val = quorum_grid[q_idx];
    q_val = citta_select((q_val < 255) & qi_alive, q_val + 1, q_val);
    quorum_grid[q_idx] = (unsigned char)q_val;
  }
```

### 2b. Áp Quorum vào `food_only` (Sửa tại dòng 87)

**Trước (L87-88):**
```cpp
      int food_only = kaya_cakkhu_get_ojas(t6_sx, t6_sy);
```

**Sau:**
```cpp
      int raw_food = kaya_cakkhu_get_ojas(t6_sx, t6_sy);
      // [EVO-66 §Trụ4] Quorum Fair Share: Chia đều cho đồng loại cùng ô
      int q_idx = citta_formula_coord_clamp(t6_sy, CAKKHU_H) * CAKKHU_W
                + citta_formula_coord_clamp(t6_sx, CAKKHU_W);
      int local_quorum = citta_select(quorum_grid[q_idx] > 0, quorum_grid[q_idx], 1);
      int food_only = raw_food / local_quorum;
```

Bằng cách này, **MỌI** downstream (aortic_feed, toxic_dose, is_feeding, calm_amount, reserve) đều tự động nhận giá trị đã chia đều. Không cần sửa thêm bất kỳ dòng nào phía dưới.

### 2c. Xóa bỏ: KHÔNG CÒN CẦN sửa `calm_amount` hay `is_feeding`

Vì `food_only` đã bị chia ngay từ nguồn, các biến sau đây tự động đúng:
- `ojas_feed` (L90-91): Dùng `food_only` → đã chia.
- `toxic_dose` (L106): Dùng `food_only` → đã chia.
- `is_feeding` (L120): Dùng `food_only` → đã chia.
- `calm_amount` (L297-298): Dùng `ojas_feed` → đã chia.

**Không cần thêm diff nào cho các vùng này.**

---

## 3. BẢNG KIỂM TRA CUỐI

| Kiểm Tra | Kết Quả |
|---|---|
| Biến `cur_w`, `nxt_w` trùng lặp? | ✅ Đã gộp — không khai báo mới |
| Biến `cx, cy` trùng `t6_sx, t6_sy`? | ✅ Đã xóa — tái sử dụng `t6_sx, t6_sy` |
| `food_only` chia Quorum trước mọi downstream? | ✅ Chia tại nguồn (L87) |
| `calm_amount` tự động đúng? | ✅ Inherit từ `ojas_feed` ← `food_only` |
| `toxic_dose` tự động đúng? | ✅ Inherit từ `food_only` |
| `is_feeding` tự động đúng? | ✅ Inherit từ `food_only` |
| `SOLAR_EVAP/BURN` là `#define` chứ không phải biến? | ✅ Hằng số thời gian biên dịch |
| Quorum Pass 1 chỉ đếm kiến sống (`Gen > 0`)? | ✅ `qi_alive` mask |
| Quorum Pass 1 dùng `current_dna` — có phá state? | ⚠️ **CẦN LƯU Ý:** Pass 1 ghi đè `current_dna` khi load DNA. Phải đặt TRƯỚC vòng lặp chính, vòng lặp chính sẽ load lại `current_dna` bình thường |
