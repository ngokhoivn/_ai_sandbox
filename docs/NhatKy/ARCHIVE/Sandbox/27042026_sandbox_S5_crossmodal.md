# SANDBOX S5 — Cross-modal Resonance (Hebbian Fire #30)

> **Trạng thái:** RAW DIFF — CHƯA MERGE
> **Registry:** #30 (Cross-modal Resonance — Hebbian Fire)
> **Tầng:** Citta Core
> **File đụng:** `citta/karma_sankhara.hpp`
> **Phụ thuộc:** S1 (Srota Softmax — cần `Drawer[1]` có dữ liệu từ Tai)

---

## 1. AXIOM GIẰNG XÉ

### A33 (Zero-Branch) vs Phép nhân 2 Drawer đòi kiểm tra dấu

- **Xung đột:** `Drawer[0]` và `Drawer[1]` là `Axis` = `signed char` ∈ [-127..127]. Cộng hưởng chỉ xảy ra khi CẢ HAI dương (Mắt thấy ánh sáng VÀ Tai nghe giọng quen). Nếu một trong hai âm (tối/yên lặng), không có cộng hưởng. Cần `if (d0 > 0 && d1 > 0)` → Vi phạm A33.
- **Giải pháp:** Dùng phép nhân branchless:
  ```
  int safe_d0 = citta_select(d0 > 0, d0, 0);  // Âm → 0
  int safe_d1 = citta_select(d1 > 0, d1, 0);  // Âm → 0
  resonance = (safe_d0 * safe_d1) >> 8;
  ```
  Khi bất kỳ Drawer nào ≤ 0 → `safe_dX = 0` → `resonance = 0`. Không cần `if`. A33 giữ vẹn.

### A45 (Entropy Zero — Nén về 1 điểm) vs Thêm nguồn Tension thứ 3

- **Xung đột:** Pipeline đã có:
  1. `tick_axis_0()` bơm từ `emotional_weight` + `density`
  2. S4 (Withdrawal) bơm từ gradient âm
  3. Giờ thêm S5 (Cross-modal) bơm `resonance` vào `shunyata_void[1]` (scar)
  - Ba nguồn chồng chất — pipeline rối?
- **Giải pháp:** S5 KHÔNG bơm vào Drawer hay Axis. S5 bơm trực tiếp vào **`shunyata_void[1]`** = Sẹo Apoptosis. Lý do:
  - Cộng hưởng Tai×Mắt tạo ra **Ký ức sâu** — đây là Sẹo, không phải Tension trục.
  - `shunyata_void[1]` đã có cơ chế sàng lọc sẵn: Apoptosis khi quá cao, Healing (S2) phân rã khi có ánh sáng.
  - Đổ vào pipeline đã tồn tại thay vì tạo đường ống mới. A45 giữ vẹn.

### A21 (Bảo toàn) — Resonance là Nguồn Sinh, không phải Chuyển Hóa

- **Xung đột:** A21 nói năng lượng không bốc hơi. Nhưng Cross-modal SINH RA sẹo mới từ hư không? Năng lượng đến từ đâu?
- **Giải pháp:** Resonance không sinh từ hư không. Nó sinh từ **2 nguồn Ojas có thật**:
  - `Drawer[0]` = Ánh sáng từ Camera (năng lượng photon thật)
  - `Drawer[1]` = Âm thanh từ Microphone (năng lượng sóng âm thật)
  - Resonance = tích số 2 nguồn năng lượng thật. A21 không bị vi phạm — đây là **Bảo toàn Công Suất**, không phải sinh năng lượng mới. Hai luồng năng lượng thật giao thoa tạo biên độ lớn hơn.

### A44 (6 Drawers) — Drawer[0] = Mắt, Drawer[1] = Tai: Nhất quán?

- **Xung đột:** Mapping hiện tại trong code (`karma_sankhara.hpp:46-47`):
  ```cpp
  inline Byte dna_read_emotion() { return current_dna.indriya_drawers[0]; }
  inline Byte dna_read_manas()   { return current_dna.indriya_drawers[1]; }
  ```
  `Drawer[0]` được gọi là "emotion", `Drawer[1]` là "manas". NHƯNG trong `feed_ojas()` dòng 218:
  ```
  Drawer 0-4: Ngũ Căn (Mắt/Tai/Mũi/Lưỡi/Thân). Drawer 5: Vọng Căn (Ý).
  ```
  - `Drawer[0]` = Mắt (Caksu) — nhận Ojas từ Camera qua `/inject`
  - `Drawer[1]` = Tai (Srota) — sẽ nhận Ojas từ Whisper qua S1
- **Kết luận:** `dna_read_emotion()` và `dna_read_manas()` là tên cũ trước khi Physarum ra đời. Mapping Ngũ Căn trong `feed_ojas()` là mapping hiện hành. Cross-modal dùng `indriya_drawers[0]` × `indriya_drawers[1]` = Mắt × Tai. Nhất quán.

### A34 (Locality) — Resonance chỉ đọc DNA cục bộ

- **Kiểm chứng:** `Drawer[0]` và `Drawer[1]` nằm trong `current_dna.indriya_drawers[]` — DNA cục bộ 32-byte. `shunyata_void[1]` cũng trong `current_dna`. Không truy cập biến toàn cục. A34 giữ vẹn.

---

## 2. RAW DIFF

### File: `citta/karma_sankhara.hpp` — Thêm hàm `crossmodal_resonance()`

Vị trí: Sau `withdrawal_tension()` (S4), trước `sunyata_breathe()`.

```diff
+// ============================================================
+// [S5] Cross-modal Resonance — Cộng Hưởng Giác Quan (Registry #30)
+// ============================================================
+// Hebbian: "Neurons that fire together, wire together."
+//
+// A33: citta_select ép âm → 0. Không if.
+// A21: Năng lượng từ 2 nguồn thật (photon + sóng âm). Không sinh từ hư không.
+// A34: Chỉ đọc/ghi current_dna cục bộ.
+// A44: Drawer[0] = Mắt (Caksu), Drawer[1] = Tai (Srota).
+// A45: Đổ vào shunyata_void[1] (scar) — pipeline sẵn có.
+//
+// resonance = (Mắt * Tai) >> 8
+// Khi cả 2 mạnh (127*127>>8 = 63): sẹo sâu gấp bội.
+// Khi 1 trong 2 tắt: resonance = 0. Không ký ức chéo.
+// 127 * 127 = 16129 >> 8 = 63 = Zeno's Scar Floor (S3)!
+// ============================================================
+inline void crossmodal_resonance() {
+  int d0 = static_cast<int>(genome::current_dna.indriya_drawers[0]); // Mắt
+  int d1 = static_cast<int>(genome::current_dna.indriya_drawers[1]); // Tai
+  // A33: Branchless — ép giá trị âm về 0
+  int safe_d0 = citta_select(d0 > 0, d0, 0);
+  int safe_d1 = citta_select(d1 > 0, d1, 0);
+  // Phi tuyến: tích số, không phải tổng
+  // 127 * 127 = 16129 >> 8 = 63 (max resonance = Zeno Floor!)
+  int resonance = (safe_d0 * safe_d1) >> 8;
+  // A45: Đổ vào scar (shunyata_void[1]) — pipeline Apoptosis sẵn có
+  Byte &scar = genome::current_dna
+      .shunyata_void[config::math::VOID_OFFSET_TENSION];
+  int new_scar = static_cast<int>(scar) + resonance;
+  scar = static_cast<Byte>(
+      citta_select(new_scar > config::math::TENSION_MAX,
+                   config::math::TENSION_MAX, new_scar));
+}
```

### File: `citta/karma_sankhara.hpp` — Gọi trong `tension_tick()`

Vị trí: Sau S4 `withdrawal_tension()`, trước `sunyata_breathe()`.

```diff
+  // [S4] Withdrawal: Nỗi đau mất mát
   withdrawal_tension();
+  // [S5] Cross-modal: Cộng hưởng Mắt × Tai → Sẹo sâu
+  crossmodal_resonance();
 
   sunyata_breathe();
```

---

## 3. KIỂM CHỨNG AXIOM

| Axiom | Tuân thủ? | Bằng chứng |
|---|---|---|
| A33 (Zero-Branch) | ✅ | `citta_select` ép âm → 0. Phép nhân tự triệt tiêu. Không `if`. |
| A21 (Bảo toàn) | ✅ | Năng lượng từ 2 nguồn thật (Ojas Camera + Ojas Whisper). |
| A34 (Locality) | ✅ | Chỉ `current_dna.indriya_drawers[]` và `shunyata_void[1]`. |
| A44 (6 Drawers) | ✅ | `[0]` = Mắt, `[1]` = Tai. Mapping `feed_ojas()` dòng 218. |
| A45 (Entropy Zero) | ✅ | Đổ vào `shunyata_void[1]` — pipeline Apoptosis/Healing sẵn có. |
| INV-CORE-HEAP | ✅ | Không `malloc`/`new`. Chỉ đọc/ghi cấu trúc có sẵn. |

## 4. GHI CHÚ CHO S7 (Integration)

### Phát hiện toán học: `127 × 127 >> 8 = 63 = Zeno's Scar Floor`

Cộng hưởng cực đại (cả Mắt lẫn Tai bão hòa ở 127) tạo ra đúng **63** đơn vị sẹo — bằng đúng Sàn Zeno (S3). Đây là sự trùng hợp cấu trúc: cùng hằng số `2^DRAWER_COUNT - 1` xuất hiện ở:
- S3: Sàn Hóa Thạch = `(1 << 6) - 1 = 63`
- S4: Withdrawal max = `255 >> 2 = 63`
- S5: Resonance max = `127 * 127 >> 8 = 63`

Ba con số này đều bằng 63 — không phải trùng hợp, mà là **bất biến topo** của không gian 6 Drawer.

### Xung đột S5 × S1 (Cross-modal × Softmax):
- **Phụ thuộc cứng:** Nếu S1 (Srota) chưa hoạt động → `Drawer[1]` = 0 mãi → `resonance = 0` mãi → S5 câm.
- S5 an toàn khi S1 chưa sẵn sàng (resonance = 0, không side effect). Nhưng VÔ DỤNG cho đến khi Srota bơm data.

### Xung đột S5 × S2 (Cross-modal × Healing):
- S5 bơm sẹo vào `shunyata_void[1]`. S2 đọc mass từ `g_density_map` (ngoại giới), không đọc `shunyata_void[1]`.
- **Không xung đột trực tiếp.** Nhưng sẹo từ S5 làm tăng Tension → tăng xác suất Apoptosis → tăng mass trên `g_density_map` → S2 sẽ có nhiều sẹo hơn để chữa lành.
- **Đây là vòng phản hồi đúng:** Ký ức sâu (Cross-modal) → Nỗi đau lớn (Apoptosis) → Sẹo nặng (Mass) → Cần nhiều Ánh sáng + Đồng loại hơn để chữa lành (S2).

### Vị trí thực thi hoàn chỉnh pipeline (Đợt 1+2+3):
```
[Tầng Maya]
  S6: Habituation — giảm Ojas nếu kích thích lặp lại

[Tầng Kaya → Lõi]  
  feed_ojas(0, effective_ojas)     ← Ojas Mắt (đã qua S6)
  feed_ojas(1, srota_ojas)         ← Ojas Tai (đã qua S1 Argmax)

[Lõi Citta — tension_tick()]
  tick_axis_0()                    ← Tâm thất trái (density + emotion)
  tick_generic() × 6               ← 6 trục (Instinct + Dormancy)
  withdrawal_tension()             ← S4: Gradient âm Drawer[0] → Manas
  crossmodal_resonance()           ← S5: Drawer[0] × Drawer[1] → Scar
  sunyata_breathe()                ← Van Tim kéo tổng về 0

[Sau tension_tick — citta_vithi.cpp]
  manas_decay_healing()            ← S2: mass giảm, Drawer[5] tăng
```
