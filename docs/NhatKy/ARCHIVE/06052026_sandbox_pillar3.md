# 🛡️ Bãi Thử: Trụ 3 - Màng Tế Bào (Membrane Integrity) — v3 RÀ SOÁT CUỐI

## 0. BẢNG LỖ HỔNG ĐÃ PHÁT HIỆN & VÁ

| # | Lỗ Hổng | File | Giải Pháp |
|---|---|---|---|
| 1 | `birth_sexual_init` KHÔNG gán Membrane cho kiến con (L60-112) | `karma_intercellular.hpp` | Thêm gán `VOID_OFFSET_MEMBRANE = VOID_FILLED` ở CẢ HAI hàm sinh (Type 2 và Type 2.5) |
| 2 | Boot Patch cần đặt SAU vòng lặp zero-init (L259-262) để không bị ghi đè | `samsara_boot.hpp` | Đặt gán Membrane SAU dòng L292 (sau gán EPIGENETIC) |
| 3 | `phero_val` khai báo ở L218, TRƯỚC vùng chèn Membrane (L293) → scope hợp lệ ✅ | `samsara_metabolism.hpp` | Không cần sửa — xác nhận scope đúng |
| 4 | `DNA_VOID_SIZE = 15` bytes (offsets 0-14), offset 9 CHƯA AI dùng → an toàn ✅ | `rupa_mandala.hpp` | Không cần sửa — vùng nhớ sẵn có, chỉ chưa bao giờ đọc/ghi |
| 5 | `birth_zero_init` (L32-60) zero-init TOÀN BỘ DNA → `VOID_OFFSET_MEMBRANE` sẽ = 0 → kiến con chết ngay | `karma_intercellular.hpp` | Gán Membrane sau dòng zero-init, giống cách gán Gen/Reserve |

---

## 1. Hằng Số Mới (`samsara_matrix.json`)

Thêm vào section `topology`:
```json
    "VOID_OFFSET_MEMBRANE": 9
```

Thêm vào section `physiology`:
```json
    "TOXIC_MEMBRANE_SHIFT": 2,
    "HEAT_MEMBRANE_SHIFT": 3,
    "WATER_REPAIR_SHIFT": 3
```

---

## 2. RAW DIFF: Lục Căn Nhìn Nước (`kaya/indriya/cakkhu_stub.c`)

Thêm VÀO CUỐI file (trước `#ifdef __cplusplus` / `}`):

```cpp
// [EVO-66 §Trụ3] Đọc lượng nước tại tọa độ (Stateless, INV-EARTH-001)
int kaya_cakkhu_get_water(unsigned short cx, unsigned short cy) {
  int map_idx = cy * CAKKHU_W + cx;
  long valid = -(((long)g_water_map != -1) & ((long)g_water_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr = (zen_u8 *)(((long)(g_water_map + map_idx) & valid) | ((long)&dummy & ~valid));
  return *ptr;
}
```

---

## 3. RAW DIFF: Khai Báo Extern (`citta/samsara_boot.hpp`)

Thêm ngay sau dòng `extern "C" int kaya_cakkhu_get_phero(...)`:

```cpp
extern "C" int kaya_cakkhu_get_water(unsigned short cx, unsigned short cy);
```

---

## 4. RAW DIFF: Khởi Tạo Khi Boot (`citta/samsara_boot.hpp`)

Vị trí: SAU L292 (sau gán `VOID_OFFSET_EPIGENETIC`), TRƯỚC dòng `kaya_alaya_set_mass(i, 1);` (L296):

```cpp
    // [EVO-66 §Trụ3] Khai sinh Màng Tế Bào cho kiến Boot (chống chết hàng loạt lần update đầu)
    zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE] =
        (zen::Byte)citta_select(do_boot, (int)zen::matrix::topology::VOID_FILLED,
            (int)zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE]);
```

---

## 5. RAW DIFF: Phân Bào - Type 2 (`citta/karma_intercellular.hpp`)

Vị trí: SAU L57-59 (sau gán SIZE), TRƯỚC `}` đóng hàm (L60):

```cpp
  // [EVO-66 §Trụ3] Kiến con sinh ra với Màng nguyên vẹn
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE] =
      static_cast<Byte>(citta_select(do_birth, (int)zen::matrix::topology::VOID_FILLED,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE]));
```

---

## 6. RAW DIFF: Phân Bào - Type 2.5 Sexual (`citta/karma_intercellular.hpp`)

Vị trí: SAU L109-111 (sau gán SIZE), TRƯỚC `}` đóng hàm (L112):

```cpp
  // [EVO-66 §Trụ3] Kiến con lai tạo sinh ra với Màng nguyên vẹn
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE] =
      static_cast<Byte>(citta_select(do_birth, (int)zen::matrix::topology::VOID_FILLED,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE]));
```

---

## 7. RAW DIFF: Lõi Metabolism (`citta/samsara_metabolism.hpp`)

### 7a. Chèn Membrane Dynamics — SAU L293 (sau ghi `VOID_OFFSET_SCAR`), TRƯỚC L296 (`effective_starve`):

```cpp
      // ════════════════════════════════════════════════════════════
      // [EVO-66 §Trụ3] ĐỘNG LỰC HỌC MÀNG (Membrane Dynamics)
      // Ma trận 14×14: Water→Mem(Repair), Phe_B→Mem(Ăn mòn), Heat→Mem(Khô)
      // ════════════════════════════════════════════════════════════
      int water_val = kaya_cakkhu_get_water(t6_sx, t6_sy);
      // Heat trồi sinh: Nơi nào không có nước, nơi đó nóng rát (255)
      int heat_val = citta_select(water_val == 0,
          (int)zen::matrix::topology::VOID_FILLED, 0);
      int cur_membrane = (int)zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE];

      // Sát thương Màng: Độc + Nhiệt
      int toxic_dmg = phero_val >> zen::matrix::physiology::TOXIC_MEMBRANE_SHIFT;
      int heat_dmg = heat_val >> zen::matrix::physiology::HEAT_MEMBRANE_SHIFT;
      // Phục hồi Màng: Nước
      int m_repair = water_val >> zen::matrix::physiology::WATER_REPAIR_SHIFT;

      int nxt_membrane = citta_clamp(
          cur_membrane + m_repair - toxic_dmg - heat_dmg,
          0, (int)zen::matrix::topology::VOID_FILLED);
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE] =
          (zen::Byte)nxt_membrane;
```

### 7b. Sửa `alive_mask` — L339:

**Trước:**
```cpp
      int alive_mask = citta_null_mask(nxt_r);
```

**Sau:**
```cpp
      // [EVO-66 §Trụ3] alive_mask = Reserve > 0 AND Membrane > 0
      int alive_mask = citta_null_mask(nxt_r) & citta_null_mask(nxt_membrane);
```

---

## 8. RAW DIFF: Apoptosis (`citta/samsara_apoptosis.hpp`)

Sửa L16-19:

**Trước:**
```cpp
    int explode =
        (zen::genome::mandala_grid[i]
             .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] >=
         zen::matrix::topology::VOID_FILLED);
```

**Sau:**
```cpp
    int tension = (int)zen::genome::mandala_grid[i]
             .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
    int membrane = (int)zen::genome::mandala_grid[i]
             .shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE];
    // [EVO-66 §Trụ3] Chết khi Nổ Tension HOẶC Vỡ Màng
    int explode = (tension >= (int)zen::matrix::topology::VOID_FILLED)
                | (membrane == 0);
```

---

## 9. BẢNG KIỂM TRA CUỐI

| Kiểm Tra | Kết Quả |
|---|---|
| `VOID_OFFSET_MEMBRANE = 9` nằm trong `DNA_VOID_SIZE = 15`? | ✅ Hợp lệ (0-14) |
| `CELL_ALIGNMENT_SIZE = 32` bytes không bị phá vỡ? | ✅ Cùng mảng `shunyata_void[15]`, không thay đổi kích thước struct |
| Boot patch: Kiến cũ sẽ nhận `Membrane = 255`? | ✅ `citta_select(do_boot, 255, cur_m)` — do_boot=1 ở lần đầu → 255 |
| Boot patch: Kiến đã chạy sẽ giữ nguyên Membrane? | ✅ `do_boot=0` → giữ `cur_m` |
| `birth_zero_init` zero-init toàn bộ DNA rồi mới gán Gen, Reserve, **Membrane**? | ✅ Đúng thứ tự |
| `birth_sexual_init` gán Membrane? | ✅ Thêm vào cuối hàm |
| `phero_val` có sẵn tại insertion point (sau L293)? | ✅ Khai báo ở L218, cùng scope |
| `t6_sx, t6_sy` có sẵn cho `kaya_cakkhu_get_water`? | ✅ Khai báo ở L62 |
| `nxt_membrane` có sẵn tại `alive_mask` (L339)? | ✅ Chèn TRƯỚC L296, alive_mask ở L339 |
| Apoptosis: Kiến mới sinh (Membrane=255) có bị chết ngay? | ✅ KHÔNG — `255 != 0` |
| Apoptosis: Kiến Membrane=0 sẽ chết dù Reserve còn? | ✅ `(membrane == 0) = 1 → explode` |
| Magic Number mới nào cần khai báo? | ✅ 3 hằng số SHIFT + 1 VOID_OFFSET đều vào `samsara_matrix.json` |
