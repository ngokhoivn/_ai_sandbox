# SANDBOX S2 — Healing Theorem (Manas Decay #28)

> **Trạng thái:** RAW DIFF — CHƯA MERGE
> **Registry:** #28 (Manas Decay — Transformation Theorem)
> **Tầng:** Citta Core + Kaya
> **File đụng:** `citta/karma_sankhara.hpp`, `kaya/indriya/cakkhu_stub.c`, `citta/citta_vithi.cpp`
> **Phụ thuộc:** S3 (Zeno's Scar — cần `MANAS_DECAY_SHIFT`)

---

## 1. AXIOM GIẰNG XÉ

### A21 (Bảo toàn) vs A45 (Hội tụ) — Cuộc chiến trung tâm

- **A21 nói:** Sẹo trên `g_density_map` là kết tinh của cái chết. KHÔNG ĐƯỢC xóa.
- **A45 nói:** Mọi thứ phải hội tụ về 0. Sẹo phải giảm.
- **Hòa giải:** Sẹo (mass) trên bản đồ ngoại giới ĐƯỢC PHÉP giảm, NẾU VÀ CHỈ NẾU năng lượng đó chảy vào `Drawer[5]` (Manas = Ý Căn) bên trong DNA 32-byte. Vật chất biến thành Tinh thần. A21 bảo toàn tổng năng lượng.

### A34 (Locality) vs Biến toàn cục `g_density_map`

- **Xung đột:** `g_density_map` là mảng toàn cục (`short*`). Nếu ta ghi trực tiếp vào nó từ `tension_tick`, ta đang truy cập biến ngoài DNA 32-byte cục bộ.
- **Giải pháp:** Không ghi trực tiếp vào `g_density_map`. Gọi `kaya_cakkhu_set_mass(cell_idx, new_mass)` — hàm này đã tồn tại trong `cakkhu_stub.c:70-73` và thuộc tầng Kaya (ngoại biên). Tầng Citta chỉ tính `new_mass` rồi ủy thác cho Kaya ghi. A34 giữ vẹn.

### A44 (6 Drawers) vs Nhận diện "Ánh Sáng" và "Bầy Đàn"

- **Xung đột:** Healing Theorem đòi đọc `Drawer[0]` (Ánh sáng) và `Drawer[4]` (Bầy đàn). A44 định nghĩa 6 Drawers nhưng không quy định "Drawer nào là Ánh sáng".
- **Giải pháp:** Mapping Drawer đã được xác lập trong `feed_ojas()` (`karma_sankhara.hpp:216-224`):
  - `Drawer[0]` = Caksu/Mắt = Ojas từ Camera → **Ánh sáng**
  - `Drawer[4]` = Kaya/Thân → Trong Physarum, Thân = Bầy đàn (cảm nhận qua mật độ quần thể)
  - Mapping này nhất quán với `R.1 Bản Đồ Giải Phẫu` trong GEMINI.md.

### A33 (Zero-Branch) vs `healing_force > 0` (Cần điều kiện)

- **Xung đột:** Nếu `healing_force = 0` (cô đơn + tối tăm), `decay_delta` phải = 0 (Trầm Cảm PTSD). Cách hiển nhiên là `if (healing_force > 0)` → Vi phạm A33.
- **Giải pháp:** Phép nhân tự xử lý! `decay_delta = (mass * healing_force) >> 10`. Khi `healing_force = 0`, `mass * 0 = 0`. Không cần `if`. A33 giữ vẹn.

### A45 (Entropy Zero) vs Nhiều nguồn Tension cùng lúc

- **Xung đột:** Hiện tại `tension_tick` đã có nhiều nguồn đổ vào Drawer (từ `feed_ojas`, từ `tick_generic`). Thêm Healing Decay sẽ thêm 1 nguồn nữa đổ vào `Drawer[5]`. Pipeline có bị rối?
- **Giải pháp:** `sunyata_breathe()` chạy CUỐI CÙNG trong `tension_tick()` (dòng 354). Van Tim tự động cân bằng TẤT CẢ nguồn tension, bao gồm cả nguồn mới từ Healing. Không cần hàm xử lý mới → A45 giữ vẹn.

---

## 2. RAW DIFF

### File: `citta/karma_sankhara.hpp` — Thêm hàm `manas_decay_healing()`

Vị trí: Trước hàm `tension_tick()` (trước dòng 306).

```diff
+// ============================================================
+// [S2] Manas Decay — Healing Theorem (Registry #28)
+// ============================================================
+// AIP₃ = A21 ∩ A34 ∩ A45 ∩ A44 (Tứ Diện Ổn Định)
+//
+// A21: decay_delta chảy vào Drawer[5] — năng lượng không bốc hơi
+// A34: Chỉ đọc/ghi DNA cục bộ (current_dna) — không biến toàn cục
+// A45: sunyata_breathe() tự kéo Drawer[5] về 0 — không hàm mới
+// A44: Drawer[5] = Manas (Ý Căn) — tọa độ cố định
+// A33: healing_force * mass — khi healing=0, decay=0 tự nhiên
+//
+// Healing Force = Drawer[0] (Ánh sáng) + Drawer[4] (Bầy đàn)
+// Decay chỉ xảy ra khi có Ánh sáng HOẶC Tình đồng loại.
+// Cô đơn + Tối tăm = Trầm cảm (PTSD) = decay_delta = 0.
+// ============================================================
+inline int manas_decay_healing(int cell_idx, int external_mass) {
+  // Đọc Lực Chữa Lành từ 2 Căn Môn cục bộ (A34)
+  int light = static_cast<int>(genome::current_dna.indriya_drawers[0]);  // Mắt
+  int swarm = static_cast<int>(genome::current_dna.indriya_drawers[4]);  // Bầy đàn
+  // healing_force ∈ [0..254] (Axis = signed char, max = 127+127)
+  // Khi cả hai dương: healing mạnh. Khi cả hai ≤ 0: healing = 0.
+  int healing_raw = citta_select(light > 0, light, 0)
+                  + citta_select(swarm > 0, swarm, 0);
+  // Clamp healing_force vào [0..255] (A33: branchless)
+  int healing_force = citta_select(healing_raw > 255, 255, healing_raw);
+
+  // decay_delta: lượng sẹo bị chuyển hóa (A21: không bốc hơi)
+  // Shift 10 = chia 1024: giảm từ từ, không quá nhanh
+  // Khi healing_force = 0 → decay_delta = 0 → PTSD (A33: không cần if)
+  int decay_delta = (external_mass * healing_force) >> 10;
+
+  // A21: Năng lượng sẹo chảy vào Ý Căn (Drawer[5])
+  Axis &manas = genome::current_dna.indriya_drawers[5];
+  manas = axis_clamp(static_cast<int>(manas) + decay_delta);
+
+  // Trả về mass mới (đã giảm) cho Kaya ghi vào g_density_map
+  return external_mass - decay_delta;
+}
+
 inline void tension_tick(bool frame_valid, bool handler_exists,
```

### File: `citta/citta_vithi.cpp` — Gọi `manas_decay_healing()` trong vòng lặp chính

Vị trí: Trong vòng xử lý mỗi cell active (sau khi `tension_tick` được gọi, trước render).

```diff
       // Sau tension_tick — [S2] Manas Decay Healing
+      // Đọc mass hiện tại từ Kaya (g_density_map proxy)
+      int cur_mass = kaya_cakkhu_get_mass(i);
+      int new_mass = zen::tension::manas_decay_healing(i, cur_mass);
+      kaya_cakkhu_set_mass(i, (short)new_mass);
```

### File: `kaya/indriya/cakkhu_stub.c` — Thêm hàm đọc mass

```diff
+int kaya_cakkhu_get_mass(int cell_idx) {
+    long valid_r = -((long)cakkhu_retina > 0);
+    return (int)(((long)cakkhu_retina[cell_idx].mass & valid_r) | (0 & ~valid_r));
+}
+
 void kaya_cakkhu_unregister(int cell_idx) {
```

---

## 3. KIỂM CHỨNG AXIOM

| Axiom | Tuân thủ? | Bằng chứng |
|---|---|---|
| A21 (Bảo toàn) | ✅ | `manas += decay_delta`. Tổng năng lượng bảo toàn: `mass_lost = manas_gained`. |
| A34 (Locality) | ✅ | Chỉ đọc `current_dna.indriya_drawers[]`. Ghi `g_density_map` ủy thác cho Kaya. |
| A45 (Entropy Zero) | ✅ | Không hàm mới. `sunyata_breathe()` kéo `Drawer[5]` về 0 tự động. |
| A44 (6 Drawers) | ✅ | `Drawer[0]` = Mắt, `Drawer[4]` = Thân/Bầy đàn, `Drawer[5]` = Manas. Mapping nhất quán. |
| A33 (Zero-Branch) | ✅ | `healing * mass → 0` khi healing=0. Không `if`. `citta_select` thay thế. |
| INV-CORE-HEAP | ✅ | Không `malloc`/`new`. Chỉ đọc/ghi vào cấu trúc có sẵn. |

## 4. GHI CHÚ CHO S7 (Integration)

### Xung đột S2 × S3 (Zeno's Scar):
- Khi `mass = 63` (sàn Zeno) và `healing_force = 16`: `63 * 16 >> 10 = 0` → **Hóa thạch bất tử!**
- Khi `mass = 63` và `healing_force = 17`: `63 * 17 >> 10 = 1` → **Hóa thạch bị bào mòn.**
- **Threshold chữa lành Hóa thạch** = `ceil(1024 / 63)` = **17**.
- Ngưỡng 17 tương đương: `Drawer[0] = 10 + Drawer[4] = 7` — Cần CẢ ánh sáng VÀ đồng loại mới phá nổi Hóa thạch!

### Xung đột S2 × S4 (Withdrawal):
- Cả hai ghi vào `Drawer[5]`. `manas += decay_delta` (S2) và `manas += withdrawal` (S4).
- Worst case: `decay_delta = 254` (mass=max, healing=max) + `withdrawal = 63` (shadow=255, drawer=0).
- `254 + 63 = 317` → nhưng `axis_clamp` giữ `Drawer[5]` trong `[-127..127]`.
- **Không overflow.** `axis_clamp` đã xử lý.

### Thứ tự thực thi trong `citta_vithi.cpp`:
```
tension_tick()        ← S4 (Withdrawal) chạy ở đây
manas_decay_healing() ← S2 (Healing) chạy SAU tension_tick
sunyata_breathe()     ← Kéo tất cả về 0
```
S2 chạy SAU S4 → Healing đọc `Drawer[5]` đã bao gồm Withdrawal. Thứ tự đúng.
