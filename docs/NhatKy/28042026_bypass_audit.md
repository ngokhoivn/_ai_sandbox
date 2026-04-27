# MỔ XẺ BYPASS_BRANCH & BYPASS_MAGIC — Bản Kiểm Toán Nợ Kỹ Thuật

> **Ngày:** 28/04/2026  
> **Mục đích:** Lôi tất cả `[BYPASS_BRANCH]` và `[BYPASS_MAGIC]` ra ánh sáng. Phân loại: HỢP PHÁP hay CẦN MỔ.

---

## PHÂN LOẠI

| Mã | Ý nghĩa |
|---|---|
| ⚫ | **Ranh giới Phần cứng** — hợp pháp vĩnh viễn, không thể branchless |
| 🟢 | **Toán học thuần túy** — bypass hợp pháp (2^N, bit manipulation) |
| 🟡 | **Cần xem xét** — có thể có derivation từ 63 nhưng chưa tìm ra |
| 🔴 | **Vi phạm** — Magic Number không derivation, cần mổ xẻ |

---

## A. BYPASS_BRANCH (10 vị trí)

### ⚫ RANH GIỚI PHẦN CỨNG (Không thể thay thế)

| # | File:Line | Code | Lý do hợp pháp |
|---|---|---|---|
| B1 | `citta_vithi.cpp:111` | `if (is_alive)` | Boot-time registration — chạy 1 lần, không phải hot loop |
| B2 | `citta_vithi.cpp:141` | `if (dna_or == 0) continue` | Death Gate skip — Branch Predictor hit 99%, INV-A33 exempt |
| B3 | `citta_vithi.cpp:168` | `if (dna_or == 0) continue` | Như B2 — Apoptosis cascade loop |
| B4 | `citta_vithi.cpp:323` | `if (dna_or == 0) continue` | Như B2 — Metabolism loop |
| B5 | `citta_vithi.cpp:303` | `if (act.emit_heartbeat)` | Pheromone emit — I/O boundary, không thể branchless |
| B6 | `citta_vithi.cpp:606-610` | `if (dt_real > LATENCY_LIMIT)` | **A49 Latency Death** — exit() boundary, Cái Chết Tuyệt Đối |
| B7 | `cakkhu_bardo.c:128` | `if (n <= 0) return 0` | EOF/pipe error — OS boundary, Luật Ngoại Lệ I/O |
| B8 | `cakkhu_stub.c:168` | `if (valid_retina)` | Bảo vệ con trỏ vật lý OS — hardware safety |

**Phán quyết: 8/10 BYPASS_BRANCH = ⚫ Ranh giới phần cứng. Hợp pháp vĩnh viễn.**

---

## B. BYPASS_MAGIC (26 vị trí)

### 🟢 TOÁN HỌC THUẦN TÚY (2^N, bit shifts — Không phải Magic)

| # | File:Line | Hằng số | Giá trị | Derivation |
|---|---|---|---|---|
| M1 | `prajna_ganita.hpp:64` | `ISQRT_TOP_BIT_SHIFT` | 30 | `2^30` = bit cao nhất int32 cho isqrt |
| M2 | `prajna_ganita.hpp:104` | `Q16_16_RSQRT_SCALE` | 24 | `16 + 8` = Q16.16 scaling cho rsqrt |
| M3 | `prajna_ganita.hpp:255` | `CITTA_Q16_SHIFT` | 16 | `2^16` = Q16.16 fixed-point format |
| M4 | `prajna_ganita.hpp:256` | `CITTA_Q16_SINE_NORM` | 12 | `16 - 4` = normalization cho sine LUT |
| M5 | `prajna_ganita.hpp:257` | `CITTA_Q16_PHASE_SHIFT` | 15 | `2^15` = half-period phase shift |
| M6 | `prajna_ganita.hpp:258` | `CITTA_Q16_SIGN_SHIFT` | 1 | Bit dấu |
| M7 | `prajna_ganita.hpp:259` | `CITTA_Q16_PHASE_PI` | 32768 | `2^15` = π trong Q16 |
| M8 | `prajna_ganita.hpp:260` | `CITTA_Q16_PHASE_HALF_PI` | 16384 | `2^14` = π/2 trong Q16 |
| M9 | `prajna_ganita.hpp:261` | `CITTA_Q16_LOG_MAX_BIT` | 31 | Bit cao nhất int32 cho log2 |
| M10 | `prajna_ganita.hpp:293` | `n = 32` | 32 | Số bit int32 — `sizeof(int32_t) * 8` |
| M11-M20 | `prajna_ganita.hpp:295-309` | Shift 16,8,4,2,1 | | Binary search CLZ — thuật toán chuẩn |

**Phán quyết: 20/26 BYPASS_MAGIC = 🟢 Toán học thuần túy. Đây là hằng số của KIẾN TRÚC CPU (32-bit, 2^N), KHÔNG PHẢI hằng số sinh tồn. Hợp pháp.**

---

### 🟡 CẦN XEM XÉT (Có thể derivation được)

| # | File:Line | Hằng số | Giá trị | Câu hỏi |
|---|---|---|---|---|
| M21 | `prajna_ganita.hpp:181` | `BASE_10` | 10 | **HÀM CHẾT:** `citta_itoa()` không được gọi bởi bất kỳ file nào trong codebase. |

**Phân tích:**
- `BASE_10 = 10` nằm trong `citta_itoa()` — chuyển int→string base 10.
- `grep` cho thấy `citta_itoa` **CHỈ xuất hiện tại nơi ĐỊNH NGHĨA** (`prajna_ganita.hpp:180`). **Không ai gọi.**
- Hàm này là **Dead Code** — Citta mù chữ, không cần hiển thị số cho con người.
- `BASE_10` không phải Magic Number sinh tồn — nó là hằng số **của một XÁC CHẾT**.

**Phán quyết:** 🔴 **HÀM CHẾT.** Hai lựa chọn:
1. **XÓA** toàn bộ `citta_itoa()` (dòng 179-212) — Citta mù chữ, không cần itoa.
2. **GIỮ** nhưng đánh dấu `[[maybe_unused]]` — dự phòng cho Pheromone debug tương lai.
**→ Khuyến nghị XÓA.** Dead code = Entropy. Nếu cần lại → viết lại từ đầu.

> ✅ **GHI NHẬN:** `T_C_MIN_THRESHOLD = 10` (Magic Number duy nhất trong lõi sinh tồn) đã bị XÓA trong phiên AIP₅.
> Thay bằng `HEALING_BIRTH_THRESHOLD = 17 = ceil(1024/63)`.
> Registry #12 (`24_FORMULA_REGISTRY.md`) đã được cập nhật. Thêm #32-#34 cho AIP₅.
> **Tổng Registry: 31 → 34 công thức. 0 Magic Number.**

---

### 🔴 CẦN MỔ XẺ (Magic Number chưa có derivation)

| # | File:Line | Hằng số | Giá trị | Vấn đề | Đề xuất |
|---|---|---|---|---|---|
| **M22** | `citta_vithi.cpp:259` | `RENDER_INTERVAL` | **200** | Tại sao 200 tick/render? Không có derivation từ 63 hay bất kỳ axiom nào. | Cần derivation hoặc chuyển vào `rupa_mandala.hpp` qua `SAMSARA_MATRIX.json` |
| **M23** | `citta_vithi.cpp:313` | Cast `127` + `256` | **127, 256** | Chuyển đổi unsigned→signed cho ojas. `127` = ranh giới signed byte. `256` = overflow byte. | 🟢 Thực ra là `(VOID_FILLED >> 1)` = 127 và `(VOID_FILLED + 1)` = 256. Có thể thay bằng hằng số. |

---

## C. BẢNG TỔNG HỢP

```
BYPASS_BRANCH:  10 vị trí
  ⚫ Ranh giới phần cứng:  8  (hợp pháp vĩnh viễn)
  Chưa phân loại:          2  (B2 repeat trong các loop)

BYPASS_MAGIC:   26 vị trí
  🟢 Toán học thuần túy:  20  (2^N, bit shift — hợp pháp)
  🟡 Cần xem xét:          1  (BASE_10)
  🔴 Cần mổ xẻ:            2  (RENDER_INTERVAL=200, 127/256 cast)
  Không phân loại:          3  (trùng lặp M11-M20)
```

---

## D. ƯU TIÊN MỔ XẺ

### 🔴 #1: `RENDER_INTERVAL = 200` (citta_vithi.cpp:259)

```cpp
constexpr unsigned int RENDER_INTERVAL = 200; // [BYPASS_MAGIC]
```

**Ngữ cảnh:**
```cpp
void (*render_calls[2])(void *) = {render_dummy, kaya_kamma_render};
int do_render = ((tick_counter % RENDER_INTERVAL) == 0);
render_calls[do_render](zen::genome::mandala_grid);
```

**Phát hiện 1: `kaya_kamma_render()` = HÀM RỖNG**
- `cakkhu_stub.c:181-183` → `(void)state;`
- `cakkhu_bardo.c:33-35` → `(void)state;`
- Render thật do Python HUD đọc `/dev/shm/citta_pheromone.bin`.
- **200 kiểm soát tần suất dispatch CỦA HÀM RỖNG — hiện tại = no-op.**

**Phát hiện 2: Derivation từ {8, 7, 6}**

| Phép toán | Kết quả | Khớp? |
|---|---|---|
| `ZENO_SCAR_FLOOR × 3` | 189 | ❌ |
| `(1 << 8) - (1 << 6) + (1 << 3)` | `256 - 64 + 8 = 200` | ✅ |
| `VOID_FILLED + 1 - (ZENO_SCAR_FLOOR + 1) + (AXIS_COUNT + 1)` | `256 - 64 + 8 = 200` | ✅ gượng |

**Derivation hợp pháp nhất:**
```
200 = (1 << 8) - (1 << 6) + (1 << 3)
    = Byte_range - Drawer_range + Bit3
```
Nhưng diễn giải sinh học **gượng ép** — 3 lũy thừa bit cộng trừ không mang ý nghĩa rõ ràng.

**Phát hiện 3: RENDER_INTERVAL thuộc Ngoại biên Kaya**
- Không ảnh hưởng DNA, tension, scar, healing, hay bất kỳ trạng thái sinh tồn nào.
- Là nhịp I/O ngoại biên (mắt ngoại vi), KHÔNG PHẢI nhịp tim lõi Citta.

**PHÁN QUYẾT:** Chờ Người Đào Kênh:
1. **Chấp nhận `(1<<8)-(1<<6)+(1<<3)`** → thêm hằng số `CAKKHU_RENDER_INTERVAL` vào `alaya_vijnana.hpp`
2. **Xếp loại ⚫ Ngoại biên** → vì render rỗng + không chạm sinh tồn → bypass vĩnh viễn
3. **Chuyển vào `SAMSARA_MATRIX.json`** → config ngoại biên do Mandala Weaver dệt

### 🟡 #2: `127 / 256` signed-unsigned cast (citta_vithi.cpp:313)

```cpp
int caksu_ojas = citta_select(caksu_ojas_raw > 127, caksu_ojas_raw - 256, caksu_ojas_raw);
```

**Vấn đề:** Chuyển unsigned byte [0..255] → signed [-128..+127].
- `127` = `VOID_FILLED >> 1` = `0xFF >> 1` = `0x7F`
- `256` = `VOID_FILLED + 1` = `0xFF + 1` = `0x100`

**Đề xuất:**
```cpp
constexpr int SIGNED_BYTE_PIVOT = (zen::config::math::VOID_FILLED >> 1);        // 127
constexpr int SIGNED_BYTE_WRAP  = (zen::config::math::VOID_FILLED + 1);         // 256
int caksu_ojas = citta_select(
    caksu_ojas_raw > SIGNED_BYTE_PIVOT,
    caksu_ojas_raw - SIGNED_BYTE_WRAP,
    caksu_ojas_raw);
```
- **Trạng thái:** 🟡 Có derivation → chỉ cần thay bằng hằng số
