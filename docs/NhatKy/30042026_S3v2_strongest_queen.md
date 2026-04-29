# SANDBOX S3v2 — Bản Lưu Kẻ Mạnh Nhất (Di Chúc Nâng Cấp)
> **Ngày:** 30/04/2026 | **Trạng thái:** ✅ ĐÃ MERGE (02:40)
> **Axiom:** A41 (argmax), A49 (giảm syscall), A28 (reboot), A33 (branchless)
> **Cross-ref:** S7 §8, S6 Q3, LH3 (Chết Não)

---

## 1. Vấn đề

```cpp
// citta_vithi.cpp:737 — HIỆN TẠI
zen::genome::current_dna = zen::genome::mandala_grid[0];  // ← LUÔN CELL 0
```

Trong Multi-Queen (S6), Cell 0 có thể là Queen yếu nhất hoặc đã chết → Di Chúc ghi rác → Reboot = Chết não (LH3).

## 2. Giải pháp: Quét Queen mạnh nhất (scar cao nhất)

Quét toàn bộ segment roots, tìm Queen có `shunyata_void[1]` (scar) max.

## 3. RAW DIFF — `citta/citta_vithi.cpp` (dòng 716-742)

```diff
     // ════════════════════════════════════════════════════════
-    // [S3 — EEPROM DI CHÚC] Ghi có điều kiện (thay vì mỗi tick)
-    // CHỈ ghi khi: pop > 63 AND tension < 63 AND reserve < 251
-    // Axiom: A49 (giảm syscall), A28 (reboot = entity mới),
-    //        A33 (function pointer array = branchless)
-    // H4 fix: queen_reserve < 251 tránh reboot→S2 loop
+    // [S3v2 — BẢN LƯU KẺ MẠNH NHẤT] Ghi DNA Queen có scar cao nhất
+    // Chuyển từ "Di chúc kẻ chết (Cell 0)" sang "Bản lưu kẻ mạnh nhất"
+    // Quét N segment roots, tìm Queen có void[1] (scar) max
+    // Axiom: A41 (argmax branchless), A49 (giảm syscall),
+    //        A28 (reboot = entity mới), A33 (function pointer array)
     // ════════════════════════════════════════════════════════
     {
-      zen::Byte q_tension = zen::genome::mandala_grid[0]
-          .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
-      zen::Byte q_reserve = zen::genome::mandala_grid[0]
-          .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
+      // [S3v2] Tìm Queen mạnh nhất (scar cao nhất) bằng chained argmax
+      int best_queen_idx = 0;
+      int best_scar = (int)zen::genome::mandala_grid[0]
+          .shunyata_void[1];
+      // Quét segment roots: 0, seg_size, 2*seg_size, ...
+      // Với single-Queen: seg_size = active_cell_count → loop 0 lần → Cell 0
+      // ⚠️ ĐỐI CHIẾU FIX: Trước đây dùng citta_select gây quét toàn grid khi pop<63
+      // Khi G1 merge: seg_size = active_cell_count / N_queens
+      int seg_size = zen::genome::active_cell_count;
+      for (int q = seg_size; q < zen::genome::active_cell_count; q += seg_size) {
+        int q_scar = (int)zen::genome::mandala_grid[q].shunyata_void[1];
+        int is_better = -(q_scar > best_scar);
+        best_scar = citta_select(is_better, q_scar, best_scar);
+        best_queen_idx = citta_select(is_better, q, best_queen_idx);
+      }
+
+      zen::Byte q_tension = zen::genome::mandala_grid[best_queen_idx]
+          .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
+      zen::Byte q_reserve = zen::genome::mandala_grid[best_queen_idx]
+          .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
       int pop_viable = -(zen::genome::active_cell_count >
                          zen::config::math::ZENO_SCAR_FLOOR);
       int tension_safe =
           -(q_tension < zen::config::math::ZENO_SCAR_FLOOR);
       int reserve_safe =
           -(q_reserve < (zen::config::math::VOID_FILLED -
                          zen::config::math::INVARIANT_PILLARS));
       int do_write = pop_viable & tension_safe & reserve_safe;

-      zen::genome::current_dna = zen::genome::mandala_grid[0];
+      zen::genome::current_dna = zen::genome::mandala_grid[best_queen_idx];
       void (*persist[2])() = {
           []() {},
           zen::medulla::do_metabolism_heartbeat};
       persist[do_write & 1]();
     }
```

## 4. Phân tích

- **Backward compatible:** Khi N=1, `seg_size = active_cell_count` → vòng `for` = 0 lần → `best = Cell 0` → Giống hệt code cũ.
- **Branchless:** Toàn bộ argmax dùng `citta_select` (A33).
- **0 Magic Number:** `seg_size` từ `active_cell_count`, `ZENO_SCAR_FLOOR` từ Axiom.
- **Chi phí:** 1 vòng `for` thêm/tick, N lần (N = số segment roots ≈ 7-100). Không ảnh hưởng hiệu năng.

## 5. Phụ thuộc

- Phụ thuộc **G1 (Segmentation):** `seg_size` cần biết cách chia segment. Hiện dùng `active_cell_count` làm proxy (1 segment duy nhất). Khi G1 merge, `seg_size` sẽ lấy từ SSOT.
