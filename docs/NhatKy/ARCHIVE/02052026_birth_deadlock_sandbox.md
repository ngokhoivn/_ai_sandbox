# 🩸 SANDBOX: Giải Mã Bế Tắc Sinh Sản — 02/05/2026 03:10

## Bằng Chứng Vật Lý Từ EEPROM (100 cell, tất cả giống hệt nhau)

```
Cell 0: T=0 R=0 G=0 BT=30
Cell 1: T=0 R=0 G=0 BT=30
...
Cell 99: T=0 R=0 G=0 BT=30
```

## 🔴 3 TỘI TRẠNG

### Tội 1: T6 Cannibalism Tàn Sát Hàng Loạt
100 con spawn trong vùng nhỏ → density >> 63 (ZENO_SCAR_FLOOR).
T6 penalty = **-1000** → ojas cực âm.
→ crush_pressure = 1000/3 = 333 → tension nhảy 255 → NỔ CHẾT mỗi tick.
→ Reserve ko bao giờ tăng (ojas < 0 → trừ 4/tick → drain về 0 từ 63 chỉ trong 16 ticks).

### Tội 2: Boot Grace Quá Ngắn
BOOT_GRACE_TICKS = `10 >> 1` = **5 ticks** (~166ms). Không đủ thời gian cho 100 con tản ra.
Grace chỉ chặn crush_pressure, nhưng hết grace thì tension bơm ngay.

### Tội 3: Reserve Khởi Đầu Quá Thấp
Boot set reserve = ZENO_SCAR_FLOOR = **63**. Cần reserve >= 128 mới phát courtship, >= 255 mới overfed.
63 < 128 → không phát mùi → không đẻ → chết đói.

## ✅ GIẢI PHÁP (3 diff)

### Diff 1: `samsara_boot.hpp` — Boot reserve = 255 (no căng từ lúc sinh)
```diff
-    zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] = 
-        static_cast<zen::Byte>(citta_select(do_boot, zen::matrix::physiology::ZENO_SCAR_FLOOR, curr_epi));
+    zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] = 
+        static_cast<zen::Byte>(citta_select(do_boot, (int)zen::matrix::topology::VOID_FILLED, curr_epi));
```
**Lý do:** Cell sinh ra đã no bụng (255), ngay lập tức phát courtship + kích migration ra vùng trống.

### Diff 2: `samsara_matrix.json` — Tăng BOOT_GRACE_TICKS
```diff
-        "BOOT_GRACE_TICKS": "10 >> 1",
+        "BOOT_GRACE_TICKS": 120,
```
**Lý do:** 120 ticks ≈ 4 giây. Đủ thời gian cho 100 con tản ra khỏi vùng chết T6 trước khi crush_pressure bắt đầu hoạt động. Cũng đồng thời trùng với đỉnh Parabol Ojas (~4s).

### Diff 3: `samsara_boot.hpp` — Rải rộng hơn khi spawn  
```diff
-  unsigned short map_w = (unsigned short)(zen::matrix::topology::CELL_ALIGNMENT_SIZE * 2);
-  unsigned short map_step = (unsigned short)sizeof(int);
+  unsigned short map_w = (unsigned short)(zen::matrix::topology::CELL_ALIGNMENT_SIZE * 4);
+  unsigned short map_step = (unsigned short)(sizeof(int) * 2);
```
**Lý do:** Rải grid gấp đôi khoảng cách → density giảm 4x → tránh T6 threshold.
