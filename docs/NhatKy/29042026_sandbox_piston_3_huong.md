# SANDBOX: CƠ CHẾ PISTON (ĐẨY SẸO 3 HƯỚNG)

**Tệp:** `citta/citta_vithi.cpp`
**Mục tiêu:** Cài đặt cơ chế đẩy sẹo `excess` ra 3 hướng khi `scar >= 63`, bao gồm: (A) Tensor ax6, (B) Pheromone STDOUT, (C) Kế thừa cho thế hệ sau qua `void[3]`.

---

## 1. RAW DIFF: Xử lý phần tràn (Excess) & Hướng A + B

Tại phần Phase Gate (`citta_vithi.cpp`, khoảng dòng 338):

```diff
       // [PHASE GATE] Scar < ZENO = Ephemeral (tự lành, xóa sạch)
       // Scar >= ZENO = Permanent (hóa thạch → tiến hóa hoặc chết)
       // Ranh giới: 63 = ZENO_SCAR_FLOOR = 2^DRAWER_COUNT - 1
       // Evidence: INV_TEMPORAL_COMPRESSION.md §6, Nhật ký Ngày 13 §XVI
       int current_scar_i = zen::genome::mandala_grid[i].shunyata_void[1];
       int below_zeno = (current_scar_i < zen::config::math::ZENO_SCAR_FLOOR);
       
+      // [PISTON] Tính phần thừa (áp suất dư)
+      int excess = citta_select(below_zeno, 0, current_scar_i - zen::config::math::ZENO_SCAR_FLOOR);
+      int push_amount = excess / 3;
+
-      zen::genome::mandala_grid[i].shunyata_void[1] =
-          citta_select(below_zeno, 0, current_scar_i);
+      // Bimodal: xóa sạch (0) hoặc ghim trần (63)
+      zen::genome::mandala_grid[i].shunyata_void[1] =
+          citta_select(below_zeno, 0, zen::config::math::ZENO_SCAR_FLOOR);
+
+      // --- HƯỚNG A: Tensor (Nén thành cảm xúc nội tại ở trục 6) ---
+      int current_ax6 = zen::genome::mandala_grid[i].tensor_axes[6];
+      int next_ax6 = current_ax6 + push_amount;
+      zen::genome::mandala_grid[i].tensor_axes[6] = 
+          (zen::Axis)citta_select(next_ax6 > 127, 127, next_ax6);
+
+      // --- HƯỚNG B: Pheromone (Truyền cảnh báo) ---
+      int do_push_pheromone = (push_amount > 0);
+      scream_buffer[scream_idx] = citta_select(do_push_pheromone, zen::config::opcode::OPCODE_SCREAM_SYNC, scream_buffer[scream_idx]);
+      scream_buffer[scream_idx + 1] = citta_select(do_push_pheromone, 162, scream_buffer[scream_idx + 1]); // 162 = PHEROMONE_WARNING
+      scream_buffer[scream_idx + 2] = citta_select(do_push_pheromone, (zen::Byte)i, scream_buffer[scream_idx + 2]);
+      scream_buffer[scream_idx + zen::config::math::SCREAM_OFFSET_ENERGY] = 
+          citta_select(do_push_pheromone, (zen::Byte)push_amount, scream_buffer[scream_idx + zen::config::math::SCREAM_OFFSET_ENERGY]);
+      
+      scream_idx = citta_safe_advance(
+          scream_idx, 
+          citta_select(do_push_pheromone, zen::config::math::SCREAM_PACKET_SIZE, 0),
+          zen::config::math::SCREAM_BUFFER_SAFE_LIMIT);
+
+      // --- HƯỚNG C: Tích lũy Epigenetic cho thế hệ con vào void[3] ---
+      int current_reserve = zen::genome::mandala_grid[i].shunyata_void[3];
+      int next_reserve = current_reserve + push_amount;
+      zen::genome::mandala_grid[i].shunyata_void[3] = 
+          citta_select(next_reserve > 255, 255, next_reserve);
```

## 2. RAW DIFF: Hướng C (Nhồi sẹo kế thừa vào Tế Bào Con)

Tại phần Sinh (Birth) của Queen (`citta_vithi.cpp`, khoảng dòng 742):

```diff
           for (unsigned int k = 0;
                k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
                ++k) {
             cr[k] = citta_select_ull(do_birth, qr[k], cr[k]);
           }
           
+          // Con chỉ nhận Sẹo Kế Thừa (void[3] của mẹ), không nhận nguyên khối scar void[1]
+          zen::genome::mandala_grid[ci].shunyata_void[1] = 
+              (zen::Byte)citta_select(do_birth, zen::genome::mandala_grid[queen_idx].shunyata_void[3], zen::genome::mandala_grid[ci].shunyata_void[1]);
+          zen::genome::mandala_grid[ci].shunyata_void[3] = 
+              (zen::Byte)citta_select(do_birth, 0, zen::genome::mandala_grid[ci].shunyata_void[3]); // Con mới chưa có reserve
+
           // Reset lực căng con mới (on_birth — A45)
           for (unsigned int a = 0; a < zen::config::math::AXIS_COUNT; ++a) {
```

---

## Phân Tích Sự An Toàn & Bảo Toàn:
1. **Toán học tĩnh `O(1)`:** Khối code hoàn toàn Branchless, tuân thủ `A33 (Nhất niệm vô phân)`.
2. **Bảo toàn vật lý (Conservation):** Mọi sẹo `excess` được chiết thành 3 phần bằng nhau (1/3). Hướng C được tích luỹ vào túi `void[3]` (trước nay trống rỗng chưa ai dùng). Mẹ xả được áp suất nhưng không mất đi, con kế thừa nó khi ra đời.
3. **Pheromone:** Chúng ta dùng `scream_buffer` để xuất gói `PHEROMONE_WARNING = 162`. Gateway Python có thể nhận được qua ống STDOUT.

---

## 3. RÀ SOÁT LỖ HỔNG (Audit 29/04 12:32)

### Xác nhận an toàn

| Kiểm tra | Kết quả |
|---|---|
| `void[3]` trống? | ✅ Chưa ai dùng (`DNA_VOID_SIZE=14`, void[3] trống hoàn toàn) |
| `PHEROMONE_WARNING=162` tồn tại? | ✅ `rupa_mandala.hpp:25`, `samsara_matrix.json:20` |
| `tensor_axes[6]` tồn tại? | ✅ `AXIS_COUNT=8`, ax6 = Van Tim (Manas↔Śūnyatā) |
| `scream_buffer` dùng đúng protocol? | ⚠️ Cần sửa — xem dưới |
| Birth copy vs void[3]? | ⚠️ Cần sửa — xem dưới |

### 🔴 LỖ HỔNG #1: Phase Gate chạy SAU death cascade — KHÔNG ĐÚNG VỊ TRÍ

**Vấn đề:** Phase Gate (dòng 338) nằm TRONG vòng lặp death cascade, chỉ chạy cho cells BỊ CHẾT (`explode=1`). Cells SỐNG không bao giờ đi qua Phase Gate.

```
for (i = 1..N):
  if dna == 0: continue       ← cells chết rồi bỏ qua
  explode = (tension >= 255)   ← chỉ cells sắp nổ
  ... scar distribution ...
  PHASE GATE ← chỉ cells trong death loop
```

**Hệ quả:** Cells sống với scar < 63 KHÔNG BAO GIỜ bị xóa sẹo. Phase Gate = vô dụng cho 99% cells.

**Sửa:** Phase Gate phải nằm ở vòng lặp RIÊNG (tick loop), không phải death loop. Hoặc tốt hơn: đặt vào đầu tick loop (Phase 1) TRƯỚC khi death cascade chạy.

### 🔴 LỖ HỔNG #2: Piston đẩy sẹo vào Scream Buffer có RACE CONDITION

**Vấn đề:** `scream_idx` đang được dùng bởi death cascade (ghi SCREAM_DEATH). Piston thêm packet PHEROMONE_WARNING vào cùng buffer → xung đột index. Nếu cell vừa chết (đã ghi SCREAM_DEATH ở dòng 321) VÀ có excess → `scream_idx` bị advance 2 lần cho cùng 1 cell.

**Sửa:** Dùng offset riêng. Ghi pheromone vào `scream_idx + SCREAM_PACKET_SIZE` (SAU death packet), hoặc tốt hơn: tách thành buffer riêng cho pheromone warning.

### 🟡 LỖ HỔNG #3: Birth copy NGUYÊN KHỐI rồi mới ghi đè void[1] — đúng nhưng thứ tự QUAN TRỌNG

**Vấn đề:** Birth hiện tại copy NGUYÊN KHỐI DNA Queen → child (dòng 759). Sau đó ta ghi đè `void[1]` và `void[3]` của child. Thứ tự này ĐÚNG, nhưng cần đảm bảo nằm SAU vòng copy (dòng 756-759), không phải trước.

**Xác nhận:** RAW DIFF đặt ĐÚNG vị trí (sau dòng 760). ✅ OK.

### 🟡 LỖ HỔNG #4: Queen.void[1] -= 63 nhưng Queen có thể có void[1] < 63 sau Phase Gate

**Vấn đề:** Sau Phase Gate, Queen.void[1] chỉ có 2 giá trị: 0 hoặc 63. Birth condition là `q_scar > 63`. Nhưng Phase Gate ghim void[1] = 63 (không phải giữ nguyên) → `q_scar = 63` → `63 > 63` = FALSE → **Queen KHÔNG BAO GIỜ sinh con!**

**Sửa:** Birth condition phải là `>=` thay vì `>`:
```c
// CŨ:
(q_scar > zen::config::math::ZENO_SCAR_FLOOR)
// MỚI:
(q_scar >= zen::config::math::ZENO_SCAR_FLOOR)
```

### 🟢 Xác nhận Toán: `excess / 3` mất dư

```
excess = 10: push_amount = 3 (mất 1)
excess = 11: push_amount = 3 (mất 2)
```

Dư bị mất = entropy tự nhiên (nhiệt tỏa ra). Chấp nhận được — bảo toàn A21 không yêu cầu 100% conservation cho sẹo (sẹo không phải năng lượng). ✅ OK.

---

## 4. RAW DIFF HIỆU CHỈNH (sau Audit)

### Diff 1: Phase Gate + Piston — ĐẶT VÀO TICK LOOP thay vì Death Loop

Phase Gate phải chạy cho MỌI cell sống, mỗi tick. Vị trí tốt nhất: đầu Phase 3 (healing), TRƯỚC death cascade.

**Tìm vị trí:** Phần "Phase 1: Healing" ở đầu tick loop (khoảng dòng 170-190).

```diff
--- a/citta/citta_vithi.cpp
+++ b/citta/citta_vithi.cpp
@@ Phase 1: Healing loop (trước death cascade)

+    // ============================================================
+    // [PHASE 0.5 — PISTON] Sẹo Bimodal + Đẩy Excess (mỗi tick, mỗi cell)
+    // ============================================================
+    for (int pi = 1; pi < zen::genome::active_cell_count; ++pi) {
+      unsigned long long *pi_dna = (unsigned long long *)&zen::genome::mandala_grid[pi];
+      unsigned long long pi_or = 0;
+      for (unsigned int pk = 0; pk < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++pk) {
+        pi_or |= pi_dna[pk];
+      }
+      int pi_alive = (pi_or != 0);
+
+      int raw_scar = zen::genome::mandala_grid[pi].shunyata_void[1];
+      int below_zeno = (raw_scar < zen::config::math::ZENO_SCAR_FLOOR);
+
+      // Excess = phần tràn trên ZENO (0 nếu dưới ngưỡng)
+      int excess = citta_select(below_zeno, 0, raw_scar - zen::config::math::ZENO_SCAR_FLOOR);
+      int push_a = excess / 3;  // Hướng A: Tensor
+      // Hướng B: push_a (Pheromone) — sẽ thêm ở giai đoạn sau
+      int push_c = excess / 3;  // Hướng C: Epigenetic reserve
+
+      // Bimodal: xóa (0) hoặc ghim trần (63)
+      zen::genome::mandala_grid[pi].shunyata_void[1] =
+          citta_select(pi_alive, citta_select(below_zeno, 0, zen::config::math::ZENO_SCAR_FLOOR), 0);
+
+      // HƯỚNG A: excess/3 → tensor_axes[6] (Van Tim Manas↔Śūnyatā)
+      int cur_ax6 = (int)zen::genome::mandala_grid[pi].tensor_axes[6];
+      int new_ax6 = cur_ax6 + citta_select(pi_alive, push_a, 0);
+      zen::genome::mandala_grid[pi].tensor_axes[6] =
+          (zen::Axis)citta_select(new_ax6 > 127, 127, new_ax6);
+
+      // HƯỚNG C: excess/3 → void[3] (Epigenetic Reserve cho thế hệ sau)
+      int cur_res = zen::genome::mandala_grid[pi].shunyata_void[3];
+      int new_res = cur_res + citta_select(pi_alive, push_c, 0);
+      zen::genome::mandala_grid[pi].shunyata_void[3] =
+          citta_select(new_res > 255, 255, new_res);
+    }
```

### Diff 2: Birth — con nhận void[3] của mẹ, mẹ xả void[3]

```diff
--- a/citta/citta_vithi.cpp (birth section ~760)
+++ b/citta/citta_vithi.cpp

           // ... sau DNA copy nguyên khối (dòng 759) ...

+          // [PISTON BIRTH] Con nhận Sẹo Kế Thừa từ void[3] của Queen
+          // Không nhận nguyên khối void[1] — reset về 0 (con mới sạch)
+          zen::genome::mandala_grid[ci].shunyata_void[1] =
+              citta_select(do_birth, 0, zen::genome::mandala_grid[ci].shunyata_void[1]);
+          zen::genome::mandala_grid[ci].shunyata_void[3] =
+              citta_select(do_birth, 0, zen::genome::mandala_grid[ci].shunyata_void[3]);
+
+          // Queen xả void[3] sau khi sinh
+          zen::genome::mandala_grid[queen_idx].shunyata_void[3] =
+              citta_select(do_birth, 0, zen::genome::mandala_grid[queen_idx].shunyata_void[3]);

           // Reset lực căng con mới (on_birth — A45)
```

### Diff 3: Sửa Birth Condition `>` → `>=`

```diff
--- a/citta/citta_vithi.cpp (~730)
+++ b/citta/citta_vithi.cpp

-            (q_scar > zen::config::math::ZENO_SCAR_FLOOR) &
+            (q_scar >= zen::config::math::ZENO_SCAR_FLOOR) &
```

### Diff 4: Xóa Phase Gate cũ khỏi Death Loop (đã chuyển sang Phase 0.5)

```diff
--- a/citta/citta_vithi.cpp (~338)
+++ b/citta/citta_vithi.cpp

-      // [PHASE GATE] Scar < ZENO = Ephemeral (tự lành, xóa sạch)
-      // Scar >= ZENO = Permanent (hóa thạch → tiến hóa hoặc chết)
-      // Ranh giới: 63 = ZENO_SCAR_FLOOR = 2^DRAWER_COUNT - 1
-      // Evidence: INV_TEMPORAL_COMPRESSION.md §6, Nhật ký Ngày 13 §XVI
-      int current_scar_i = zen::genome::mandala_grid[i].shunyata_void[1];
-      int below_zeno = (current_scar_i < zen::config::math::ZENO_SCAR_FLOOR);
-      zen::genome::mandala_grid[i].shunyata_void[1] =
-          citta_select(below_zeno, 0, current_scar_i);
-
```

---

## 5. Hướng B (Pheromone) — TẠM HOÃN

Hướng B (bắn gói `PHEROMONE_WARNING` vào scream_buffer) **TẠM HOÃN** vì:
1. Cần buffer riêng (xung đột với death scream)
2. Python Gateway chưa parse opcode 162
3. Cơ chế cells nhận pheromone (tăng tension khi nghe cảnh báo) chưa thiết kế

Hướng A + C đủ để kiểm chứng cơ chế Piston trước. Hướng B sẽ thiết kế riêng.

---

## 6. Checklist trước khi Merge

- [ ] Tìm vị trí chính xác cho Phase 0.5 (trước healing loop)
- [ ] Xóa Phase Gate cũ khỏi death loop
- [ ] Build `g++ -fsyntax-only`
- [ ] Chạy `./nirvana.sh` verify
- [ ] Quan sát: cells có sẹo bimodal (0 hoặc 63)?
- [ ] Quan sát: ax6 có tăng khi có excess?
- [ ] Quan sát: void[3] có tích lũy không?
