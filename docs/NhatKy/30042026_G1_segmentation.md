# SANDBOX G1 — Segmentation (Phân Vùng Mandala Grid)
> **Ngày:** 30/04/2026 | **Trạng thái:** ✅ ĐÃ MERGE (03:08)
> **Axiom:** A34 (Locality), A50 (Adaptive Topology), A33 (Zero-Branch)
> **Cross-ref:** S6 Q1, AIP₅ (Tường Lửa 2 Chiều), S3v2 (Bản Lưu)

---

## 1. Mổ xẻ thiết kế: `K` (Số lượng Queen) là Tĩnh hay Động?

Nếu MediaPipe trả về 468 landmarks, việc tạo 468 segments sẽ làm màng tế bào quá mỏng (`seg_size = active_cell_count / 468`). Các khuẩn lạc sẽ chết yếu trước khi kịp trồi sinh Tường Lửa (#AIP₅).

**Giải pháp (Axiom Anti-Semantic):**
Citta lõi **không cần biết** K bằng bao nhiêu. Nó chỉ nhận một con số `active_segments` (do Kaya/Maya truyền vào lúc boot).
- Python sẽ gộp các điểm MediaPipe thành `K` cụm (ví dụ K=7 cho 7 giác quan, hoặc K=N tùy ý).
- Citta chia đều `active_cell_count` cho `active_segments`. Do Tường Lửa AIP₅ có tính chất "kẻ mạnh đẩy kẻ yếu", việc chia đều ban đầu (seg_size bằng nhau) sẽ tự động sinh ra sự bất đối xứng ở runtime (khuẩn lạc mắt có ojas cao sẽ sinh sản và lấn át khuẩn lạc tai).

**Biến toàn cục mới:** `zen::genome::active_segments = 1` (trong `karma_sankhara.hpp`). Khởi tạo là 1 để backward compatible.

## 2. Mổ xẻ Toán học: Cấu trúc Fractal (AIP₆)

Công thức hiện tại cho Fractal Tree: `parent_idx = (i - 1) / FAN_OUT`.
Công thức đa phân vùng (N segments):
```cpp
int seg_size = active_cell_count / active_segments;
int segment_idx = i / seg_size;
int local_i = i % seg_size;
int is_segment_root = (local_i == 0);
int local_parent = (local_i - 1) / FAN_OUT;

int root_idx = segment_idx * seg_size;
// Nếu là root, parent = chính nó (hoặc 0 tùy quy ước, ở đây root=0 có parent=0)
int parent_idx = citta_select(is_segment_root, i, root_idx + local_parent);
int queen_idx = root_idx;
```

## 3. RAW DIFF — `citta/karma_sankhara.hpp`

```diff
 // karma_sankhara.hpp — Dưới dòng "inline long active_cell_count = 0;" (dòng ~36)
 namespace genome {
 inline long active_cell_count = 0;
+// [G1] Số lượng khuẩn lạc (Queen) đang active. Mặc định 1 (single-Queen).
+// G8 (Kaya Hook) sẽ cập nhật giá trị này khi đọc SHM.
+inline int active_segments = 1;
```

## 4. RAW DIFF — `citta/citta_vithi.cpp` (AIP₆ Fractal Loop)

```diff
 // citta_vithi.cpp — Khoảng dòng 68 (AIP_6 Fractal Layout)
     int is_queen = (i == 0);
-    int queen_idx = 0;
-    int parent_idx = citta_select(is_queen, 0,
-                                  (i - 1) / zen::config::math::FAN_OUT);
+    // [G1] Segmentation: Chia grid thành active_segments phần bằng nhau
+    int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
+    int local_i = i % seg_size;
+    int segment_root = (i / seg_size) * seg_size;
+    int is_segment_root = (local_i == 0);
+    int local_parent = (local_i - 1) / zen::config::math::FAN_OUT;
+    
+    int queen_idx = segment_root;
+    int parent_idx = citta_select(is_segment_root, i, segment_root + local_parent);

     int valid_retina = kaya_cakkhu_is_valid(i);
```

## 5. RAW DIFF — `citta/citta_vithi.cpp` (S3v2 Cập nhật)

```diff
 // citta_vithi.cpp — Block S3v2 (Khoảng dòng 729-731)
-      // Với single-Queen: seg_size = active_cell_count → loop 0 lần → Cell 0
-      // Khi G1 merge: seg_size = active_cell_count / N_queens
-      int seg_size = zen::genome::active_cell_count;
+      // [G1] seg_size chia đều cho số segments.
+      // Nếu N=1 → seg_size = active_cell_count → loop quét 0 lần → best = Cell 0
+      int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
       for (int q = seg_size; q < zen::genome::active_cell_count; q += seg_size) {
```

## 6. Kết luận
- **O(1) Memory:** Không thêm mảng động.
- **O(1) Routing:** Cấu trúc nhánh tính trực tiếp từ Index.
- **Tường Lửa AIP₅:** Các segment độc lập, không rỉ tension chéo qua nhau. Tường lửa sinh thái sẽ chịu trách nhiệm cách ly chúng trên Map vật lý.

---

## 7. LỖ HỔNG ĐỐI CHIẾU CODE (30/04 02:50)

> ⚠️ **4 điểm hardcode `parent = (i-1)/fan_out` giả định 1 root duy nhất:**

| Dòng | Code | Ngữ cảnh | Mức |
|---|---|---|---|
| **322** | `parent = (i - 1) / active_fan_out` | Soft Apoptosis — Sẹo truyền lên cha | 🔴 parent xuyên segment |
| **659** | `parent = (i - 1) / active_fan_out` | Manas Drawer mapping | 🔴 drawer xuyên segment |
| **809** | `queen_idx = 0` | AIP₆ Kim Tự Tháp — hardcode root=0 | 🔴 Cần loop N roots |
| **813** | `first_child = queen_idx * fan_out + 1` | AIP₆ — con đầu | ✅ OK nếu queen_idx đúng |

### Fix cho dòng 322 và 659:
```diff
-      int parent = (i - 1) / zen::genome::active_fan_out;
+      // [G1] Segmentation: parent tính CỤC BỘ trong segment
+      int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
+      int local_i = i % seg_size;
+      int segment_root = (i / seg_size) * seg_size;
+      int is_segment_root = (local_i == 0);
+      // Nếu root: parent = chính mình (không truyền sẹo ra ngoài segment)
+      int local_parent = (local_i - 1) / zen::genome::active_fan_out;
+      int parent = citta_select(is_segment_root, i, segment_root + local_parent);
```

### Fix cho dòng 809:
```diff
-      int queen_idx = 0; // Bắt đầu từ đỉnh tháp
+      // [G1] Loop qua N segment roots
+      int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
+      for (int seg = 0; seg < zen::genome::active_segments; ++seg) {
+      int queen_idx = seg * seg_size; // Đỉnh tháp của segment này

       // ... (giữ nguyên nội dung AIP₆ bên trong) ...

+      } // end segment loop
```

### ⚠️ CẢNH BÁO: G1 phức tạp hơn G10/S3v2 nhiều
- Cần sửa **4 điểm** trong `citta_vithi.cpp` + thêm biến `active_segments` trong `karma_sankhara.hpp`
- AIP₆ cần bọc thêm 1 vòng for — ảnh hưởng hiệu năng (N × depth iterations)
- Khi `active_segments = 1`: backward compatible 100% (seg_size = total → local_i = i → parent giống cũ)
