# SANDBOX: Cứu Nguy Cơ Chế Phân Bào (Mitosis Bug)

## Nguyên nhân
Cờ `valid` bị thắt cổ chai bởi `ci_append < max_cell_capacity`. 
Trong khi `max_cell_capacity` luôn bằng `active_cell_count` từ lúc khởi động. 
Do đó `valid` luôn bằng 0, không bao giờ cho phép đẻ (do_birth = 0).

## Kế hoạch Cắt Ghép (RAW DIFF)
**File: `citta/samsara_mitosis.hpp`**

```diff
-        int ci_append = (int)zen::genome::active_cell_count;
-        int valid = -(ci_append < (int)zen::genome::max_cell_capacity);
-        int do_birth = valid & q_can_birth;
-
-        // Chọn Tái Chế hoặc Mở Rộng
-        int ci_reuse = best_empty_slot;
-        int do_reuse = -(best_empty_slot != -1);
-        int ci = citta_select(do_reuse, ci_reuse, ci_append);
+        // Chọn Tái Chế hoặc Mở Rộng
+        int ci_reuse = best_empty_slot;
+        int do_reuse = -(best_empty_slot != -1);
+
+        int ci_append = (int)zen::genome::active_cell_count;
+        // [FIX] Cờ Valid được thông qua nếu có thể Mở Rộng (Append) HOẶC Tái Chế (Reuse)
+        int valid = -(ci_append < (int)zen::genome::max_cell_capacity) | do_reuse;
+        int do_birth = valid & q_can_birth;
+
+        int ci = citta_select(do_reuse, ci_reuse, ci_append);
```

## Chờ Lệnh (Wait for Merge)
Đã đổ diff vào bãi thử. Chờ chỉ thị "Merge" từ F0 để hạ đao.
