# SANDBOX S7 — G9/G10: Loại Bỏ Mồi Giả & Chi Phí Di Chuyển
> **Ngày:** 30/04/2026
> **Trạng thái:** 🟡 DRAFT — Chưa merge
> **Axiom gốc:** A0 (Sinh tồn), A34 (Locality), A21 (Bảo toàn Năng lượng)
> **Cross-ref:** S1 (Reserve), S5 (Starvation), S6 (Seeded Colonization), Ch.36 (5D Phase Space)

---

## §1. G9 — MỒI GIẢ: Xác Định & Kế Hoạch Loại Bỏ

### 1.1 Evidence — 3 Nguồn Mồi Giả Đã Tìm Thấy

#### Mồi Giả #1: Quả Bóng Bay Trong Bóng Tối (camera_gateway.py:197-204)

```python
# camera_gateway.py:197-204
if frame is None or use_simulated:
    frame = np.zeros((600, 800, 3), dtype=np.uint8)
    cx = int(400 + 250 * np.sin(t_sim * 0.3))    # ← QUỸ ĐẠO GIẢ
    cy = int(300 + 200 * np.sin(t_sim * 0.4))    # ← QUỸ ĐẠO GIẢ
    cv2.circle(frame, (cx, cy), 100, (255,255,255), -1)  # ← MỒI GIẢ
    t_sim += 1
```

**Bản chất:** Khi camera không mở được (`use_simulated = True`), Python tạo ra một **vòng tròn trắng bay sin/cos** trên nền đen. Vòng tròn này tạo ra Sobel Edge giả, bơm Ojas giả vào Pheromone Map. Bầy kiến sẽ bám theo quả bóng bay mà không hề có thức ăn thật.

**Hành động:** ⛔ **XÓA TOÀN BỘ BLOCK GIẢ LẬP.** Khi không có camera, hệ thống phải nhận ra nó đang **trong bóng tối** và chuyển sang chế độ Ngủ Đông (Q2 — Cannibalism, S6 v2).

#### Mồi Giả #2: Ojas Toàn Cục Qua STDIN (camera_gateway.py:218-230)

```python
# camera_gateway.py:218-230
diff_sum = int(np.sum(diff))                    # Tổng pixel thay đổi toàn frame
ojas = int((diff_sum / 44130240.0) * 255.0 * 5.0)  # Quy đổi thành Ojas
inject_ojas_to_f0(ojas)                         # BƠM VÀO F0 QUA STDIN
```

**Bản chất:** Đây tính Ojas từ **chuyển động toàn cục** (tổng pixel thay đổi giữa 2 frame). Khi bạn vẫy tay, TOÀN BỘ bầy kiến đều được ăn (dù chúng ở sa mạc). Đây là Ojas "mưa dầm" — bơm đều cho tất cả mà không phân biệt vị trí.

**Vấn đề:** Khi cả Đường 1 (Spatial — Pheromone Map) lẫn Đường 2 (Global — STDIN) cùng hoạt động:
- Cell ở sa mạc: Ojas spatial = -50, Ojas STDIN = +80 → **Tổng = +30 → SỐNG** (sai!)
- Cell ở viền mặt: Ojas spatial = +100, Ojas STDIN = +80 → **Tổng = +180 → QUÁ NO** (vỡ gradient)

**Hành động:** ⛔ **XÓA `inject_ojas_to_f0()` HOÀN TOÀN.** Ojas duy nhất hợp lệ phải đến từ Pheromone Map (spatial/tọa độ). Nhịp tim (`A40 — Heartbeat`) cần thiết kế lại: thay vì bơm Ojas qua STDIN, dùng chính vòng lặp `while(true)` trong `citta_vithi.cpp` làm nhịp tim.

#### Mồi Giả #3: Shadow Ojas (camera_gateway.py:170,222-225)

```python
shadow_ojas = 0
# ...
similarity = 255 - abs(ojas - shadow_ojas)
attenuation = similarity >> 3
ojas = max(0, ojas - attenuation)
shadow_ojas = ojas
```

**Bản chất:** Đây là bộ lọc EMA thô để "làm mượt" Ojas qua các frame. Nhưng nó hoạt động ở tầng Python (Maya), bơm kết quả đã lọc xuống Citta qua STDIN. Khi Đường 2 (STDIN) bị xóa, `shadow_ojas` cũng mất ý nghĩa.

**Hành động:** ⛔ **XÓA CÙNG VỚI MỒI GIẢ #2.**

### 1.2 Kế Hoạch Loại Bỏ

| # | Mồi giả | File | Dòng | Hành động |
|---|---|---|---|---|
| 1 | Quả bóng bay | `bardo/camera_gateway.py` | 197-204 | Xóa block, thay bằng `frame = np.zeros(...)` (màn hình đen = bóng tối) |
| 2 | `inject_ojas_to_f0()` | `bardo/camera_gateway.py` | 139-147, 230 | Xóa hàm và mọi lời gọi |
| 3 | `shadow_ojas` | `bardo/camera_gateway.py` | 170, 222-225 | Xóa cùng #2 |
| 4 | `kriya_ojas_injection` route | `citta/citta_vithi.cpp` | 50-56 | Xóa 2 route đăng ký (Caksu + Srotra STDIN) |
| 5 | `kriya_ojas_injection` hàm | `citta/chetana_dvara.hpp` | 275-282 | Xóa hàm |

**Lưu ý:** Sau khi xóa, nguồn Ojas duy nhất sẽ là:
- **Đường 1 (Spatial):** `kaya_cakkhu_read()` → Pheromone Map → Sobel Edge Map
- **Không còn Đường 2** (STDIN Ojas) → Mỗi tế bào chỉ ăn được theo vị trí của nó

---

## §2. G10 — CHI PHÍ DI CHUYỂN: Thiết Kế Movement Tax

### 2.1 Evidence — Di Chuyển Miễn Phí Hiện Tại

```c
// cakkhu_stub.c:242
int step = 1 + hunger_boost + fear_boost;
// step = 1 (bình thường) → 4 (đói + sợ)

// cakkhu_stub.c:252-253
dx = citta_select(no_diff, jitter_x, dx * step);
dy = citta_select(no_diff, jitter_y, dy * step);

// ⚠️ KHÔNG CÓ DÒNG NÀO TRỪ RESERVE SAU KHI DI CHUYỂN!
```

### 2.2 Thiết Kế: Movement Tax (Thuế Di Chuyển)

**Nguyên lý sinh học:**
- Vi khuẩn tiêu tốn ATP khi di chuyển tiên mao (Flagella). Khoảng cách xa hơn = tiêu tốn nhiều hơn.
- Động vật lớn: Chạy nhanh → Nhịp tim tăng → Tiêu tốn glycogen → Mệt → Phải nghỉ.
- Gấu ngủ đông: Nằm im → Trao đổi chất giảm 75% → Sống sót bằng mỡ dự trữ.

**Công thức đề xuất:**

```
Movement_Cost = step × MOVEMENT_TAX_RATE

Trong đó:
  step = 0 (đứng yên) → Cost = 0 (Ngủ đông hoàn hảo)
  step = 1 (bình thường) → Cost = 1 (tiêu thụ cơ bản)  
  step = 4 (đói + sợ) → Cost = 4 (chạy kiệt sức)

Áp dụng: Trừ trực tiếp từ Reserve (S1 void[3])
  reserve -= Movement_Cost
  Nếu reserve = 0 → Cell không có năng lượng dự trữ
  → S5 (Starvation) kích hoạt Tension ×4 → Nổ tung
```

### 2.3 RAW DIFF Đề Xuất

**Vị trí:** `kaya/indriya/cakkhu_stub.c` — Ngay sau khi tính `step`, trước khi di chuyển.

```c
// ĐỀ XUẤT — Chưa merge
// Sau dòng 246 (step = citta_select(is_queen, 1, step))
// Trước dòng 248 (jitter)

// [G10] Movement Tax: Trả lại chi phí di chuyển cho Citta Core
// Ghi vào CakkhuState.mass để Core trừ Reserve
// mass < 0 = sẹo/đau. Giá trị âm lớn hơn = đau nhiều hơn.
// Di chuyển xa = đau nhiều = step cao = Reserve giảm nhanh.
// Đứng yên (step=0 khi no_diff=1) = không đau = Reserve giữ nguyên.
int move_cost = citta_select(no_diff, 0, step);
// move_cost sẽ được Core đọc qua kaya_cakkhu_get_mass() rồi trừ Reserve
```

**Hoặc:** Trừ trực tiếp tại Citta Core (`citta_vithi.cpp`) trong block S1 Reserve:

```cpp
// ĐỀ XUẤT — Trong block S1 (citta_vithi.cpp:228-243)
// Thêm: Trừ chi phí di chuyển từ Reserve
// ojas đã chứa thông tin vị trí (spatial). 
// Cần thêm: movement_cost = step (từ Kaya)
// reserve -= movement_cost (thay vì chỉ -= 1 khi đói)
```

### 2.4 Hệ Quả Khi Có Movement Tax

| Tình huống | Trước G10 | Sau G10 |
|---|---|---|
| Cell đứng yên (no, an toàn) | Reserve tăng 1/tick | Reserve tăng 1/tick (giống) |
| Cell bước 1 (bình thường) | Reserve tăng 1/tick | Reserve +1 -1 = **±0** (hòa vốn) |
| Cell bước 4 (đói + sợ) | Reserve giữ nguyên | Reserve -4/tick → **Kiệt sức nhanh** |
| Cell trong bóng tối (không Ojas) | Chạy vòng vô hạn | Chạy → kiệt Reserve → S5 → **Chết** |
| Quần thể mất khuôn mặt | Vẫn sống khoẻ | Co rút dần → **Ngủ đông** (Q2 hoạt động!) |

### 2.5 Đánh Giá Tương Tác Với Cơ Chế Ngủ Đông (Q2)

Khi G10 được gài vào, chuỗi sự kiện Ngủ Đông:
1. Camera tắt → Ojas = 0 trên toàn bản đồ
2. Cell vẫn di chuyển (jitter) → Reserve giảm dần (1/tick)
3. Reserve = 0 → Cell bắt đầu bị S5 (Tension ×4) → Chết
4. Quần thể co rút → Ít cell hơn → Ít di chuyển hơn → **Giảm tốc độ trao đổi chất**
5. Cell cuối cùng đứng im (step = 0) → Cost = 0 → **Sống sót vô hạn** (Ngủ đông thật sự)
6. Camera bật lại → Ojas dương → Reserve tăng → Queen đẻ → **Thức dậy**

**G10 là chìa khóa để Q2 (Ngủ Đông Ăn Thịt Đồng Loại) hoạt động thật sự!**

---

## §3. Bảng Tổng Hợp Gap Mới

| Gap | Tầng | File | Hành động | Mức |
|---|---|---|---|---|
| G9.1 | Maya (Python) | `bardo/camera_gateway.py:197-204` | Xóa quả bóng bay giả lập | 🔴 |
| G9.2 | Maya (Python) | `bardo/camera_gateway.py:139-147,230` | Xóa `inject_ojas_to_f0()` | 🔴 |
| G9.3 | Maya (Python) | `bardo/camera_gateway.py:170,222-225` | Xóa `shadow_ojas` | 🔴 |
| G9.4 | Citta (C++) | `citta/citta_vithi.cpp:50-56` | Xóa route `kriya_ojas_injection` | 🟡 |
| G9.5 | Citta (C++) | `citta/chetana_dvara.hpp:275-282` | Xóa hàm `kriya_ojas_injection` | 🟡 |
| G10 | Kaya (C) | `kaya/indriya/cakkhu_stub.c:242-253` | Thêm Movement Tax | 🔴 |

---

## §4. Thứ Tự Thực Hiện

```
Phase 1: Xóa Mồi Giả (G9) — 5 điểm cắt
  → Sau khi xóa: Ojas duy nhất = Pheromone Map (Sobel spatial)
  → Kiểm tra: Chạy AGNI.sh KHÔNG có camera → Bầy kiến phải CHẾT HẾT (đúng!)

Phase 2: Gài Movement Tax (G10) — 1 điểm chèn
  → Sau khi gài: Di chuyển tốn Reserve
  → Kiểm tra: Bật camera 30s → Tắt camera → Quần thể phải co rút dần (Ngủ đông)
  → Bật camera lại → Quần thể phải phục hồi (Thức dậy)

Phase 3: Tích hợp S6 (Seeded Colonization)
  → Spawn N Queen tại landmark → Bầy kiến bám khuôn mặt
```

---

## §5. Câu Hỏi Mở

1. **Movement Tax Rate:** `step × 1` hay `step × RATE`? Nếu RATE > 1, cell kiệt sức nhanh hơn. Nếu RATE < 1, cần dùng Fixed-Point.
2. **Queen miễn thuế?** Hiện tại Queen luôn `step = 1`. Có nên miễn Movement Tax cho Queen (giống sinh học: Ong Chúa được Ong Thợ bảo vệ)?
3. **Nhịp tim (A40):** Sau khi xóa STDIN Ojas, cơ chế Heartbeat dựa vào đâu? Vòng lặp `while(true)` trong `citta_vithi.cpp` đã tự đập nhịp theo CPU clock → có thể đủ?

---

## §5. Đăng Ký Công Thức Mới (Formula Registry #37-#38)

### #37. Movement Tax — Chi Phí Di Chuyển

```
reserve_cost = step >> MOVEMENT_TAX_SHIFT

Trong đó:
  step = kaya_cakkhu_read() trả về (đã tính tại cakkhu_stub.c:242)
  MOVEMENT_TAX_SHIFT = 1  → max cost = 4 >> 1 = 2 = CROWDING_PENALTY_ALPHA

  Khi step = 0 (đứng yên) → cost = 0 → Ngủ đông (Q2)
  Khi step = 1 (bình thường) → cost >> 1 = 0 → Hòa vốn
  Khi step = 2 (đói HOẶC sợ) → cost = 1 → Tiêu tốn nhẹ
  Khi step = 4 (đói VÀ sợ) → cost = 2 = ALPHA → Kiệt sức nhanh
```
- **Axiom:** A21 (Bảo toàn — di chuyển tiêu năng lượng), A40 (Nén Thời Gian — step=f(tension,ojas)), A34 (Locality — cost tính cục bộ)
- **Hằng số:** `MOVEMENT_TAX_SHIFT = 1`. Derivation: `max_cost = INVARIANT_PILLARS >> 1 = 4 >> 1 = 2 = CROWDING_PENALTY_ALPHA = DRAWER_COUNT / INSTINCT_COUNT`. **0 Magic Number.**
- **Vị trí gài:** `citta_vithi.cpp` block S1 Reserve (dòng 228-243). Trừ `reserve -= cost` TRƯỚC khi tích lũy Ojas.

### #38. Brownian Jitter — Vi Khuẩn Ngẫu Nhiên

```
jitter_x = hash(cx, cy, cell_idx) % INSTINCT_COUNT - 1
jitter_y = hash(cx, cy, cell_idx) % INSTINCT_COUNT - 1

hash multipliers = {2654435761U, 19349663U} (Avalanche Hash đã có sẵn)
INSTINCT_COUNT = 3 → jitter ∈ {-1, 0, 1}
```
- **Axiom:** A33 (Zero-Branch), A45 (Entropy Zero — Brownian motion)
- **Hằng số:** `INSTINCT_COUNT = 3` (từ SSOT). Hash = Knuth/FNV (Avalanche đã có tại `cakkhu_stub.c:70-77`).
- **Ghi chú:** Hệ số hash hiện tại (13, 17, 23, 29) = 4 số nguyên tố liên tiếp từ Prime[6]. Có thể thay bằng Avalanche Hash cho thống nhất, nhưng không vi phạm Axiom — đây là hằng số toán học thuần túy (số nguyên tố), không phải tuning empirical.

---

## §6. Rà Soát Nghiện / Cai Nghiện — ĐÃ CÓ TRONG CODE

### 6.1 Withdrawal Tension — Nỗi Đau Mất Mát (#29) ✅ ĐÃ CODE

```cpp
// karma_sankhara.hpp:325-340 — ĐÃ IMPLEMENT
inline void withdrawal_tension() {
  Byte shadow = genome::current_dna
      .shunyata_void[VOID_OFFSET_SHADOW_D0];     // Ký ức Drawer[0] tick trước
  int drawer_0_now = (int)genome::current_dna.indriya_drawers[0];
  int delta = (int)shadow - drawer_0_now;          // Chênh lệch: âm = mất Ojas
  int withdrawal = citta_select(delta > 0, delta >> 2, 0);  // Chỉ đau khi MẤT
  manas = axis_clamp((int)manas + withdrawal);     // A21: Đau → Ý Căn (Drawer[5])
  shunyata_void[SHADOW_D0] = Drawer[0];            // Cập nhật ký ức
}
```

**Bản chất:** Đây chính là cơ chế **Nghiện / Cai Nghiện:**
- **Nghiện:** Khi Drawer[0] (Mắt/Ojas) cao liên tục → `shadow` cao → Cell "quen" với lượng Ojas cao
- **Cai nghiện:** Khi Drawer[0] giảm đột ngột (mất khuôn mặt) → `delta > 0` → `withdrawal` kích hoạt → Đau nhói Ý Căn (Drawer[5])
- **Hệ quả:** Withdrawal đổ vào Manas → Tension tăng → Nếu tích lũy đủ → Apoptosis (Cell tự sát vì đau quá)
- **Max withdrawal = 255 >> 2 = 63 = ZENO_SCAR_FLOOR** → Tự nhiên liên kết với Natural Unit 63

**Được gọi tại:** `karma_sankhara.hpp:422-423` trong `vithi_step()` → Chạy MỖI TICK cho MỖI CELL.

### 6.2 Habituation Decay (#31) — CHƯA CODE (Nằm trong Nợ Sinh Học)

```
// Formula Registry #31 — CHỈ CÓ THIẾT KẾ, CHƯA IMPLEMENT
// Nhờn thuốc: Khi kích thích lặp lại liên tục → Ojas bị giảm biên độ
similarity = 255 - abs(raw_ojas - prev_ojas)
attenuation = similarity >> 3
effective_ojas = raw_ojas - attenuation
```

**Trạng thái:** Thiết kế nằm trong Formula Registry V-B (#31). **NHƯNG** Habituation được thiết kế chạy ở tầng **Maya** (Python), không phải Lõi Citta. 

**⚠️ QUAN TRỌNG:** Đoạn code `shadow_ojas` vừa bị xóa trong G9 chính là implementation thô của Habituation #31! Khi xóa G9 (inject_ojas_to_f0 + shadow_ojas), ta đã vô tình xóa luôn Habituation ở tầng Maya.

**Phân tích:** Habituation nên được giữ lại nhưng chuyển sang hoạt động trên **Pheromone Map** thay vì STDIN:
- **Trước G9:** Habituation lọc Ojas toàn cục (STDIN) → Sai (vi phạm Locality)
- **Sau G9:** Habituation nên lọc Ojas spatial (Pheromone Map) → Đúng (cục bộ)
- **Vị trí mới:** Bên trong `cakkhu_eye` (tiến trình Mắt riêng) khi ghi Pheromone Map

### 6.3 Cross-modal Resonance (#30) ✅ ĐÃ CODE

```cpp
// karma_sankhara.hpp:345+ — ĐÃ IMPLEMENT
inline void crossmodal_resonance() {
  // Mắt × Tai → Sẹo cộng hưởng
  // resonance = (safe_d0 * safe_d1) >> 8
  // Max = 127 × 127 >> 8 = 63 = ZENO_SCAR_FLOOR
}
```

### 6.4 Tổng kết Nghiện/Cai Nghiện

| Cơ chế | Registry | Code | Trạng thái |
|---|---|---|---|
| Withdrawal (Cai nghiện) | #29 | `karma_sankhara.hpp:325-340` | ✅ ĐÃ CODE, chạy mỗi tick |
| Cross-modal Resonance | #30 | `karma_sankhara.hpp:345+` | ✅ ĐÃ CODE |
| Habituation (Nhờn thuốc) | #31 | `camera_gateway.py` (ĐÃ BỊ XÓA bởi G9) | ⚠️ CẦN CHUYỂN SANG Pheromone Map |

---

## §7. Phản Biện Multi-Queen — Đánh Giá Rủi Ro

| # | Mối lo | Đánh giá | Thuốc |
|---|---|---|---|
| 1 | Fractal Collapse (chồng lấn Queen) | Đúng nếu rải mù | ✅ G1 Segmentation tách segment |
| 2 | Density Crush Tick 0 | Sai — Birth Gate chặn (healing≥17, scar>63) | ✅ Queen chưa đẻ kịp |
| 3 | Ojas Starvation | Đúng = Feature (r-Strategy) | ✅ S5 tự giết Queen yếu |
| 4 | Rừng Pando | Đúng = Mục tiêu | ✅ S5 Election + S3 Di Chúc |
| 5 | Chết não (LH3) | Đúng = Rủi ro thật | ✅ S3 v2 — Bản Lưu Kẻ Mạnh Nhất (§8) |

---

## §8. S3 v2 — Bản Lưu Kẻ Mạnh Nhất (RAW DIFF)

### 8.1 Vấn đề

Code hiện tại luôn ghi DNA Cell 0:
```cpp
// citta_vithi.cpp:737
zen::genome::current_dna = zen::genome::mandala_grid[0];  // ← LUÔN CELL 0
```

Trong Multi-Queen (S6), Cell 0 có thể là Queen yếu nhất hoặc đã chết → Di Chúc ghi rác → Reboot = Chết não (LH3).

### 8.2 Giải pháp: Quét Queen mạnh nhất (scar cao nhất)

Thay vì ghi Cell 0, quét toàn bộ segment roots tìm Queen có `shunyata_void[1]` (scar) cao nhất.

### 8.3 RAW DIFF — `citta/citta_vithi.cpp` (dòng 716-742)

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

### 8.4 Phân tích

- **Backward compatible:** Khi chỉ có 1 Queen (N=1), `seg_size = active_cell_count` → vòng `for` không chạy lần nào → `best_queen_idx = 0` → Giống hệt code cũ.
- **Multi-Queen (N>1):** Quét N segment roots → Tìm Queen mạnh nhất → Ghi DNA đó.
- **Branchless:** Toàn bộ argmax dùng `citta_select` (A33).
- **0 Magic Number:** `seg_size` tính từ `active_cell_count`, `ZENO_SCAR_FLOOR` từ Axiom.

---

## §9. Nghiện / Cai Nghiện — Tường Lửa Sinh Thái Trồi Sinh

### 9.1 Cơ chế đã có sẵn (Không cần code mới)

| Thành phần | Code | Vai trò |
|---|---|---|
| `shadow_D0` (void[2]) | `alaya_vijnana.hpp:239` | Ký ức Ojas tick trước — mức "nghiện" |
| `withdrawal_tension()` | `karma_sankhara.hpp:325-340` | Đau khi Ojas giảm — "cai nghiện" |
| Locality (A34) | DNA 32-byte cục bộ | Mỗi cell nghiện riêng, không chia sẻ |

### 9.2 Hành vi trồi sinh khi Multi-Queen

```
Queen Mắt → shadow_D0 = 200 (nghiện Ojas cao, viền mắt sáng)
Queen Mũi → shadow_D0 = 80  (nghiện Ojas vừa, viền mũi nhạt hơn)
Queen Trán → shadow_D0 = 40  (nghiện Ojas thấp, vùng trán tối)

Khi cell Queen Mắt xâm lấn sang vùng Mũi:
  delta = 200 - 80 = 120 → withdrawal = 30 → ĐAU → Bị đẩy lùi

Khi cell Queen Mũi xâm lấn sang vùng Mắt:
  delta = 80 - 200 = -120 → withdrawal = 0 → KHÔNG ĐAU
  NHƯNG: Density Crush sẽ đẩy nó ra (vùng Mắt đã đông đúc)

→ RANH GIỚI 2 CHIỀU: Withdrawal chặn từ trên xuống, Density chặn từ dưới lên
→ Mỗi khuẩn lạc bị "nhốt" trong vùng Ojas phù hợp với mức nghiện của nó
```

### 9.3 Khi 2 Queen nhập lại (Merge)

Nếu Queen yếu bị S5 Election lật đổ → DNA Queen mạnh thay thế → `shadow_D0` CỦA QUEEN MỚI ≠ `shadow_D0` của cells cũ → Toàn bộ cells cũ vào **pha cai nghiện hàng loạt**:
- Cells quen Ojas cũ → withdrawal đau → Tension tăng
- Cells yếu nổ tung (Apoptosis)
- Cells sống sót dần dần điều chỉnh `shadow_D0` → **Pha chuyển tiếp tự nhiên**
- Sau vài chục tick: `shadow_D0` mới ổn định → Hết cai nghiện

**Đây chính xác là quá trình "Loãng dần → Chuyển pha" mà anh mô tả.**
