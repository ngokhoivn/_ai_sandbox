# Thiết Kế: Big Bang F0 + Giao Phối Đực/Cái

> 🩸 Sandbox thiết kế hoàn chỉnh. Mọi quyết định đã được Người Đào Kênh phê duyệt.

---

## I. Lỗ Hổng Đã Sửa

> ✅ **Lỗ Hổng 1 (F0 Salmon Logic Ngược):** `samsara_birth.hpp:214`
> Đã đổi `shockwave_tension(queen_idx, -ZENO_SCAR_FLOOR, ...)` thành `+ZENO_SCAR_FLOOR`.
> Nữ hoàng giờ đây tích lũy Tension mỗi lần đẻ và nổ chết đúng kỳ.

---

## II. Kiến Trúc Mới: Big Bang + Sexual Reproduction

### Pha 1: F0 Big Bang (Boot Init — Vô tính)

F0 không phải là một sinh vật. F0 là **Vụ Nổ Lớn** — một hàm init.

```
Boot:
  1. Quét bản đồ Ojas (SHM) → tìm (peak_x, peak_y) có Ojas cao nhất
  2. Rải 100 cells vào vùng bán kính xung quanh (peak_x, peak_y)
  3. Mỗi cell nhận Gen = i+1 (Sex = Gen & 1 → xen kẽ ♂♀)
  4. Tension = 0, Scar = 0, Reserve = 0 (Tánh Không)
  5. F0 không tồn tại trong mandala_grid — chỉ là hàm init rồi biến mất
```

**Raw Diff — `citta/samsara_boot.hpp` (hàm boot):**
```cpp
// [BIG BANG] Thay thế toàn bộ F0 Salmon init cũ
// Quét Ojas map tìm đỉnh thức ăn
unsigned short peak_x = 0, peak_y = 0;
int peak_ojas = 0;
for (unsigned short y = 0; y < CAKKHU_H; y += 4) {
  for (unsigned short x = 0; x < CAKKHU_W; x += 4) {
    int o = kaya_cakkhu_get_ojas(x, y);
    int better = -(o > peak_ojas);
    peak_x = (unsigned short)citta_select(better, x, peak_x);
    peak_y = (unsigned short)citta_select(better, y, peak_y);
    peak_ojas = citta_select(better, o, peak_ojas);
  }
}

// Rải 100 con xung quanh (peak_x, peak_y)
constexpr int BIG_BANG_POP = 100;
for (int i = 0; i < BIG_BANG_POP; ++i) {
  zen::genome::mandala_grid[i] = {};  // Zero-init toàn bộ
  zen::genome::mandala_grid[i].shunyata_void[VOID_OFFSET_GEN] = 
      static_cast<zen::Byte>(i + 1);  // Gen 1..100, Sex = (i+1) & 1
  kaya_alaya_register(i);
  // Spawn tại vị trí xung quanh đỉnh thức ăn
  kaya_alaya_spawn_at(i, peak_x, peak_y);  // [CẦN THÊM] hàm mới trong kaya
}
zen::genome::active_cell_count = BIG_BANG_POP;
```

### Pha 2: Chọn Lọc Tự Nhiên → Queen Emergent

100 con tranh ăn → T6 Cannibalism giết yếu → Population tự giảm.

**Queen = Cell sống sót leo lên Root Index (mandala_grid[0]).**
- Cơ chế AIP5 Queen Election (SWAP DNA lên đỉnh) vẫn giữ nguyên.
- Khi cell tại Index 0 chết → bầu cử → con mạnh nhất SWAP lên.
- Queen xịt Pheromone dẫn đường → cả đàn đi theo.

### Pha 3: F1+ Sexual Reproduction (Hữu tính)

**Quy tắc: Mọi con Cái đều được đẻ. Bỏ khái niệm Worker.**

```
Điều kiện đẻ cho Cell bất kỳ:
  1. Cell là Cái (Gen & 1 == 1)
  2. Reserve >= HALF_RESERVE (128) — Đủ no
  3. Có mùi Đực (Courtship Pheromone ♂) tại tọa độ xung quanh
  4. Density < BIRTH_DENSITY_MAX — Không quá đông
  5. Có slot con trống (womb_empty)
```

**Giới tính con mới:**
```
child.Gen = mother.Gen + father.Gen  // Tổng gen 2 bố mẹ
child.Sex = child.Gen & 1            // Tự cân bằng 50/50
```

**DNA con lai (XOR Crossover):**
```cpp
// Lấy vân tay Sẹo làm mặt nạ di truyền
uint8_t scar_mask = parent_male.scar ^ parent_female.scar;

// Duyệt qua 32 bytes (Nhất Niệm Vô Phân)
for (int i = 0; i < 32; i++) {
    uint8_t bit = (scar_mask >> (i & 7)) & 1;
    child[i] = citta_select(bit, male[i], female[i]);
}
child.scar = 0;      // Sinh Trắng Tánh Không
child.tension = 0;
```

---

## III. Thay Đổi Cần Thực Hiện

### A. `citta/samsara_boot.hpp`
- **[REWRITE]** Bỏ F0 Salmon init cũ. Thay bằng Big Bang: quét Ojas map, rải 100 con.
- **[CẦN]** Hàm `kaya_alaya_spawn_at(cell_idx, x, y)` mới trong Kaya để đặt cell vào tọa độ cụ thể.

### B. `citta/samsara_birth.hpp`
- **[REWRITE]** Bỏ vòng lặp Fractal Top-Down cho birth.
- Thay bằng vòng lặp O(N) quét mọi cell sống.
- Mỗi cell Cái thỏa điều kiện → tự đẻ con vào slot trống.
- **GIỮ NGUYÊN** cơ chế Bầu Cử (SWAP DNA lên Root khi cell chết).

### C. `citta/formula_registry.hpp`
- **[NEW]** `citta_formula_courtship_emit()` — Worker ♂ xịt mùi Courtship.
- **[NEW]** `citta_formula_sexual_birth_gate()` — Gate đẻ mới (cần mùi ♂ + ♀).
- **[NEW]** `citta_formula_crossover()` — XOR lai tạo DNA branchless.

### D. `citta/karma_intercellular.hpp`
- **[NEW]** `birth_sexual_init()` — Thay thế `birth_zero_init()`. Nhận DNA từ 2 parent thay vì 1.

### E. `kaya/indriya/cakkhu_stub.c`
- **[NEW]** `kaya_alaya_spawn_at(int cell_idx, unsigned short x, unsigned short y)` — Spawn tại tọa độ cụ thể.
- **[MODIFY]** Mở rộng Scent Map để encode Courtship Pheromone ♂/♀.

### F. `citta/samsara_metabolism.hpp`
- **[MODIFY]** Mọi cell sống đều được xịt Courtship Pheromone theo giới tính khi đủ reserve.

---

## IV. Tóm Tắt Mô Hình

```
┌─────────────────────────────────────────────────────────┐
│                    BIG BANG (Boot)                       │
│  F0 = hàm init → 100 con (50♂ 50♀) → F0 biến mất      │
└─────────────────────┬───────────────────────────────────┘
                      ▼
┌─────────────────────────────────────────────────────────┐
│              CHỌN LỌC TỰ NHIÊN                         │
│  T6 Cannibalism + Apoptosis → giảm dân số              │
│  Cell mạnh nhất leo lên Root = QUEEN                    │
│  Queen xịt mùi dẫn đường                               │
└─────────────────────┬───────────────────────────────────┘
                      ▼
┌─────────────────────────────────────────────────────────┐
│              GIAO PHỐI (F1+)                            │
│  ♂ xịt Courtship → ♀ ngửi → đẻ con lai (XOR)          │
│  Mọi ♀ đều là Mẹ. Queen chỉ đường.                    │
│  Population tự cân bằng qua T6 + Density Gate          │
└─────────────────────────────────────────────────────────┘
```

> 🛑 **SANDBOX — CẤM MERGE.** Chờ Người Đào Kênh duyệt.
