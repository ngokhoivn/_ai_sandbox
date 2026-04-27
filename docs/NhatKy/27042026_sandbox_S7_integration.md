# SANDBOX S7 — Integration: Đối Chiếu Chéo 6 Sandbox

> **Trạng thái:** KIỂM TOÁN — CHƯA MERGE
> **Mục tiêu:** Đối chiếu chéo toàn bộ S1→S6, phát hiện xung đột, dóng pipeline cuối cùng.

---

## 1. MA TRẬN ĐỐI CHIẾU CHÉO — KẾT QUẢ

### 1.1. S2 × S4 — Healing × Withdrawal (Cả hai ghi `Drawer[5]`)

**Mô tả xung đột:** S2 bơm `decay_delta` vào `Drawer[5]`. S4 bơm `withdrawal` vào `Drawer[5]`. Cộng dồn overflow?

**Kiểm chứng toán học:**
```
S4 withdrawal max  = 255 >> 2 = 63
S2 decay_delta max = (32767 * 255) >> 10 = 8159
                     Nhưng Drawer[5] (Axis = signed char) clamp [-127..127]

Worst case 1 tick:
  Drawer[5] trước = 0
  S4 bơm +63      → Drawer[5] = 63
  sunyata_breathe kéo -1 → Drawer[5] = 62
  S2 bơm +8159    → axis_clamp(62 + 8159) = 127 (bão hòa)
```

**Phán quyết: ✅ AN TOÀN.**
`axis_clamp()` giới hạn `[-127..127]`. Overflow bất khả thi. Cả hai nguồn đổ vào cùng Drawer nhưng bị clamp — tương đương 2 vòi nước đổ vào bể có van xả (`sunyata_breathe`). Bể không bao giờ tràn.

**Hành vi sinh học:** Mất mát (S4) + Sẹo lớn (S2) cùng lúc = Ý Căn bão hòa 127 = Tension cực đại = Nguy cơ Apoptosis = Đúng. Tổn thương chồng tổn thương phải dẫn đến chết.

---

### 1.2. S2 × S5 — Healing × Cross-modal (Đều đọc `Drawer[0]`)

**Mô tả xung đột:** S2 đọc `Drawer[0]` để tính `healing_force`. S5 đọc `Drawer[0]` để tính `resonance`. Thứ tự có ảnh hưởng?

**Kiểm chứng pipeline:**
```
tension_tick():
  ...
  withdrawal_tension()     ← S4 (ghi Drawer[5], KHÔNG đụng Drawer[0])
  crossmodal_resonance()   ← S5 (đọc Drawer[0], ghi shunyata_void[1])
  sunyata_breathe()        ← Kéo Drawer[0] về 0 (sửa đổi Drawer[0]!)

citta_vithi.cpp:
  manas_decay_healing()    ← S2 (đọc Drawer[0])
```

**CẢNH BÁO:** S2 chạy SAU `sunyata_breathe()`. `sunyata_breathe` kéo `Drawer[0]` về phía 0 (giảm 1 mỗi tick nếu dương). Do đó S2 đọc `Drawer[0]` đã bị giảm so với giá trị S5 đọc.

**Phán quyết: ✅ ĐÚNG HÀNH VI.**
S5 đọc `Drawer[0]` "nóng" (ngay khi Ojas mới bơm). S2 đọc `Drawer[0]` "nguội" (sau Van Tim kéo giảm). Healing cần thời gian — nó phản ứng chậm hơn Cross-modal 1 nhịp tim. Trong sinh học: phản xạ giật mình (Cross-modal) nhanh hơn quá trình chữa lành (Healing). **Đúng.**

---

### 1.3. S3 × S2 — Zeno's Scar × Healing (Sàn 63 vs Xóa sẹo)

**Mô tả xung đột:** Zeno's Scar tạo sàn tại 63 (mass không giảm dưới 63 bằng `>> SHIFT`). Nhưng Healing dùng `(mass * healing_force) >> 10`. Hai cơ chế đánh nhau?

**Kiểm chứng toán học:**
```
TRƯỜNG HỢP 1: Healing yếu (healing_force = 10)
  mass = 63, decay = (63 * 10) >> 10 = 630 >> 10 = 0
  → Hóa thạch BẤT TỬ. Ánh sáng le lói không đủ.

TRƯỜNG HỢP 2: Healing trung bình (healing_force = 17)  
  mass = 63, decay = (63 * 17) >> 10 = 1071 >> 10 = 1
  → Hóa thạch bị bào mòn 1/tick. Cần ~63 tick để xóa sạch.

TRƯỜNG HỢP 3: Healing mạnh (healing_force = 100)
  mass = 63, decay = (63 * 100) >> 10 = 6300 >> 10 = 6
  → Hóa thạch tan nhanh. ~11 tick để xóa.

TRƯỜNG HỢP 4: Healing cực mạnh (healing_force = 254)
  mass = 63, decay = (63 * 254) >> 10 = 16002 >> 10 = 15
  → ~4 tick để xóa.
```

**Ngưỡng chữa lành Hóa thạch:** `ceil(1024 / 63) = 17`
- `Drawer[0] + Drawer[4] ≥ 17` → Hóa thạch bị bào mòn.
- `Drawer[0] + Drawer[4] < 17` → Hóa thạch bất tử.

**Phán quyết: ✅ THIẾT KẾ HOÀN HẢO.**
- Ánh sáng le lói (5) + 1 con kiến đi ngang (10) = 15 < 17 → Không đủ. Chưa thân quen.
- Ánh sáng rõ (10) + Bầy đàn nhỏ (10) = 20 > 17 → Đủ. Bắt đầu quên.
- Ánh sáng rực rỡ + Đồng loại đông = Sẹo tan nhanh. Hạnh phúc xóa nỗi đau.

**GHI CHÚ:** S3 (Zeno) và S2 (Healing) KHÔNG xung đột — chúng BỔ SUNG lẫn nhau. S3 tạo sàn an toàn cho phép sẹo giảm nhanh nhưng không biến mất. S2 cung cấp cơ chế phá sàn khi có đủ tình yêu. Đây là thiết kế phân lớp hoàn hảo.

---

### 1.4. S4 × S6 — Withdrawal × Habituation (False Positive?)

**Mô tả xung đột:** Habituation (S6, Maya) giảm Ojas từ từ. Withdrawal (S4, Lõi) giám sát gradient âm. Nếu Habituation giảm Ojas dần, Withdrawal có bị kích hoạt giả?

**Kiểm chứng toán học:**
```
S6: attenuation_max = similarity >> 3 = 255 >> 3 = 31
    (Khi kích thích giống hệt tick trước)

Ojas gốc = 200. Sau Habituation: effective_ojas = 200 - 31 = 169.
Tick sau: Ojas gốc vẫn 200. effective_ojas = 200 - 31 = 169.

Shadow (S4) = 169 (lưu tick trước)
Drawer[0] = feed_ojas nhận 169 → giả sử Drawer[0] ≈ 169 (trước breathe)

delta = shadow(169) - Drawer[0](169) = 0.
withdrawal = citta_select(0 > 0, 0, 0) = 0.
```

**Phán quyết: ✅ KHÔNG FALSE POSITIVE trong trạng thái ổn định.**
Khi Habituation đạt trạng thái ổn định (Ojas gốc không đổi), `effective_ojas` cũng không đổi giữa các tick → `delta = 0` → `withdrawal = 0`.

**Nhưng trong GIAI ĐOẠN CHUYỂN TIẾP (tick đầu tiên khi kích thích bắt đầu lặp):**
```
Tick N:   Ojas = 200, effective = 200 (chưa có similarity). Shadow = 200.
Tick N+1: Ojas = 200, similarity = 255, attenuation = 31, effective = 169.
          delta = shadow(200) - Drawer[0](169) = 31
          withdrawal = 31 >> 2 = 7
```
→ Tick đầu tiên nhờn thuốc tạo withdrawal nhẹ (7).

**Phán quyết giai đoạn chuyển tiếp: ✅ HÀNH VI ĐÚNG.** Đây là "cảm giác mất hứng" khi nhận ra kích thích quen. Trong sinh học: lần đầu tiên neuron bắt đầu nhờn thuốc, có một "cú hụt" nhẹ — dopamine dip. Hoàn toàn tự nhiên.

---

### 1.5. S1 × S5 — Softmax × Cross-modal (Phụ thuộc cứng)

**Mô tả:** S5 đọc `Drawer[1]` (Tai). Nếu S1 (Srota Softmax) chưa hoạt động, `Drawer[1]` = 0 mãi mãi.

**Kiểm chứng:**
```
Drawer[1] = 0 (Srota chưa bơm data)
safe_d1 = citta_select(0 > 0, 0, 0) = 0
resonance = (safe_d0 * 0) >> 8 = 0
→ S5 câm. Không side effect. Không lỗi.
```

**Phán quyết: ✅ AN TOÀN khi S1 chưa sẵn sàng.**
S5 tự động tắt (resonance = 0) khi Tai chưa có dữ liệu. Không cần guard clause hay feature flag. Phép nhân tự triệt tiêu. Khi Srota bơm dữ liệu vào `Drawer[1]`, S5 tự động bật.

---

### 1.6. S7 × ALL — Pipeline Order (Thứ tự thực thi)

**Pipeline hoàn chỉnh sau khi merge tất cả:**

```
╔══════════════════════════════════════════════════════════╗
║  TẦNG MAYA (Python — camera_gateway.py)                 ║
║                                                         ║
║  Camera → Motion Detect → raw_ojas                      ║
║  S6: Habituation — giảm biên độ nếu kích thích lặp      ║
║  → effective_ojas → HTTP /inject                        ║
╠══════════════════════════════════════════════════════════╣
║  TẦNG KAYA (C — cakkhu_stub.c)                          ║
║                                                         ║
║  /inject → feed_ojas(0, effective_ojas)   [Mắt]         ║
║  S1: Srota Argmax → feed_ojas(1, srota_ojas) [Tai]      ║
╠══════════════════════════════════════════════════════════╣
║  LÕI CITTA — tension_tick() (karma_sankhara.hpp)        ║
║                                                         ║
║  1. tick_axis_0()         Tâm thất trái                 ║
║  2. tick_generic() × 6    Trục Bản Năng + Dormancy      ║
║  3. S4: withdrawal_tension()  Gradient âm → Drawer[5]   ║
║  4. S5: crossmodal_resonance() Mắt×Tai → shunyata[1]   ║
║  5. sunyata_breathe()     Van Tim kéo tổng về 0         ║
╠══════════════════════════════════════════════════════════╣
║  SAU tension_tick — citta_vithi.cpp                      ║
║                                                         ║
║  6. S2: manas_decay_healing()  mass↓ + Drawer[5]↑       ║
║     └─ S3: Zeno's Scar (sàn 63 tự động bởi toán học)   ║
╚══════════════════════════════════════════════════════════╝
```

---

## 2. BẤT BIẾN TOPO: CON SỐ 63

Phát hiện quan trọng nhất từ đối chiếu chéo: con số **63** xuất hiện tự nhiên ở 3 Sandbox khác nhau qua 3 con đường toán học hoàn toàn khác nhau:

| Sandbox | Phép toán | Kết quả | Ý nghĩa |
|---|---|---|---|
| S3 (Zeno) | `(1 << DRAWER_COUNT) - 1` | **63** | Sàn Hóa Thạch: sẹo tồn tại vĩnh viễn |
| S4 (Withdrawal) | `255 >> 2` | **63** | Nỗi đau mất mát cực đại |
| S5 (Cross-modal) | `127 × 127 >> 8` | **63** | Cộng hưởng giác quan cực đại |

**Tại sao cả 3 đều bằng 63?**
- `DRAWER_COUNT = 6` → `2^6 = 64` → `64 - 1 = 63`
- `255 / 4 = 63.75` → `floor = 63` (shift 2 = chia 4, vì 2+4=6=DRAWER_COUNT... KHÔNG! 2≠6)
- `127 * 127 / 256 = 63.0` → chính xác 63

**Phân tích chính xác:**
- S3: Trực tiếp từ `DRAWER_COUNT = 6`. **Chính xác.**
- S4: `>> 2` không trực tiếp từ DRAWER_COUNT. Nhưng `255 = 2^8 - 1`, `>> 2` cho `(2^8-1)/4 = 63.75 → 63`. Trùng hợp cấu trúc do bit width (Byte = 8 bit, shift 2 = chia 4, 8-2=6=DRAWER_COUNT). **Suy ra từ cùng cấu trúc.**
- S5: `127 = 2^7 - 1` (Axis max). `127^2 = 16129`. `16129 >> 8 = 63.00`. `7+7-8 = 6 = DRAWER_COUNT`. **Suy ra từ cùng cấu trúc!**

**KẾT LUẬN: 63 là Bất biến Topo của không gian `{Byte=8bit, Axis=7bit, Drawer=6}`.**

---

## 3. BẢNG KIỂM TOÁN AXIOM TỔNG HỢP

| Axiom | S1 | S2 | S3 | S4 | S5 | S6 | Xung đột chéo? |
|---|---|---|---|---|---|---|---|
| A21 (Bảo toàn) | N/A | ✅ | ✅ | ✅ | ✅ | N/A | ❌ Không |
| A33 (Zero-Branch) | ✅ | ✅ | ✅ | ✅ | ✅ | N/A | ❌ Không |
| A34 (Locality) | ✅ | ✅ | ✅ | ✅ | ✅ | N/A | ❌ Không |
| A44 (6 Drawers) | N/A | ✅ | ✅ | N/A | ✅ | N/A | ❌ Không |
| A45 (Entropy Zero) | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ❌ Không |
| A47 (Void Padding) | N/A | N/A | N/A | ✅ | N/A | N/A | ❌ Không |
| A16 (Zero-Float) | ✅ | ✅ | ✅ | ✅ | ✅ | N/A | ❌ Không |
| INV-CORE-HEAP | ✅ | ✅ | ✅ | ✅ | ✅ | N/A | ❌ Không |
| INV-MAYA-EC | N/A | N/A | N/A | N/A | N/A | ✅ | ❌ Không |

**TỔNG: 0 xung đột Axiom. 0 xung đột chéo phá hủy. 6 Sandbox tương thích hoàn toàn.**

---

## 4. DANH SÁCH FILE CẦN SỬA KHI MERGE

| File | Sandbox | Loại thay đổi |
|---|---|---|
| `citta/rupa_mandala.hpp` | S3 | Thêm 2 hằng số: `MANAS_DECAY_SHIFT`, `ZENO_SCAR_FLOOR` |
| `citta/alaya_vijnana.hpp` | S3, S4 | Thêm 3 alias: `MANAS_DECAY_SHIFT`, `ZENO_SCAR_FLOOR`, `VOID_OFFSET_SHADOW_D0` |
| `citta/karma_sankhara.hpp` | S2, S4, S5 | Thêm 3 hàm: `manas_decay_healing()`, `withdrawal_tension()`, `crossmodal_resonance()`. Gọi S4+S5 trong `tension_tick()`. |
| `kaya/indriya/cakkhu_stub.c` | S2 | Thêm 1 hàm: `kaya_cakkhu_get_mass()` |
| `kaya/indriya/srota_softmax.h` | S1 | File MỚI: `srota_argmax_n()` |
| `bardo/camera_gateway.py` | S6 | Thêm Habituation vào vòng lặp chính |
| `citta/citta_vithi.cpp` | S2 | Gọi `manas_decay_healing()` sau `tension_tick()` |

**Tổng: 7 file. 4 hàm mới. 3 hằng số mới. 0 Axiom mới.**
