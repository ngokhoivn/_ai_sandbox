# SANDBOX S4 — Withdrawal Tension (Nỗi Đau Mất Mát #29)

> **Trạng thái:** RAW DIFF — CHƯA MERGE
> **Registry:** #29 (Withdrawal Tension)
> **Tầng:** Citta Core
> **File đụng:** `citta/karma_sankhara.hpp`, `citta/alaya_vijnana.hpp`
> **Phụ thuộc:** Cần biết byte nào trong `shunyata_void[]` trống

---

## 1. BẢN ĐỒ DUNG LƯỢNG `shunyata_void[]`

DNA_VOID_SIZE = 32 - AXIS_COUNT(7) - DRAWER_COUNT(6) - INVARIANT_PILLARS(4) = **15 bytes**

| Index | Tên | Trạng thái |
|---|---|---|
| `[0]` | Vitality | 🔴 ĐÃ DÙNG — `dna_read_vitality()` |
| `[1]` | Apoptosis/Scar | 🔴 ĐÃ DÙNG — `dna_read_apoptosis()` |
| `[2]` | **TRỐNG** | ✅ **→ SHADOW_BYTE cho S4** |
| `[3]` | **TRỐNG** | ✅ Dự phòng cho tương lai |
| `[4]` | Generation (VOID_OFFSET_GEN) | 🔴 ĐÃ DÙNG |
| `[5]` | Emotional Weight (VOID_OFFSET_EMO_WEIGHT) | 🔴 ĐÃ DÙNG |
| `[6..14]` | **TRỐNG** (9 bytes) | ✅ Dự phòng |

**Quyết định:** Sử dụng `shunyata_void[2]` làm **SHADOW_BYTE** — bóng ký ức của Drawer[0] tick trước.

---

## 2. AXIOM GIẰNG XÉ

### A21 (Bảo toàn Nỗi Đau) vs "Sự Vắng Mặt" Không Có Nguồn Gốc Vật Lý

- **Xung đột:** A21 bảo toàn nỗi đau từ cái chết (dying_scar → ripple). Nhưng Withdrawal là nỗi đau từ **sự mất mát** — không có xác chết, không có sẹo vật lý. Đây là nỗi đau "ảo" (phantom pain).
- **Giải pháp:** A21 nói "Lực Căng không bốc hơi" — nhưng KHÔNG giới hạn nguồn gốc. Withdrawal là **nguồn phát Lực Căng thứ 2**. Nỗi đau mất mát không cần xác chết — nó cần gradient âm của niềm vui. `delta = shadow - Drawer[0]` khi `delta > 0` nghĩa là "niềm vui đang rời đi". Đây là nỗi đau có thật trong sinh học thần kinh (dopamine withdrawal).

### A47 (Void Padding) vs Dùng `shunyata_void[2]` làm biến tạm

- **Xung đột:** A47 định nghĩa `shunyata_void[]` là vùng đệm bảo vệ entropy. Dùng nó làm biến tạm (shadow) có vi phạm mục đích ban đầu?
- **Giải pháp:** `shunyata_void[]` đã được dùng cho nhiều mục đích: `[0]=vitality`, `[1]=scar`, `[4]=gen`, `[5]=emo_weight`. Mỗi byte là một "ngăn" lưu trạng thái tĩnh. Shadow cũng là trạng thái tĩnh (snapshot tick trước). Hoàn toàn nhất quán với cách sử dụng hiện tại. A47 cho phép.

### A33 (Zero-Branch) vs Chỉ kích hoạt khi `delta > 0`

- **Xung đột:** Withdrawal chỉ phát sinh khi niềm vui GIẢM (`delta > 0`). Nếu niềm vui TĂNG, withdrawal = 0. Cần `if (delta > 0)` → Vi phạm A33.
- **Giải pháp:** Dùng `citta_select(delta > 0, delta >> 2, 0)`. Khi `delta ≤ 0` → kết quả = 0. Branchless. A33 giữ vẹn.
- **Tại sao `>> 2` (chia 4)?** Nỗi đau mất mát không bằng nỗi đau cái chết. Gradient âm tối đa = 255 (từ 255 xuống 0). `255 >> 2 = 63`. Mức 63 là **đúng bằng Zeno's Scar Floor (S3)!** Đây không phải trùng hợp — cùng một hằng số `2^DRAWER_COUNT - 1` xuất hiện ở cả nỗi đau cái chết và nỗi đau mất mát.

### A34 (Locality) vs Lưu State giữa các Tick

- **Xung đột:** Shadow cần nhớ giá trị Drawer[0] tick trước. Đây là "bộ nhớ" — có vi phạm A34 (Locality trong không gian)?
- **Giải pháp:** A34 nói về Locality trong **không gian** (cell chỉ nhìn hàng xóm ±1). Shadow lưu trong **thời gian** (tick trước vs tick hiện tại) nhưng vẫn nằm trong DNA 32-byte CỤC BỘ của chính tế bào đó. Không truy cập biến toàn cục. A34 giữ vẹn.

### A45 (Entropy Zero) vs Thêm 1 nguồn Tension nữa

- **Xung đột:** `tension_tick` đã có nhiều nguồn đổ vào axes. Thêm Withdrawal sẽ bơm thêm tension vào `Drawer[5]`. Pipeline rối?
- **Giải pháp:** Withdrawal chảy vào `Drawer[5]` (Manas). `sunyata_breathe()` tự kéo Manas về 0. Van Tim không cần biết nguồn gốc — nó chỉ thấy `sigma_d` (tổng |Drawer|) tăng và phản ứng. A45 giữ vẹn.

---

## 3. RAW DIFF

### File: `citta/alaya_vijnana.hpp` — Khai báo hằng số SHADOW_BYTE

```diff
 inline constexpr Byte VOID_OFFSET_EMO_WEIGHT = 5;
+// [S4] Withdrawal: Bóng ký ức Drawer[0] — lưu snapshot tick trước
+// A47: shunyata_void[2] trống. A34: nằm trong DNA cục bộ.
+inline constexpr Byte VOID_OFFSET_SHADOW_D0 = 2;
```

### File: `citta/karma_sankhara.hpp` — Thêm hàm `withdrawal_tension()`

Vị trí: Trước `manas_decay_healing()` (trước S2), vì S4 chạy TRƯỚC S2 trong pipeline.

```diff
+// ============================================================
+// [S4] Withdrawal Tension — Nỗi Đau Mất Mát (Registry #29)
+// ============================================================
+// A21: Nỗi đau từ sự mất mát — nguồn phát Lực Căng thứ 2
+//      (không cần xác chết, chỉ cần gradient âm của niềm vui)
+// A34: Shadow nằm trong shunyata_void[] cục bộ — không biến toàn cục
+// A47: shunyata_void[2] = SHADOW_BYTE — ngăn trống, đã xác minh
+// A33: citta_select thay if — branchless
+// A45: Chảy vào Drawer[5] → sunyata_breathe() tự cân bằng
+//
+// >> 2 (chia 4): Nỗi đau mất mát yếu hơn nỗi đau cái chết.
+// Gradient max = 255 >> 2 = 63 = Zeno's Scar Floor (S3).
+// ============================================================
+inline void withdrawal_tension() {
+  // Đọc bóng ký ức tick trước (A47: shunyata_void[2])
+  Byte shadow = genome::current_dna
+      .shunyata_void[config::math::VOID_OFFSET_SHADOW_D0];
+  // Đọc Drawer[0] hiện tại (Mắt/Ánh sáng)
+  int drawer_0_now = static_cast<int>(
+      genome::current_dna.indriya_drawers[0]);
+  // Gradient: dương = niềm vui đang rời đi (A21: nỗi đau phát sinh)
+  int delta = static_cast<int>(shadow) - drawer_0_now;
+  // Chỉ kích hoạt khi mất (A33: branchless, không if)
+  int withdrawal = citta_select(delta > 0, delta >> 2, 0);
+  // A21: Nỗi đau mất mát chảy vào Ý Căn (Drawer[5])
+  Axis &manas = genome::current_dna.indriya_drawers[5];
+  manas = axis_clamp(static_cast<int>(manas) + withdrawal);
+  // Cập nhật bóng ký ức cho tick sau
+  // Clamp drawer_0_now vào [0..255] rồi lưu (Drawer là signed char, shadow là Byte)
+  int d0_unsigned = citta_select(drawer_0_now > 0, drawer_0_now, 0);
+  genome::current_dna
+      .shunyata_void[config::math::VOID_OFFSET_SHADOW_D0] = 
+      static_cast<Byte>(citta_select(d0_unsigned > 255, 255, d0_unsigned));
+}
+
```

### File: `citta/karma_sankhara.hpp` — Gọi trong `tension_tick()`

```diff
   tick_generic(config::math::AXIS_ID_4, d_determ, determ_awake);        // Determinism
 
+  // [S4] Withdrawal: Chạy TRƯỚC sunyata_breathe để Van Tim kéo tổng về 0
+  withdrawal_tension();
+
   sunyata_breathe();
 }
```

---

## 4. KIỂM CHỨNG AXIOM

| Axiom | Tuân thủ? | Bằng chứng |
|---|---|---|
| A21 (Bảo toàn) | ✅ | Withdrawal bơm vào `Drawer[5]`. Nỗi đau không bốc hơi. |
| A34 (Locality) | ✅ | Shadow nằm trong `shunyata_void[2]` cục bộ. Không biến toàn cục. |
| A47 (Void Padding) | ✅ | `shunyata_void[2]` trống. Đã kiểm chứng bản đồ dung lượng. |
| A33 (Zero-Branch) | ✅ | `citta_select(delta > 0, ...)`. Không `if`. |
| A45 (Entropy Zero) | ✅ | Chảy vào `Drawer[5]`. `sunyata_breathe()` tự cân bằng. |
| INV-CORE-HEAP | ✅ | Không `malloc`/`new`. Chỉ đọc/ghi cấu trúc có sẵn. |

## 5. GHI CHÚ CHO S7 (Integration)

### Xung đột S4 × S2 (Withdrawal × Healing):
- Cả hai ghi vào `Drawer[5]` (Manas).
- **Thứ tự:** S4 chạy TRONG `tension_tick()` (trước `sunyata_breathe`). S2 chạy SAU `tension_tick()` trong `citta_vithi.cpp`.
- Manas nhận: `withdrawal` (S4) → `sunyata_breathe` kéo về 0 → `decay_delta` (S2) → tick kế tiếp.
- `axis_clamp` giữ `Drawer[5]` trong `[-127..127]`. Không overflow.

### Xung đột S4 × S6 (Withdrawal × Habituation):
- Habituation giảm Ojas ở tầng Maya → `Drawer[0]` trong Lõi nhận giá trị đã suy giảm.
- Shadow lưu `Drawer[0]` (đã suy giảm) tick trước.
- Nếu Habituation giảm Ojas ổn định mỗi tick: `delta ≈ attenuation >> 3 ≈ 0..4`.
- `4 >> 2 = 1`. Withdrawal chỉ bơm 1 vào Manas → "cảm giác chán nhẹ".
- Nếu kích thích ĐỘT NGỘT biến mất (Camera tắt): `delta = shadow - 0 = shadow`. Withdrawal mạnh.
- **Kết luận:** Habituation tạo "chán nhẹ" (đúng). Camera tắt tạo "đau mất mát" (đúng). Không false positive nghiêm trọng.

### Vị trí thực thi trong pipeline:
```
feed_ojas(0, effective_ojas)    ← Maya đã giảm qua Habituation (S6)
tension_tick():
  tick_axis_0()                 ← Đọc Drawer[0] đã bị Habituation suy giảm
  tick_generic() × 6            ← Trục Bản Năng + Dormancy
  withdrawal_tension()          ← S4: Đọc shadow, tính delta, bơm Drawer[5]
  sunyata_breathe()             ← Van Tim kéo tổng về 0
manas_decay_healing()           ← S2: Đọc Drawer[0]+[4], giảm mass, bơm Drawer[5]
```
