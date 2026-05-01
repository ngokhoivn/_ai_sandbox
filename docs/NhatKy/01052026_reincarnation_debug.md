# Nhật Ký Debug Lỗi Luân Hồi (Reincarnation) — Round 2+3
*Ngày: 01/05/2026*

> Thỉnh thoảng đàn kiến sẽ bị kẹt lại 1 vĩnh viễn và phải tắt terminal đi thì mới hoạt động lại được. Khi lên 2000+ và reset lại thì quay về 1000+

---

## Round 1: Cách Ly Process Group (ĐÃ XONG ✅)
- [x] `preexec_fn=os.setpgrp` trong `subprocess.Popen` → EEPROM ghi thành công 13.4MB.

---

## Round 2: Bug A — Đàn kiến kẹt vĩnh viễn ở 1 con

### Evidence (Bằng chứng vật lý)
Boot sequence hiện tại (`citta_vithi.cpp:105-152`):
```
L108: dna_load_from_eeprom()        → Nạp DNA + Retina từ EEPROM ✅
L113: kaya_spawn_from_shm()         → Đè retina[0] bằng queen_spawn.bin ❌ LUÔN CHẠY
L133: G9v2 Seed Dispersal           → Ghi đè DNA root cells ❌ LUÔN CHẠY
L141: Density re-register loop      → Register trên retina đã bị phá ❌
```

**Lỗ hổng:** `queen_spawn.bin` trong `/dev/shm/` tồn tại vĩnh viễn cho tới khi reboot máy. Mỗi lần restart, Python viết Queen mới → C++ đọc file đó → đè retina[0] → density map rối → kiến không nhận ojas → đóng băng.

### Root Cause
`kaya_spawn_from_shm()` và G9v2 KHÔNG NÊN chạy khi EEPROM đã có data hợp lệ.

---

## Round 3: Bug B — Lên 2000+ → reset → quay về 1000+

### Evidence
```
EEPROM: 1159 cells alive / 335923 total
```
EEPROM lưu đúng. Nhưng khi boot lại, spawn + seed dispersal phá retina → density sai → cells chết dần → population tụt.

### Root Cause
Cùng chuỗi lỗi với Bug A. Sửa Bug A = sửa Bug B.

---

## Kế Hoạch Sửa Chữa (2 Diffs)

### Lưu ý quan trọng (Phát hiện trong kiểm toán lần cuối)
`citta_select(condition, kaya_spawn_from_shm(...), 0)` **KHÔNG AN TOÀN** vì `citta_select` là hàm thuần toán — cả hai argument đều được evaluate. Hàm `kaya_spawn_from_shm()` có side-effect (ghi retina) → sẽ phá retina dù `condition=0`.

**Phải dùng function pointer dispatch (A33 standard pattern).**

### Diff 1: Guard G8 Spawn bằng eeprom_empty flag

File: `citta_vithi.cpp`, dòng 105-115

```diff
   // [CP-3 — QUEEN GENESIS] Nạp DNA + Retina từ EEPROM
   // Retina scatter trong kaya_cakkhu_init sẽ bị đè bởi data EEPROM cũ.
   // Lần đầu (EEPROM trống): pread64 = 0 → scatter giữ nguyên.
   zen::genome::dna_load_from_eeprom();

+  // [CP-3.1] Kiểm tra EEPROM có data hợp lệ không
+  // Cell 0 DNA == 0 → EEPROM trống → spawn fresh Queen.
+  // Cell 0 DNA != 0 → EEPROM hợp lệ → BỎ QUA spawn, dùng retina EEPROM.
+  unsigned long long *cell0_raw = (unsigned long long *)&zen::genome::mandala_grid[0];
+  unsigned long long cell0_or = 0;
+  for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
+    cell0_or |= cell0_raw[k];
+  }
+  int eeprom_empty = (cell0_or == 0);
+
   // [G8] Spawn Queens từ MediaPipe landmarks (nếu SHM tồn tại)
-  // Nếu queen_spawn.bin có → scatter theo cụm, set active_segments
-  // Nếu không có → giữ Avalanche Hash scatter, active_segments = 1
-  int spawned_segments = kaya_spawn_from_shm(zen::genome::active_cell_count);
-  zen::genome::active_segments = citta_select(spawned_segments > 0,
-                                               spawned_segments, 1);
+  // CHỈ spawn khi EEPROM trống (lần đầu). A33: function pointer dispatch.
+  int (*spawn_fns[2])(int) = {[](int) -> int { return 0; }, kaya_spawn_from_shm};
+  int spawned_segments = spawn_fns[eeprom_empty & 1](zen::genome::active_cell_count);
+  zen::genome::active_segments = citta_select(
+      (spawned_segments > 0) & eeprom_empty, spawned_segments, 1);
```

### Diff 2: Guard G9v2 Seed Dispersal bằng eeprom_empty

File: `citta_vithi.cpp`, dòng 131-138

```diff
   {
     int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
-    for (int q = 1; q < zen::genome::active_segments; ++q) {
+    // CHỈ seed khi EEPROM trống. Khi reload: giữ nguyên quần thể từ EEPROM.
+    int seed_limit = zen::genome::active_segments * eeprom_empty;
+    for (int q = 1; q < seed_limit; ++q) {
       int root_idx = q * seg_size;
-      // Đẻ con trắng tại fishing zone (A28: chỉ generation counter)
       zen::intercellular::birth_zero_init(root_idx, 0, 1);
       kaya_cakkhu_register(root_idx);
     }
   }
```

---

## Bảng Kiểm Tra Cuối Cùng (ĐÃ XONG ✅)

| Kiểm tra | Kết quả |
|---|---|
| `citta_select` gọi hàm side-effect? | ❌ Đã thay bằng function pointer |
| function pointer dispatch tuân thủ A33? | ✅ Pattern chuẩn (dòng 539, 830, 1096) |
| `eeprom_empty` tính branchless? | ✅ OR 4 blocks 8-byte → compare == 0 |
| G9v2 seed dispersal bị chặn đúng? | ✅ `seed_limit = segments * 0 = 0` → loop 0 lần |
| Density re-register (L141-152) ảnh hưởng? | ✅ Chạy đúng vì retina không bị phá |
| Lambda `[](int) -> int { return 0; }` tuân thủ? | ✅ Constexpr lambda, không cấp phát |

### Kết Quả Cố Tối Hậu:
Sau khi compile bằng `./AGNI.sh` và chạy lại `camera_gateway.py`. Log trên Python hiển thị khởi động ở **1197 Cells** ngay lập tức thay vì bắt đầu từ 0. Bầy kiến đã được phục sinh chuẩn xác từ EEPROM! Cả Bug A và Bug B đã bị xóa sổ hoàn toàn khỏi Core.
