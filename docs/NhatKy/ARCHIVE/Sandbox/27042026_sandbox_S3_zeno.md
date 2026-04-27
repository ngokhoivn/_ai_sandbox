# SANDBOX S3 — Zeno's Scar (Hóa Thạch Ký Ức)

> **Trạng thái:** RAW DIFF — CHƯA MERGE
> **Registry:** #28 (Tầng dưới — Xác nhận hằng số)
> **Tầng:** Citta Core
> **File đụng:** `citta/rupa_mandala.hpp` (hằng số mới), `citta/alaya_vijnana.hpp` (alias)

---

## 1. AXIOM GIẰNG XÉ

### A21 (Bảo toàn Lực Căng) vs A45 (Entropy Zero — Hội tụ về 0)

Đây là cuộc chiến trung tâm nhất trong toàn bộ kiến trúc Manas Decay:

- **A21 nói:** "Nỗi đau KHÔNG ĐƯỢC bốc hơi." Sẹo phải tồn tại vĩnh viễn.
- **A45 nói:** "Mọi thứ phải HỘI TỤ về 0." Sẹo phải giảm dần.

Hai Axiom này mâu thuẫn trực diện. Nếu sẹo hội tụ về 0 (A45), nó bốc hơi (vi phạm A21). Nếu sẹo tồn tại vĩnh viễn (A21), nó không hội tụ (vi phạm A45).

### LỜI GIẢI: Toán Học Số Nguyên (Integer Truncation) Tự Hòa Giải

Citta dùng số nguyên (Fixed-Point), không Float. Phép toán `mass >> SHIFT` khi `mass` đủ nhỏ sẽ cho kết quả bằng **0** do Integer Division Truncation:

```
SHIFT = DRAWER_COUNT = 6 (từ A44)

mass = 10000 → decay = 10000 >> 6 = 156 → mass giảm
mass = 1000  → decay = 1000 >> 6  = 15  → mass giảm
mass = 100   → decay = 100 >> 6   = 1   → mass giảm
mass = 63    → decay = 63 >> 6    = 0   → DỪNG! mass = 63 vĩnh viễn
mass = 1     → decay = 1 >> 6     = 0   → DỪNG! mass = 1 vĩnh viễn
```

**Kết quả:**
- **A45 được thỏa mãn:** Sẹo hội tụ NHANH CHÓNG từ bất kỳ giá trị nào xuống sàn `2^SHIFT - 1 = 63`.
- **A21 được thỏa mãn:** Sẹo KHÔNG BAO GIỜ bốc hơi hoàn toàn. Mức 63 tồn tại vĩnh viễn.
- **A33 không bị vi phạm:** Không cần `if (mass < 64) return;` — Toán học tự xử lý.

### A44 (6 Drawers) → MANAS_DECAY_SHIFT = DRAWER_COUNT

- **Vấn đề:** `SHIFT` trong `mass >> SHIFT` là bao nhiêu? Magic Number?
- **Giải pháp:** Lượng sẹo bốc hơi chảy vào Manas (`Drawer[5]`). Manas nằm trong không gian 6 Drawer (A44). Năng lượng bị pha loãng vào 6 chiều. Do đó `SHIFT = DRAWER_COUNT = 6`.
- **Bằng chứng tĩnh:** `rupa_mandala.hpp:37` → `DRAWER_COUNT = 6`. Hằng số này đã tồn tại. Không cần tạo Magic Number mới.

### Sàn Zeno = `2^DRAWER_COUNT - 1 = 63`

Đây không phải con số tùy ý. Đây là **hệ quả toán học tất yếu** của việc dùng DRAWER_COUNT làm Shift:
- `DRAWER_COUNT = 6` → `SHIFT = 6` → Sàn = `(1 << 6) - 1 = 63`
- Nếu DRAWER_COUNT = 5 thì Sàn = 31.
- Nếu DRAWER_COUNT = 7 thì Sàn = 127.

Con số 63 không phải magic — nó là **hình chiếu của cấu trúc topo 6 Căn lên miền số nguyên**.

---

## 2. RAW DIFF

### File: `citta/rupa_mandala.hpp` (thêm hằng số mới)

```diff
 namespace physiology {
     inline constexpr int RESONANCE_MAX = 127;
     inline constexpr int TRAUMA_MIN = -127;
     inline constexpr int TENSION_MAX = 255;
+    // [S3] Manas Decay: Hệ số phân rã = DRAWER_COUNT (A44).
+    // Sàn Zeno = (1 << DRAWER_COUNT) - 1 = 63.
+    // A21 (Bảo toàn): Sẹo không bốc hơi hoàn toàn.
+    // A45 (Hội tụ): Sẹo giảm nhanh về sàn 63.
+    // A33 (Zero-Branch): Integer Truncation tự xử lý, không cần if.
+    inline constexpr int MANAS_DECAY_SHIFT = topology::DRAWER_COUNT;
+    inline constexpr int ZENO_SCAR_FLOOR = (1 << MANAS_DECAY_SHIFT) - 1;
     inline constexpr int BASE_TENSION_QUANTA = 200 >> 2;
```

### File: `citta/alaya_vijnana.hpp` (thêm alias)

```diff
 inline constexpr int DRAWER_COUNT = zen::matrix::topology::DRAWER_COUNT;
+inline constexpr int MANAS_DECAY_SHIFT = zen::matrix::physiology::MANAS_DECAY_SHIFT;
+inline constexpr int ZENO_SCAR_FLOOR = zen::matrix::physiology::ZENO_SCAR_FLOOR;
 inline constexpr unsigned INVARIANT_PILLARS =
```

---

## 3. KIỂM CHỨNG AXIOM

| Axiom | Tuân thủ? | Bằng chứng |
|---|---|---|
| A21 (Bảo toàn) | ✅ | Sàn 63 ≠ 0. Sẹo tồn tại vĩnh viễn. |
| A45 (Hội tụ) | ✅ | mass >> 6 → hội tụ nhanh chóng về 63. |
| A33 (Zero-Branch) | ✅ | Không có `if`. Integer Truncation tự dừng. |
| A44 (6 Drawers) | ✅ | `SHIFT = DRAWER_COUNT`. Không magic number. |
| INV-CORE-HEAP | ✅ | Chỉ `constexpr`. Compile-time. |

## 4. GHI CHÚ CHO S7 (Integration)

- S2 (Healing) sẽ dùng `MANAS_DECAY_SHIFT` và `ZENO_SCAR_FLOOR` từ sandbox này.
- **Xung đột S3 × S2:** Khi `mass = 63` và `healing_force > 0`:
  - `decay_delta = (63 * healing_force) >> 10`
  - Nếu `healing_force < 17` → `63 * 16 = 1008 >> 10 = 0` → **DỪNG!** Sẹo bất tử.
  - Nếu `healing_force >= 17` → `63 * 17 = 1071 >> 10 = 1` → Sẹo bị xóa dần!
  - **Kết luận:** Chỉ Lực Chữa Lành đủ mạnh (≥ 17) mới xóa được Hóa Thạch. Ánh sáng le lói không đủ. Phải thật sự gắn kết.
