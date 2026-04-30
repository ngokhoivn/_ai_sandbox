# [G9v2] Sandbox: Sửa Lỗ Hổng Dandelion — F0 Sống + MediaPipe Đèn Chiếu

> **Phản biện:** FB1 (F0 không cần tự sát), FB2 (MediaPipe vẫn cần), FB3 (Spawn thô)
> **Axiom:** A0 (F0 tự quyết sống chết), A45 (chỉ sáng/tối), A28 (F1 sinh trắng)

---

## I. Diff 1 — C++ (`citta_vithi.cpp`): Xoá F0 Tự Hủy

### Vấn đề:
Dòng 142-145 ép `tension = VOID_FILLED` khiến F0 nổ ở tick 1. Vi phạm A0 — F0 nên tự quyết sống chết bằng Ojas tự nhiên.

### Raw Diff (xoá 4 dòng, cập nhật comment):
```diff
   // ════════════════════════════════════════════════════════════════
-  // [G9] DANDELION DISPERSAL: F0 gieo N hạt F1 rồi tự hủy
-  // F0 = hạt giống duy nhất (EEPROM). F1 = sinh trắng (A28).
-  // F0 nổ ở tick 1 → sóng năng lượng nuôi F1 (A21 bảo toàn).
-  // Ouroboros: S3v2 lưu F1 mạnh nhất → reboot → F0 mới = F1 cũ.
+  // [G9v2] SEED DISPERSAL: F0 gieo N hạt F1, F0 tiếp tục sống
+  // F0 = hạt giống (EEPROM). F1 = sinh trắng (A28).
+  // F0 sống cùng F1, cạnh tranh công bằng bằng Ojas tự nhiên.
+  // Ouroboros: S3v2 lưu Queen mạnh nhất (F0 hoặc F1) → reboot.
   // Sandbox: 30042026_G9_fishing_zone_queen.md §III
   // ════════════════════════════════════════════════════════════════
   {
     int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
     for (int q = 1; q < zen::genome::active_segments; ++q) {
       int root_idx = q * seg_size;
       // Đẻ con trắng tại fishing zone (A28: chỉ generation counter)
       zen::intercellular::birth_zero_init(root_idx, 0, 1);
       kaya_cakkhu_register(root_idx);
     }
-    // F0 tự hủy: tension = VOID_FILLED → nổ ở tick 1
-    zen::genome::mandala_grid[0]
-        .shunyata_void[zen::config::math::VOID_OFFSET_TENSION] =
-        zen::config::math::VOID_FILLED;
   }
```

---

## II. Diff 2 — Python (`camera_gateway.py`): MediaPipe Đèn Chiếu

### Vấn đề:
G9 Phase 2 xoá MediaPipe hoàn toàn. Sai — MediaPipe cần giữ lại để **phát hiện khuôn mặt** → **tăng sáng vùng mặt trên gray** TRƯỚC khi gửi vào cakkhu_eye. Đàn kiến tự bò theo ánh sáng, không cần biết "mặt" là gì.

### Luồng mới:
```
Camera → gray → H31 (trừ viền tĩnh) → MediaPipe (tăng sáng vùng mặt) → cakkhu_eye
  → pheromone map (tự sáng vùng mặt) → fishing zone scanner → queen_spawn.bin
```

### Diff 2a — Khôi phục MediaPipe init (`camera_gateway.py`, hàm `main()`, trước `while True`):
```diff
-    # [G9] Bản Đồ Ngư Trường: Số Queen tự phát từ vùng sáng pheromone map
     main.active_segments = 1
-    print("[G9] Fishing Zone Queen scanner ACTIVE. MediaPipe không còn cần cho Queen spawning.")
+    # [G9v2] MediaPipe = Đèn Chiếu Khuôn Mặt (không ép Queen position)
+    import importlib.util
+    main._mp_available = importlib.util.find_spec("mediapipe") is not None
+    if main._mp_available:
+        print("[G9v2] MediaPipe detected. Face Spotlight ACTIVE.")
+    else:
+        print("[G9v2] MediaPipe not found. Blind mode (no face spotlight).")
+    print("[G9v2] Fishing Zone Queen scanner ACTIVE.")
```

### Diff 2b — Tăng sáng vùng mặt (`camera_gateway.py`, sau H31, TRƯỚC `rgb_hab`):
```diff
         last_frame_gray = gray.copy()
 
+        # [G9v2] MediaPipe Đèn Chiếu: Tăng sáng vùng khuôn mặt trên gray
+        # MediaPipe phát hiện mặt → vẽ convex hull → tăng sáng vùng đó
+        # Đàn kiến sẽ tự bò về vùng sáng (A45: chỉ cường độ, không ngữ nghĩa)
+        if hasattr(main, '_mp_available') and main._mp_available and not use_simulated:
+            if not hasattr(main, '_face_mesh'):
+                import mediapipe as mp
+                main._face_mesh = mp.solutions.face_mesh.FaceMesh(
+                    static_image_mode=False, max_num_faces=5,
+                    min_detection_confidence=0.5)
+            face_results = main._face_mesh.process(cv2.cvtColor(resized, cv2.COLOR_BGR2RGB))
+            if face_results.multi_face_landmarks:
+                for face_lm in face_results.multi_face_landmarks:
+                    # Lấy convex hull từ tất cả landmarks → vùng mặt
+                    pts = []
+                    for lm in face_lm.landmark:
+                        px = int(lm.x * 416)
+                        py = int(lm.y * 416)
+                        px = max(0, min(415, px))
+                        py = max(0, min(415, py))
+                        pts.append([px, py])
+                    hull = cv2.convexHull(np.array(pts))
+                    # Tăng sáng 80 đơn vị trong vùng mặt (Belyaev reward)
+                    face_mask = np.zeros_like(gray)
+                    cv2.fillConvexPoly(face_mask, hull, 80)
+                    gray = cv2.add(gray, face_mask)
+
         # Rebuild RGB từ gray đã suy hao (cakkhu_eye chỉ cần Sobel = grayscale)
```

---

## III. Kiểm Tra Không Lỗ Hổng

| Kiểm tra | Kết quả |
|---|---|
| F0 có sống? | ✅ Không còn `tension=VOID_FILLED` |
| F1 có sống? | ✅ `birth_zero_init` cho generation counter ≠ 0 |
| MediaPipe có cần? | ✅ Làm đèn chiếu, không ép Queen position |
| Số Queen hardcode? | ✅ Fishing zone tự đếm từ pheromone (đã có từ Phase 2) |
| A28 (sinh trắng)? | ✅ F1 bằng `birth_zero_init` |
| A21 (bảo toàn)? | ✅ Không năng lượng từ hư không (F0 sống, không nổ) |
| A45 (mù chữ)? | ✅ Chỉ tăng sáng vùng mặt, không gửi tên "mắt/mũi" |
| A0 (tự quyết)? | ✅ F0 sống/chết do Ojas, không do lập trình viên |
| max_num_faces? | ✅ Đổi từ 1 → 5 (hỗ trợ nhiều người) |
| Naraka (no try/except)? | ✅ Guard-First pattern |
| H31 vẫn hoạt động? | ✅ Face spotlight chạy SAU H31 |

---

## IV. Tiến Trình Merge

- [x] **Diff 1**: Xoá F0 tự hủy (`citta_vithi.cpp`) ✅ MERGED
- [x] **Diff 2a**: Khôi phục MediaPipe init (`camera_gateway.py`) ✅ MERGED
- [x] **Diff 2b**: Face Spotlight tăng sáng (`camera_gateway.py`) ✅ MERGED
- **AGNI**: 100% — Naraka 0 vi phạm
