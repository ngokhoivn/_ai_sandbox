# Sandbox SB-A + SB-B: Atlas Terrain + Overfed Pressure

> **Phản biện:** Round 2 (Queen kẹt), Round 3 (Queen không đẻ)
> **Axiom:** A34 (Locality/gradient), A21 (Bảo toàn/overfed→tension), A40 (Phase Transition), A33 (branchless)

---

## SB-A: Atlas Terrain (`camera_gateway.py`)

### Vấn đề:
`cv2.fillConvexPoly(face_mask, hull, 80)` tạo mặt phẳng sáng → `diff = 0` → Queen kẹt rung jitter.

### Raw Diff (thay 2 dòng):
```diff
-                    # Tăng sáng 80 đơn vị trong vùng mặt (Belyaev reward)
-                    face_mask = np.zeros_like(gray)
-                    cv2.fillConvexPoly(face_mask, hull, 80)
-                    gray = cv2.add(gray, face_mask)
+                    # [SB-A] Atlas Terrain: Đồi Gaussian thay mặt phẳng
+                    # fillConvexPoly(120) + GaussianBlur → gradient thoải
+                    # Queen cảm nhận gradient cục bộ (A34) và leo đồi
+                    face_mask = np.zeros_like(gray)
+                    cv2.fillConvexPoly(face_mask, hull, 120)
+                    face_mask = cv2.GaussianBlur(face_mask, (71, 71), 0)
+                    gray = cv2.add(gray, face_mask)
```

---

## SB-B: S6 Overfed Pressure (`citta_vithi.cpp`)

### Vấn đề:
Queen no nê → reserve đầy (255) → tension vĩnh viễn = 0 → không chạm 63 → không đẻ.

### Raw Diff (thêm block sau S1 Reserve Pouch, dòng 262):
```diff
         zen::genome::current_dna
             .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC] =
             (zen::Byte)nxt_r;
       }
 
+      // ════════════════════════════════════════════════════════
+      // [S6 — OVERFED PRESSURE] Tức Bụng → Phải Đẻ
+      // Khi reserve đã đầy (255) VÀ vẫn no (ojas > 0):
+      //   Năng lượng dư → dội ngược thành Tension
+      //   tension += SHUNYATA_VOID_INC (12/tick) → chạm 63 sau 6 tick
+      // Axiom: A21 (Bảo toàn — năng lượng phải đi đâu đó)
+      //        A40 (Phase Transition — nén đến kỳ dị thì nổ)
+      //        A45 (Homeostasis 63 = điểm cân bằng)
+      //        A33 (Zero Branching — branchless mask)
+      // Evidence: 30042026_ngay14.md Round 3 §Overfed Pressure
+      // ════════════════════════════════════════════════════════
+      {
+        int cur_reserve = (int)zen::genome::current_dna
+            .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
+        int overfed = -(ojas > 0) & -(cur_reserve >= (int)zen::config::math::VOID_FILLED);
+        int overfed_pressure =
+            zen::config::math::SHUNYATA_VOID_INC & overfed;
+        int cur_t_s6 = (int)zen::genome::current_dna
+                           .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
+        int nxt_t_s6 = cur_t_s6 + overfed_pressure;
+        zen::genome::current_dna
+            .shunyata_void[zen::config::math::VOID_OFFSET_TENSION] =
+            (zen::Byte)citta_select(
+                nxt_t_s6 > (int)zen::config::math::VOID_FILLED,
+                (int)zen::config::math::VOID_FILLED, nxt_t_s6);
+      }
+
       // [CP-2 — I/O BOTTLENECK FIX] do_metabolism_heartbeat() đã được
```

---

## Kiểm Tra Xung Đột

| Kiểm tra | Kết quả |
|---|---|
| SB-A ↔ SB-B xung đột file? | ✅ Không — khác file (Python / C++) |
| SB-A ↔ SB-B xung đột logic? | ✅ Không — SB-A tạo gradient, SB-B tạo pressure. Bổ trợ nhau. |
| SB-B biến `nxt_r` tồn tại? | ⛔ **BUG SỬA:** `nxt_r` ngoài scope → đổi thành `cur_reserve` (đọc lại từ DNA) |
| SB-B `ojas` tồn tại? | ✅ Có — `ojas = kaya_cakkhu_read(i)` ở dòng 211 |
| SB-A GaussianBlur kernel 71? | ✅ Lẻ (bắt buộc cho GaussianBlur). 71 ≈ 416/6 ≈ 1/6 map width. |
| A33 (no branch)? | ✅ Cả SB-A (Python) và SB-B (branchless mask) |
| Naraka (no try/except)? | ✅ Không có try/except mới |
| AGNI build? | ⏳ Cần test sau merge |

---

## Tiến Trình Merge

- [ ] **SB-A**: Atlas Terrain (`camera_gateway.py`)
- [ ] **SB-B**: S6 Overfed Pressure (`citta_vithi.cpp`)
- [ ] **AGNI build**: 100%
