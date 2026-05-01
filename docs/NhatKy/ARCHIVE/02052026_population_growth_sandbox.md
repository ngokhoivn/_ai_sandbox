# 🩸 SANDBOX: Mở Rộng Dân Số — 02/05/2026 03:27

## Bằng Chứng Vật Lý

`active_cell_count = 100` và KHÔNG BAO GIỜ TĂNG trong runtime.
Birth code: `ci < active_cell_count` → con chỉ sinh vào slot 0-99 (tree slots).
100 cell đều sống → womb_empty = false cho tất cả → KHÔNG ĐẺ.

## Nguyên Nhân Gốc

Mô hình tree-based birth: `first_child = i * fan_out + 1` dùng **vị trí cố định trong mảng**.
Cell mẹ tìm con ở slot cố định, nếu slot đó đã có cell sống → skip.
Mảng chỉ có 100 ô, tất cả đều sống → deadlock.

## ✅ GIẢI PHÁP

Thay đổi birth logic: khi mảng đầy, **mở rộng active_cell_count** thay vì tìm ô trống.

### Diff 1: `samsara_birth.hpp` — Spawn con vào cuối mảng (append mode)

Thay vì tree-based `first_child = i * fan_out + 1`:
```diff
-        int first_child = i * zen::genome::active_fan_out + 1;
-        
-        for (int c = 0; c < zen::genome::active_fan_out; ++c) {
-          int ci = first_child + c;
-          int valid = -(ci < zen::genome::active_cell_count);
+        // [APPEND MODE] Sinh con vào cuối mảng, mở rộng quần thể
+        // Giới hạn bởi max_cells (RAM đã cấp phát bởi viveka)
+        int ci = zen::genome::active_cell_count;
+        int max_cells = zen::genome::max_cell_capacity;
+        int valid = -(ci < max_cells);
+        {
```

### Diff 2: `karma_sankhara.hpp` — Thêm max_cell_capacity

```diff
 inline long active_cell_count = 0;
+inline long max_cell_capacity = 0;  // Giới hạn cứng do viveka cấp phát
```

### Diff 3: `samsara_boot.hpp` — Set max capacity

```diff
  zen::genome::active_cell_count = citta_select(do_boot, pop_size, zen::genome::active_cell_count);
+ zen::genome::max_cell_capacity = zen::genome::active_cell_count * 4; // Cho phép grow 4x
```

### Diff 4: `samsara_birth.hpp` — Tăng active_cell_count khi đẻ thành công

```diff
          reg[do_birth != 0](ci);
+         // [APPEND] Mở rộng quần thể khi đẻ thành công
+         zen::genome::active_cell_count += (do_birth != 0);
```
