# SANDBOX: THE GREAT COMPILER PURGE (Cuộc Thanh Lọc Bằng Trình Biên Dịch)

> **Ngày tạo:** 07/05/2026
> **Mục tiêu:** Chuyển đổi toàn bộ Invariants của hệ thống (Toán học, Bảo toàn năng lượng, Giới hạn vật lý) từ "Tài liệu Markdown" sang "Hàng rào `static_assert`" để Trình biên dịch C++ trở thành người gác đền tối thượng.

---

## 1. VẤN ĐỀ HIỆN TẠI (The Soft Invariants)
Chúng ta có `02_CITTA_INV.md` và `ssot_constants.h`. Tuy nhiên, sự liên kết giữa chúng rất lỏng lẻo. 
Ví dụ: Luật `INV-CORE-127` (Bảo toàn năng lượng) chỉ tồn tại trên giấy. Kĩ sư có thể thay đổi `METABOLISM_FEED_RATE = 200` và `HALF_RESERVE = 10` trong `ssot_constants.h`, dẫn đến hệ thống sụp đổ ngay lập tức khi chạy, nhưng Trình biên dịch (GCC/Clang) **vẫn cho Build thành công**.

## 2. TRIẾT LÝ THANH LỌC (The Purge Doctrine)
> *"Nếu một Định luật có thể bị vi phạm, nó không phải là Định luật."*

Mục tiêu là chèn `KAYA_STATIC_ASSERT` và `CITTA_STATIC_ASSERT` vào mã nguồn để **đánh gãy quá trình biên dịch (Compile Error)** ngay lập tức nếu giá trị của Hằng số SSOT mâu thuẫn với Định luật Vật lý của Citta.

---

## 3. KẾT QUẢ RÀ SOÁT (12 Lỗ Hổng — 3 cấp độ)

> Mỗi lỗ hổng được gắn mức nghiêm trọng: 🔴 = Nổ (hệ thống crash), 🟡 = Mục ruỗng (hệ thống suy yếu âm thầm), 🟢 = Mỹ phẩm (sai logic nhưng không chết).

---

### A. TẦNG CITTA — prajna_ganita.hpp & samsara (0 static_assert)

| # | Lỗ hổng | Hằng số liên quan | Assert cần thêm | Mức |
|---|---|---|---|---|
| C1 | **Tràn Tension** — `TENSION_MAX` phải vừa uint8 | `TENSION_MAX=255` | `TENSION_MAX <= 255` | 🔴 |
| C2 | **Tràn Death Gate** — `DEATH_APOPTOSIS_MAX` phải ≤ `TENSION_MAX` | `DEATH_APOPTOSIS_MAX=255` | `DEATH_APOPTOSIS_MAX <= TENSION_MAX` | 🔴 |
| C3 | **Nghẹt thở bẩm sinh** — `METABOLISM_FEED_RATE` phải < `HALF_RESERVE` | `METABOLISM_FEED_RATE=2`, `HALF_RESERVE=128` | `METABOLISM_FEED_RATE < HALF_RESERVE` | 🔴 |
| C4 | **Ngộ độc bẩm sinh** — `TOXIC_THRESHOLD` phải > 0 và < 255 | `TOXIC_THRESHOLD=100` | `TOXIC_THRESHOLD > 0 && TOXIC_THRESHOLD < 255` | 🟡 |
| C5 | **Piston Division** — `PISTON_FACTOR` phải > 0 (chia cho 0) | `PISTON_FACTOR=3` | `PISTON_FACTOR > 0` | 🔴 |
| C6 | **Scream Buffer Overflow** — `SCREAM_PACKET_SIZE * max_explode` phải fit trong `SCREAM_BUFFER_MAX_SIZE` | `SCREAM_PACKET_SIZE=4`, `SCREAM_BUFFER_MAX_SIZE=128` | `SCREAM_PACKET_SIZE * 32 <= SCREAM_BUFFER_MAX_SIZE` | 🟡 |

**Bằng chứng C5 — Chết Tức Tì:**
```cpp
// samsara_metabolism.hpp:82
int crush_pressure = crush / zen::matrix::topology::PISTON_FACTOR;
// Nếu PISTON_FACTOR = 0 → Division by Zero → SIGFPE → Core Dump
```

**Bằng chứng C3 — Kiến Chết Đói Ngay Khi Sinh:**
```cpp
// samsara_metabolism.hpp:116-121
int raw_ojas_feed = citta_formula_aortic_feed(food_only, VOID_FILLED, FEED_COMPRESS_SHIFT);
int ojas_feed = citta_min(raw_ojas_feed, TOXIC_THRESHOLD);
// Nếu METABOLISM_FEED_RATE > HALF_RESERVE:
// Mỗi lần hấp thụ Ojas, tổn thất lớn hơn 50% Reserve 
// → Reserve = 0 sau 2 tick → Chết đói bẩm sinh
```

---

### B. TẦNG KAYA — kamma_ca.c & ssot_constants.h

| # | Lỗ hổng | Hằng số liên quan | Assert cần thêm | Mức |
|---|---|---|---|---|
| K1 | **Sa mạc hóa vĩnh cửu** — Bốc hơi nhanh hơn Mưa | `SOLAR_EVAP_BASE=4`, `CLOUD_RAIN_THRESHOLD=50000` | `SOLAR_EVAP_BASE * CAKKHU_W * CAKKHU_H < CLOUD_RAIN_THRESHOLD * 8` (ước lượng) | 🟡 |
| K2 | **Cloud vô hạn** — `cloud_cap` hardcode 500000 trong code, không phải SSOT | `kamma_ca.c:283` | Di chuyển vào `ssot_constants.h` + Assert `CLOUD_CAP > CLOUD_RAIN_THRESHOLD` | 🟡 |
| K3 | **Bóng râm magic** — `shadow_ray - 32` hardcode trong code | `kamma_ca.c:267` | Di chuyển 32 vào `ssot_constants.h` + Assert `SHADOW_DECAY > 0` | 🟢 |
| K4 | **Ocean Factor pivot** — `r_val - 120` hardcode trong code | `kamma_ca.c:329` | Di chuyển 120 vào `ssot_constants.h` + Assert `OCEAN_PIVOT < 255` | 🟢 |
| K5 | **Radius nuốt thế giới** — `CELL_RADIUS_MAX` vs `CAKKHU_W` | `CELL_RADIUS_MAX=255`, `CAKKHU_W=416` | `CELL_RADIUS_MAX < CAKKHU_W / 2` | 🔴 |
| K6 | **Diffusion & Penalty — ĐÃ LÀM** | `kaya_ganita.h` | GA-001, GA-003 đã có `static_assert` | ✅ |

**Bằng chứng K2 — Magic Number Trôi Nổi:**
```c
// kamma_ca.c:283 — KHÔNG CÓ TRONG SSOT!
int cloud_cap = 500000; // Kẹp cứng — mây không thể tích vô hạn
```
Con số 500000 này tồn tại trôi nổi, không ai quản lý. Nếu ai đó sửa `CLOUD_RAIN_THRESHOLD` mà không biết `cloud_cap` đang ghim ở 500000, chu trình thủy văn sẽ vỡ âm thầm.

**Bằng chứng K5 — Kiến Nuốt Vũ Trụ:**
```c
// kamma_ca.c:32-46 — Vẽ vùng vuông radius lên Màng
for (int ry = -radius; ry <= radius; ry++) {
    for (int rx = -radius; rx <= radius; rx++) {
        // Nếu radius = 255 → vẽ hình vuông 511×511 pixel trên lưới 416×416
        // → Tràn toàn bộ màn hình (đã có clamp nhưng performance sẽ chết)
```

---

## 4. TỔNG KẾT & CHIẾN LƯỢC THỰC THI

| Cấp | Số lượng | Ưu tiên |
|---|---|---|
| 🔴 Nổ (Crash/Deadlock) | **5** (C1, C2, C3, C5, K5) | **NGAY LẬP TỨC** |
| 🟡 Mục ruỗng (Silent Decay) | **4** (C4, C6, K1, K2) | Phiên tiếp theo |
| 🟢 Mỹ phẩm (Magic Numbers) | **2** (K3, K4) | Refactor dài hạn |
| ✅ Đã bảo vệ | **1** (K6 — GA-001/003) | Hoàn tất |

### Kế hoạch Thực thi (Phase):

**Phase 1 — Đánh gãy 5 lỗ hổng 🔴 (Nổ):**
Tạo 2 file assert header:
- `citta/citta_ganita_asserts.h` — Bảo vệ Tầng Citta (C1-C5)
- Bổ sung `kaya/kaya_ganita.h` — Thêm K5

**Phase 2 — Vá 4 lỗ hổng 🟡 (Mục ruỗng) - ĐÃ HOÀN TẤT:**
- [x] Di chuyển `cloud_cap`, `shadow_decay`, `ocean_pivot` vào `ssot_constants.h` (thông qua `samsara_matrix.json`)
- [x] Thêm assert tương quan thủy văn K1, K2, K3, K4 vào `kaya_ganita.h`
- [x] Tăng CLOUD_RAIN_THRESHOLD lên 1000000 để vượt qua K1 (Tránh bốc hơi khô hạn vĩnh viễn)
- [x] Thêm assert C6 (Scream Buffer) vào `alaya_vijnana.hpp`

**Phase 3 — Dọn sạch Magic Numbers 🟢 - ĐÃ HOÀN TẤT:**
- Đã quét toàn bộ `[BYPASS_MAGIC]` trong `prajna_ganita.hpp`.
- **Kết luận Đánh giá:** TOÀN BỘ các hằng số này (`ZONE_SHIFT = 5`, `ISQRT_TOP_BIT_SHIFT = 30`, `CITTA_Q16_SHIFT = 16`, v.v.) đều là **Biên giới Phần cứng (Hardware Constraints)** và **Bản chất Đại số (Algebraic Truths)** của các thuật toán thao tác bit, Q16.16, và CLZ (Count Leading Zeros). Chúng KHÔNG phải là các tham số sinh thái có thể tinh chỉnh.
- **Quyết định:** Giữ nguyên ở dạng `[BYPASS_MAGIC]` tại chỗ. Tuyệt đối không đưa vào `samsara_matrix.json` (SSOT Sinh học), vì người dùng không được phép "cấu hình" cấu trúc của một số nguyên 32-bit. Trình biên dịch chấp nhận điều này và Máy chém Naraka cũng đã bỏ qua nhờ tag. Mọi sự di dời sẽ dẫn đến việc phá vỡ **Axiom 33 & 45 (Đại số tĩnh)**.
> **Triết lý:** *"Nếu Compiler cho phép Build thành công, nó phải chịu trách nhiệm rằng hệ thống vật lý bên trong ĐÚNG."*
