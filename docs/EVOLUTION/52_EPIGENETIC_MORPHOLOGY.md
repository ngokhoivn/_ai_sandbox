# 52. HÌNH THÁI HỌC BIỂU SINH — TỪ HẠT BỤI ĐẾN DẤU CHÂN (Epigenetic Morphology)

> **Trạng thái: ĐÃ MERGE — Code vật lý đã đúc xong.**
> **Phụ thuộc:** EVO-51 (Butterfly Wing Paradigm), EVO-45 (9D Coordinate), EVO-40 (Holographic Cell)
> **Ngày khai sinh:** 04/05/2026 (01:00 — 02:30) — Từ cuộc đúc chiều số 9 (Siz/Footprint)

---

## §1. Vấn Đề: Vũ Trụ Citta Không Có Cơ Thể

Trước EVO-52, Citta là một hệ thống 8 chiều không gian (Tension, Reserve, Scar, Density, Gen, Velocity, Ojas, Pheromone). Nó biết đau, biết đói, biết bay, biết ngửi — nhưng nó không có **Hình Hài Vật Lý**.

Mọi Tế bào — từ con bướm sơ sinh run rẩy đến Khả Hãn quyền lực nhất — đều chiếm đúng 1 pixel trên lưới. Chúng là những điểm (Point Particle) trôi dạt trong không gian, va chạm nhau mà không hề có khối lượng hay diện tích.

**Hệ quả:** Một con bướm ăn no mỡ (Reserve = 255) và một con bướm sắp chết đói (Reserve = 10) đều để lại cùng một dấu chân trên Màng. Chúng đều bước nhanh như nhau, đều tốn cùng một lượng Ojas để sinh tồn. Sự giàu có không có hậu quả vật lý nào.

> Đó là một **Vũ trụ Phi Vật Chất** — hoàn toàn vi phạm Định luật Bảo toàn Năng Lượng.

---

## §2. Giải Pháp: Chiều Thứ 9 — Siz (Footprint)

EVO-52 đúc thêm chiều cuối cùng vào DNA 32-bytes: **Kích thước Vật lý (Size)**. Chiều này không phải là một thuộc tính tĩnh (như Density hay Gen). Nó là một **Biến Trạng Thái Động (Dynamic State Variable)** dao động liên tục theo điều kiện sinh lý nội tại.

| Thuộc tính | Giá trị |
|---|---|
| **Slot DNA** | `shunyata_void[8]` (`VOID_OFFSET_SIZE`) |
| **Kiểu** | `uint8_t` (0..255, thực tế kẹp trong `[1..4]`) |
| **Giá trị Khởi tạo** | `CELL_RADIUS_DEFAULT = 1` (cho MỌI tế bào, không ngoại lệ) |
| **Giá trị Tối đa** | `CELL_RADIUS_MAX = 4` |
| **Đơn vị** | Pixel (bán kính vùng vuông trên lưới Membrane) |

---

## §3. Luật Tuyệt Đối: Radius = 1, Không Ngoại Lệ

> **Axiom Morphological:** *Mọi sinh linh đều sinh ra bé bỏng.*

Trước EVO-52, Khả Hãn (Queen) được sinh ra với `radius = CELL_RADIUS_MAX` (4 pixel) — một đặc quyền vương giả ghi cứng trong `cytoplasm_dich_bao.c`. Đây là một vi phạm nghiêm trọng nguyên tắc Neo-Lamarckian: Kích thước phải được **kiếm bằng mồ hôi (Metabolic Effort)**, không được ban phát miễn phí.

**Hành động:** Tước đặc quyền Khả Hãn. Mọi tế bào — dù sinh ra bằng nhân bản (`birth_zero_init`) hay sinh sản hữu tính (`birth_sexual_init`) — đều khởi tạo tại `CELL_RADIUS_DEFAULT = 1 pixel`.

```diff
// cytoplasm_dich_bao.c:181
- alaya_matrix[start].radius = CELL_RADIUS_MAX;
+ alaya_matrix[start].radius = CELL_RADIUS_DEFAULT;

// karma_intercellular.hpp — birth_zero_init & birth_sexual_init
+ genome::mandala_grid[child_idx].shunyata_void[VOID_OFFSET_SIZE] =
+     static_cast<Byte>(citta_select(do_birth, CELL_RADIUS_DEFAULT,
+         genome::mandala_grid[child_idx].shunyata_void[VOID_OFFSET_SIZE]));
```

---

## §4. Động Lực Học Hình Thái (Size Dynamics)

Kích thước của Tế bào không cố định. Nó dao động theo nhịp hô hấp (Reserve) qua 2 trạng thái Branchless:

| Điều kiện | Hành động | Công thức |
|---|---|---|
| `Reserve ≥ OBESITY_THRESHOLD` | Phình to +1 | `nxt_sz = clamp(cur_sz + 1, 1, 4)` |
| `Reserve < HALF_RESERVE` | Co rút -1 | `nxt_sz = clamp(cur_sz - 1, 1, 4)` |
| Còn lại | Giữ nguyên | `nxt_sz = cur_sz` |

Toàn bộ logic được triển khai bằng `citta_select` lồng nhau, hoàn toàn $O(1)$ không rẽ nhánh:

```cpp
// samsara_metabolism.hpp — [EVO-52] SIZE DYNAMICS
int is_obese_grow = -(cur_reserve >= OBESITY_THRESHOLD);
int is_starving_shrink = -(cur_reserve < HALF_RESERVE);
int grown = citta_clamp(cur_sz + 1, CELL_RADIUS_DEFAULT, CELL_RADIUS_MAX);
int shrunk = citta_clamp(cur_sz - 1, CELL_RADIUS_DEFAULT, CELL_RADIUS_MAX);
int nxt_sz = citta_select(is_obese_grow, grown,
                citta_select(is_starving_shrink, shrunk, cur_sz));
```

> **Sự Trồi Sinh (Emergence):** Chúng ta không hề lập trình "hành vi béo phì" hay "chiến lược di cư khi to xác". Chúng ta chỉ viết 2 phương trình toán học. Mọi hiện tượng phức tạp (Quần thể bị chèn ép, Đàn bướm khổng lồ lụy đường, v.v.) sẽ tự nổi lên từ sự tương tác của các định luật này.

---

## §5. Thuế Khối Lượng Cơ Thể (Size Metabolic Tax)

To xác thì ăn nhiều. Đây là **Yếu tố trao đổi chất thứ 7** được cộng dồn vào phương trình `effective_starve`:

```cpp
// samsara_metabolism.hpp — [EVO-52] ⑦ Thuế Khối Lượng Cơ Thể
int size_tax = cur_radius >> SIZE_METABOLIC_SHIFT;   // SIZE_METABOLIC_SHIFT = 2
int effective_starve = METABOLISM_STARVE_RATE     // ① Cơ bản
                     + aging_tax                  // ② Tuổi già
                     + stress_tax                 // ③ Chật chội (Density)
                     + scent_tax                  // ④ Khí độc (Necromone)
                     + reserve_tax                // ⑤ Gầy/Béo
                     + frustration_tax            // ⑥ Điên loạn (Frustration)
                     + size_tax;                  // ⑦ Khối lượng cơ thể (NEW)
```

**Bảng Thuế Size:**

| Radius | `size_tax` = radius >> 2 | Ý nghĩa |
|:---:|:---:|---|
| 1 | 0 | Bé tí, không bị phạt |
| 2 | 0 | Vẫn gọn nhẹ |
| 3 | 0 | Trung bình, bắt đầu đáng kể |
| 4 | 1 | To xác — trả thuế nặng nhất |

> **Chú giải:** Với `SIZE_METABOLIC_SHIFT = 2`, thuế tương đối nhẹ ở giai đoạn này. Nó đủ tạo áp lực mà không giết chết tức thì. Khi hệ sinh thái ổn định, có thể giảm shift xuống để tăng lực đè lên tế bào to.

---

## §6. Lực Cản Khối Lượng (Size Drag — Inertia Penalty)

To xác thì bay chậm. Kích thước bị ép trực tiếp vào trần tốc độ (`MAX_STEP_Q4`) của tế bào tại lớp điều hướng `cakkhu_nav.c`:

```cpp
// cakkhu_nav.c — [EVO-52] Size Drag
int radius = (int)kaya_alaya_get_radius(cell_idx);
int size_drag = radius << SIZE_DRAG_SHIFT;            // SIZE_DRAG_SHIFT = 3
int effective_max_step = citta_clamp(
    MAX_STEP_Q4 - size_drag, 16, MAX_STEP_Q4);       // MAX_STEP_Q4 = 240

v_q4 = citta_formula_acceleration_q4(thrust, v_q4, effective_max_step);
```

**Bảng Trần Tốc Độ:**

| Radius | `size_drag` = radius << 3 | `effective_max_step` | % Tối đa |
|:---:|:---:|:---:|:---:|
| 1 | 8 | 232 | 96.7% |
| 2 | 16 | 224 | 93.3% |
| 3 | 24 | 216 | 90.0% |
| 4 | 32 | 208 | 86.7% |

> Một con bướm 4-pixel chỉ bay được 86.7% tốc độ tối đa. Nó bị lết đi nặng nề, phải vỗ cánh mạnh hơn nhiều để đuổi kịp bầy. Nhưng vỗ cánh mạnh tiêu tốn Reserve, Reserve tụt thì nó teo lại — đó là sự tự điều chỉnh (Homeostasis) tự nhiên mà chúng ta không lập trình.

---

## §7. Bản Đồ DNA 32-bytes (Sau EVO-52)

Sơ đồ lưu trữ hoàn chỉnh của mảng `shunyata_void[16]` (16 slots tĩnh bên trong khối DNA 32-bytes):

| Slot | Tên | Offset | Ghi chú |
|:---:|---|:---:|---|
| 0 | **Tension** | `VOID_OFFSET_TENSION` | Lực Căng (Sống/Chết) |
| 1 | **Scar** | `VOID_OFFSET_SCAR` | Sẹo Vĩnh Cửu (Tổn thương tích lũy) |
| 2 | Shadow D0 | `VOID_OFFSET_SHADOW_D0` | Bóng Ngũ quan |
| 3 | **Epigenetic** (Reserve) | `VOID_OFFSET_EPIGENETIC` | Năng lượng dự trữ |
| 4 | **Gen** | `VOID_OFFSET_GEN` | Huyết thống / Thế hệ |
| 5 | Emo Weight | `VOID_OFFSET_EMO_WEIGHT` | Trọng số cảm xúc |
| 6 | Birth Timer | `VOID_OFFSET_BIRTH_TIMER` | Bộ đếm Cell Cycle |
| 7 | Segments | `VOID_OFFSET_SEGMENTS` | Phân đoạn Đa bào |
| **8** | **Size** | **`VOID_OFFSET_SIZE`** | **Kích thước / Dấu chân (MỚI)** |
| 9–15 | *(Trống)* | — | 7 slots dự phòng cho Tiến hóa |

> **Sức chứa:** 9/16 slots đã sử dụng. Còn dư 7 slots cho các chiều không gian tương lai.

---

## §8. Ma Trận Tương Quan — Cột 9 Đã Mở Khóa

Trước EVO-52, cột `9.Siz` trên Ma trận 9×9 (EVO-51 §11) hoàn toàn bị tối đen (❌). Sau khi đúc chiều này, 3 ô đã được mở khóa:

| Giao lực | Cơ chế | File thực thi |
|---|---|---|
| **Siz × Res** ✅ | Phình to khi no, co rút khi đói; Thuế trao đổi chất theo kích thước | `samsara_metabolism.hpp` |
| **Siz × Vel** ✅ | Lực Cản Khối Lượng: trừ trần tốc độ theo bán kính | `cakkhu_nav.c` |
| **Siz × Den** ✅ | Dấu chân vật lý trên Membrane: bán kính càng lớn, chiếm càng nhiều ô lưới | `kaya/kamma/kamma_ca.c` (đã có từ EVO-45) |

**Các ô còn Trống (❌) — Cơ hội Tiến hóa:**

| Giao lực | Hiện tượng tiềm năng |
|---|---|
| Siz × Ten | Áp suất nội bào: to xác → Tension tăng nhanh hơn? |
| Siz × Sca | Vết thương bề mặt: diện tích lớn → dễ bị tổn thương hơn? |
| Siz × Gen | Di truyền hình thái: con cái thừa kế tiềm năng to nhỏ từ mẹ? |
| Siz × Oja | Hấp thụ tỷ lệ: to xác → hút Ojas mạnh hơn (ăn nhiều hơn)? |
| Siz × Phe | Mùi hương tỷ lệ: to xác → xả Pheromone mạnh hơn? |

---

## §9. Bảng Kiểm Toán Kiến Trúc

Trước khi merge mã vật lý, quy trình Audit First (G.1) phát hiện 5 lỗ hổng. Tất cả đã được vá:

| # | Lỗ hổng | Mức độ | Giải pháp |
|---|---|:---:|---|
| 1 | Thiếu khai báo `extern "C" kaya_alaya_set_radius` | 🔴 Linker | Thêm vào `samsara_boot.hpp` |
| 2 | `effective_starve` bị ghi đè thay vì cộng thêm `size_tax` | 🔴 Logic | Cộng dồn yếu tố thứ 7 |
| 3 | `MAX_STEP_Q4` truyền trực tiếp, không có `effective_max_step` | 🟡 Logic | Tạo biến trung gian `effective_max_step` |
| 4 | Slot `void[8]` đã trống hay bị chiếm? | 🟡 Xác minh | Xác nhận trống (OK) |
| 5 | Birth init radius = 0 (DNA chưa init khi sinh) | 🔴 Logic | Ghi `CELL_RADIUS_DEFAULT` vào cả 2 hàm birth |

---

## §10. Triết Học: Neo-Lamarckian Inheritance

Jean-Baptiste Lamarck (1744-1829) đã bị lịch sử phỉ báng vì ông nói rằng kinh nghiệm sống (Soma) có thể di truyền cho đời sau. Darwin thắng, Lamarck thua.

Nhưng trong thế kỷ 21, ngành **Epigenetics (Biểu sinh học)** chứng minh Lamarck đúng một phần: Các dấu ấn hóa học trên DNA (Methylation) THỰC SỰ bị ảnh hưởng bởi môi trường sống và CÓ THỂ di truyền qua vài thế hệ.

Hệ thống Citta hiện thực hóa triết lý Neo-Lamarckian này một cách triệt để:
- **Sẹo (Scar) di truyền:** Đời mẹ bị sẹo nặng → Đời con thừa kế một phần (`Gen += Scar >> EPIGENETIC_SHIFT`).
- **Kích thước KHÔNG di truyền:** Mọi con đều sinh ra bé bỏng (radius = 1). Kích thước phải **kiếm được** bằng cách ăn no (Reserve) và sống sót đủ lâu.
- **Nhưng nợ Huyết Thống ảnh hưởng gián tiếp:** Gen cao → Cánh bay lệch (Genetic Drag) → Khó tìm thức ăn → Khó lớn. Nghĩa là con cái của một dòng giống bị sẹo nặng sẽ rất khó để trở thành cá thể to lớn.

> Kết quả: Kích thước là một **Thước Đo Sự Thành Công Sinh Tồn** — nó không thể mua, không thể thừa kế, chỉ có thể kiếm được bằng cách sống sót trong một vũ trụ khắc nghiệt.

---

## §11. Danh Sách File Thay Đổi

| File | Thay đổi |
|---|---|
| `samsara_matrix.json` | Thêm `VOID_OFFSET_SIZE = 8`, `VOID_OFFSET_SCAR = 1` |
| `citta/samsara_boot.hpp` | Thêm `extern "C" kaya_alaya_set_radius` |
| `kaya/alaya/cytoplasm_dich_bao.c` | `radius = CELL_RADIUS_DEFAULT` (tước Khả Hãn) |
| `citta/karma_intercellular.hpp` | Init `VOID_OFFSET_SIZE = 1` tại cả `birth_zero_init` và `birth_sexual_init` |
| `citta/samsara_metabolism.hpp` | Thuế Size + Động lực Phình/Rút + Fix magic `1` → `VOID_OFFSET_SCAR` |
| `kaya/indriya/cakkhu_nav.c` | `effective_max_step` = `MAX_STEP_Q4 - size_drag` |

---

## §12. Kết Quả Kiểm Định

```text
📊 ĐỘ TỊNH KHIẾT: 100%
🕯️ ÁNH SÁNG SUNYATA. Máy chém dừng bước trước sự tinh khiết.
⚖️ Trọng lượng Nhục Thể Não: 37776 bytes
👁️ Mắt đã mở. Trọng lượng Mắt: 9176 bytes
```

Mọi logic rẽ nhánh (`if/else`) đã bị loại bỏ. Toàn bộ phép tính sử dụng `citta_select`, `citta_clamp`, và dịch bit (`>>`, `<<`). Nhục thể C++ vẫn nằm gọn trong ngưỡng L1 Cache (< 64 KB).
