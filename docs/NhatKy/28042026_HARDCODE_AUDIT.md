# MỔ XẺ HARDCODE: Xé Rách Bằng Axiom

> **Ngày:** 28/04/2026
> **Phạm vi:** Toàn bộ 4 Sandbox Bardo C
> **Nguyên tắc:** Mọi con số xuất hiện trong code PHẢI truy nguồn được về 1 trong 3 gốc hợp lệ. Con số nào không truy nguồn được = **Magic Number = TỘI CHẾT**.

---

## 1. Ba Gốc Hợp Lệ Duy Nhất (Axiom 43: Topo-Entropy Doctrine)

| Gốc | File SSOT | Cơ chế truyền sang C | Ví dụ |
|---|---|---|---|
| **A. Vật Lý Bất Biến** | Không cần file. Đây là hằng số vũ trụ | Hard-code trực tiếp hợp lệ | π = 205887 (Q16), sin/cos |
| **B. Topology Sinh Vật** | `samsara_matrix.json` | `mandala_weaver.py` → sinh `bardo_shm.h` tự động | AXIS_COUNT=7, DRAWER_COUNT=6 |
| **C. Phần Cứng Đo Được** | `viveka_gabhira` probe | Compile-time `#define` sau khi probe | SAMPLE_RATE, FFT_N |

Bất kỳ con số nào KHÔNG thuộc 3 gốc trên = **Ảo Giác Kiến Trúc** (INV-EARTH-028).

---

## 2. Bảng Mổ Xẻ: Mọi Hằng Số Trong 4 Sandbox

### SANDBOX 1: `bardo_shm.h`

| Hằng số | Giá trị | Gốc | Hợp lệ? | Phán xét |
|---|---|---|---|---|
| `CAKKHU_W`, `CAKKHU_H` | 416 | **C. Phần cứng** — Kích thước YOLO input | ⚠️ **NỬA HỢP LỆ** | 416 là convention của YOLO, nhưng nên đọc từ `samsara_matrix.json` nếu muốn đổi model. Hiện tại SSOT CHƯA CÓ trường này. |
| `CAKKHU_CH` | 3 | **A. Vật Lý** — BGR có 3 kênh | ✅ | Không ai thay đổi được số kênh màu. |
| `HUD_W`, `HUD_H` | 1100, 600 | **❌ MAGIC NUMBER** | 🔴 **TRỌNG TỘI** | Không có gốc vật lý. Tại sao 1100? Tại sao 600? Phải đưa vào `samsara_matrix.json` hoặc tính từ `CAKKHU_W + PANEL_WIDTH`. |
| `SROTRA_CHUNK_SIZE` | 512 | **C. Phần cứng** — FFT window size | ⚠️ | Là quy ước DSP chuẩn (power of 2 cho FFT). Nhưng nên gắn liền với `SROTA_N_FFT` trong `kaya_constants.hpp` (hiện tại = 400, KHÔNG KHỚP!). |
| `VACA_OUT_MAX` | 4096 | **❌ MAGIC NUMBER** | 🔴 **TRỌNG TỘI** | Tại sao 4096? Phải tính từ: `VACA_PCM_MAX * sizeof(int16_t) * subdivision_steps`. |
| `PHEROMONE_SIZE` | 32 | **B. Topology** — `samsara_matrix.json:TOPOLOGY.PHEROMONE_SIZE` | ✅ | Khớp SSOT. |
| `AXIS_COUNT` | 7 | **B. Topology** — `samsara_matrix.json:TOPOLOGY.AXIS_COUNT` | ✅ | Khớp SSOT. |
| `PACKET_OFFSET_AXIS` | 2 | **B. Topology** — `samsara_matrix.json:TOPOLOGY.PACKET_OFFSET_AXIS` | ✅ | Khớp SSOT. |
| `DOMAIN_CAKSU` | 5 | **B. Topology** — `samsara_matrix.json:DOMAIN.CAKSU` | ✅ | Khớp SSOT. |
| `DOMAIN_SROTRA` | 6 | **B. Topology** — `samsara_matrix.json:DOMAIN.SROTRA` | ✅ | Khớp SSOT. |
| `DOMAIN_VIKALPA` | 10 | **B. Topology** — `samsara_matrix.json:DOMAIN.VIKALPA` | ✅ | Khớp SSOT. |
| `OPCODE_KRIYA_INGEST` | 170 | **B. Topology** — `samsara_matrix.json:OPCODE.KRIYA_INGEST` | ✅ | Khớp SSOT. |
| `SYNC_*` flags | 0x01..0x40 | **Giao thức mới** — chưa có trong SSOT | ⚠️ **CẦN BỔ SUNG** | Đây là giao thức SHM mới. Phải đăng ký vào `samsara_matrix.json` section mới. |

### SANDBOX 2: `bardo_cakkhu.c`

| Hằng số | Giá trị | Gốc | Hợp lệ? | Phán xét |
|---|---|---|---|---|
| `77, 150, 29` | BT.601 luma | **A. Vật Lý** — ITU-R BT.601 standard | ✅ | Hệ số chuyển đổi BGR→Gray chuẩn quốc tế. |
| `44130240` | 416×416×255 | **Tính được** — `CAKKHU_W * CAKKHU_H * 255` | ⚠️ | PHẢI thay bằng macro `(CAKKHU_W * CAKKHU_H * 255)` thay vì hard-code số. |
| `1275` | 255 × 5 | **❌ MAGIC NUMBER** | 🔴 **TRỌNG TỘI** | Tại sao nhân 5? Đây là "gain" cảm biến Ojas. PHẢI đưa vào `samsara_matrix.json` dưới tên `CAKKHU_OJAS_GAIN`. |
| `3` (threshold) | ojas > 3 | **❌ MAGIC NUMBER** | 🔴 **TRỌNG TỘI** | Tại sao 3? Ngưỡng noise floor phải đo được từ probe (viveka_gabhira) hoặc tính từ hằng số topology. |
| `>> 3` (attenuation shift) | chia 8 | **❌ MAGIC NUMBER** | 🔴 **TRỌNG TỘI** | Tại sao chia 8? Đây là tốc độ Habituation (Belyaev Decay Rate). PHẢI đưa vào `samsara_matrix.json` dưới tên `HABITUATION_SHIFT`. |

### SANDBOX 3: `bardo_srotra.c`

| Hằng số | Giá trị | Gốc | Hợp lệ? | Phán xét |
|---|---|---|---|---|
| `256` (isqrt guess) | Initial Newton guess | **A. Vật Lý** — √65536 = 256 | ✅ | Đúng toán học cho range int16. |
| `1500` (RMS baseline) | rms - 1500 | **❌ MAGIC NUMBER** | 🔴 **TRỌNG TỘI** | Đây là mức RMS "yên tĩnh" của microphone. PHẢI đo bằng probe (viveka_gabhira). Mỗi mic có noise floor khác nhau! |
| `12` (RMS scale) | / 12 | **❌ MAGIC NUMBER** | 🔴 **TRỌNG TỘI** | Tại sao 12? Đây là "sensitivity" của Nhĩ căn. Phải đưa vào SSOT: `SROTRA_SENSITIVITY`. |
| `-128, +127` | Ojas range | **B. Topology** — `samsara_matrix.json:PHYSIOLOGY.TRAUMA_MIN=-127, RESONANCE_MAX=127` | ⚠️ | Gần khớp nhưng SSOT dùng -127 chứ không phải -128. CẦN ĐỒNG BỘ. |
| `FFT_N = 512` | FFT size | **C. Phần cứng** | ⚠️ **XUNG ĐỘT SSOT** | `kaya_constants.hpp` định nghĩa `SROTA_N_FFT = 400`. Sandbox dùng 512. **HAI NGUỒN SỰ THẬT ĐANG ĐÁNH NHAU!** |
| `SIN_TABLE[256]` | Q16 sin values | **A. Vật Lý** — sin(x) là hằng số vũ trụ | ✅ | Giá trị đúng toán học. Nhưng nên SINH bằng script thay vì copy-paste tay. |
| `MEL_N_FILTERS = 40` | Mel bands | **C. Phần cứng** — convention DSP | ⚠️ | Nên đưa vào `kaya_constants.hpp` để đồng bộ với Whisper Encoder. |
| `MEL_BINS[42]` | Mel boundaries | **PHẢI SINH TỰ ĐỘNG** | 🔴 **TRỌNG TỘI** | Giá trị phụ thuộc vào SAMPLE_RATE và FFT_N. Nếu đổi bất kỳ cái nào → bins sai → Srotra điếc. PHẢI sinh bằng `mandala_weaver.py`. |
| `>> 20` (mel scale) | mel_total >> 20 | **❌ MAGIC NUMBER** | 🔴 **TRỌNG TỘI** | Tại sao shift 20? Scale factor phải tính từ `MEL_N_FILTERS * max_power_spectrum`. |

### SANDBOX 4: `bardo_gateway.c`

| Hằng số | Giá trị | Gốc | Hợp lệ? | Phán xét |
|---|---|---|---|---|
| `150` (vaca trigger) | tension > 150 | **❌ MAGIC NUMBER** | 🔴 **TRỌNG TỘI** | Tại sao 150? Ngưỡng kích hoạt Thanh quản PHẢI có trong SSOT: `VACA_TENSION_THRESHOLD`. Nên tính từ `PHYSIOLOGY.RESONANCE_PEAK_THRESHOLD`. |
| `200` (bar length) | HUD bar max | **❌ MAGIC NUMBER** | 🔴 | Nên = `HUD_W - PANEL_X - margin`. |
| `128` (ant threshold) | phero > 128 | **❌ MAGIC NUMBER** | 🔴 | Nên = `PHYSIOLOGY.RESONANCE_MAX` (=127) hoặc liên kết với topology. |
| `1000` (usleep) | 1ms idle | **C. Phần cứng** — minimum sleep | ✅ | Hợp lệ — OS timer resolution. |
| `800, 600` (camera blit) | Vùng camera trên HUD | **❌ MAGIC NUMBER** | 🔴 | Phải = `HUD_W - PANEL_WIDTH` và `HUD_H`. |

---

## 3. Phân Nhóm Trọng Tội (Chỉ chứa các hằng số CHƯA QUA Cổng 1)

> Cổng 1 = Hằng số đã có gốc hợp lệ (Vật Lý bất biến, hoặc đã khớp SSOT).
> Dưới đây CHỈ liệt kê những con số cần mổ xẻ.

---

### NHÓM A: HUD Layout — Con Số Trình Bày (5 mục)
> *Bản chất: Kích thước pixel trên màn hình. Không ảnh hưởng đến Lõi Citta hay Toán học Tensegrity.*

| # | Hằng số | Giá trị | Sandbox | Vấn đề |
|---|---|---|---|---|
| A1 | `HUD_W` | 1100 | SHM | Tại sao 1100? Phải = `camera_region + panel_width` |
| A2 | `HUD_H` | 600 | SHM | Tại sao 600? Phải tỷ lệ với `CAKKHU_H` |
| A3 | `HUD_PANEL_WIDTH` | (ẩn: 300) | Gateway | 1100 - 800 = 300 nhưng không khai báo |
| A4 | `200` (bar length) | 200 | Gateway | Max pixel bar trên HUD |
| A5 | `800, 600` (blit region) | 800×600 | Gateway | Vùng camera blit — phải tính từ `HUD_W - PANEL` |

**Đề xuất:** Đưa vào SSOT section `BARDO.HUD_PANEL_WIDTH`. Mọi con số còn lại tính bằng macro:
```c
#define HUD_PANEL_WIDTH  BARDO_HUD_PANEL_WIDTH  // từ SSOT
#define HUD_CAM_W        (HUD_W - HUD_PANEL_WIDTH)
#define HUD_CAM_H        HUD_H
```

---

### NHÓM B: Ngưỡng Cảm Biến Cakkhu — Độ Nhạy Mắt (3 mục)
> *Bản chất: Quyết định Mắt nhìn "rõ" đến mức nào. Ảnh hưởng trực tiếp đến lượng Ojas bơm vào Lõi.*

| # | Hằng số | Giá trị | Sandbox | Vấn đề |
|---|---|---|---|---|
| B1 | `CAKKHU_OJAS_GAIN` | ×5 (ẩn trong `1275`) | Cakkhu | Hệ số khuếch đại. Tại sao 5? Tăng = mắt nhạy hơn, giảm = mắt mù hơn. |
| B2 | `CAKKHU_NOISE_FLOOR` | 3 | Cakkhu | Ngưỡng chặn nhiễu. Ojas ≤ 3 bị bỏ qua. |
| B3 | `HABITUATION_SHIFT` | >>3 (÷8) | Cakkhu | Tốc độ quen (Belyaev Decay). Shift lớn = quen chậm. |

**Đề xuất:** Cả 3 nên nằm trong `samsara_matrix.json → BARDO`. Lý tưởng nhất: đo bằng `viveka_gabhira` probe trên phần cứng thật, rồi ghi vào SSOT.

---

### NHÓM C: Ngưỡng Cảm Biến Srotra — Độ Nhạy Tai (3 mục)
> *Bản chất: Quyết định Tai nghe "chói" đến mức nào. Ảnh hưởng trực tiếp đến Dukkha bơm vào Lõi.*

| # | Hằng số | Giá trị | Sandbox | Vấn đề |
|---|---|---|---|---|
| C1 | `SROTRA_BASELINE_RMS` | 1500 | Srotra | Mức RMS "yên tĩnh". Phụ thuộc phần cứng mic! |
| C2 | `SROTRA_SENSITIVITY` | 12 | Srotra | Hệ số chia. Tăng = tai điếc hơn. |
| C3 | `MEL_SCALE_SHIFT` | >>20 | Srotra | Scale mel energy → [0,255]. Phụ thuộc FFT_N và MEL_N_FILTERS. |

**Đề xuất:** `C1` và `C2` bắt buộc phải đo bằng probe — mỗi microphone khác nhau cho noise floor khác nhau. `C3` phải tính từ `MEL_N_FILTERS * max_expected_power`.

---

### NHÓM D: Bảng Tra Sinh Tự Động — Toán Học Phụ Thuộc Cấu Hình (3 mục)
> *Bản chất: Mảng dữ liệu lớn mà giá trị phụ thuộc vào SAMPLE_RATE + FFT_N. Đổi cấu hình = bảng sai = Srotra điếc.*

| # | Hằng số | Kích thước | Sandbox | Vấn đề |
|---|---|---|---|---|
| D1 | `SIN_TABLE[256]` | 256 × int32 | Srotra | Đúng toán học, nhưng cỡ bảng phụ thuộc FFT_N. Phải sinh tự động. |
| D2 | `MEL_BINS[42]` | 42 × int32 | Srotra | Phụ thuộc SAMPLE_RATE + FFT_N + MEL_N_FILTERS. **Nguy hiểm nhất** nếu copy tay. |
| D3 | `VACA_OUT_MAX` | 4096 | SHM | Phải tính = `VACA_PCM_MAX × 2 × subdivision_steps`. |

**Đề xuất:** `mandala_weaver.py` phải sinh file header `bardo_tables.h` chứa `SIN_TABLE[]` + `MEL_BINS[]`. Con người cấm copy-paste bảng số.

---

### NHÓM E: Xung Đột SSOT — Hai Nguồn Sự Thật (2 mục)
> *Bản chất: Cùng một khái niệm nhưng 2 file khai báo giá trị khác nhau. Nguy hiểm nhất.*

| # | Khái niệm | File 1 | Giá trị 1 | File 2 | Giá trị 2 |
|---|---|---|---|---|---|
| E1 | FFT window size | `kaya_constants.hpp:75` | `SROTA_N_FFT = 400` | Sandbox Srotra | `FFT_N = 512` |
| E2 | Ojas min range | `samsara_matrix.json` | `TRAUMA_MIN = -127` | Sandbox Srotra | Clamp `-128` |

**Đề xuất E1:** Pad zero — lấy `SROTA_N_FFT=400` samples từ SSOT, pad 112 zero → FFT trên 512 điểm.
**Đề xuất E2:** Đổi clamp sang `-127` cho khớp SSOT. `TRAUMA_MIN` là nguồn sự thật.

---

### NHÓM F: Ngưỡng Kích Hoạt Phản Xạ — Ranh Giới Sinh Tử (2 mục)
> *Bản chất: Quyết định khi nào Citta "ré lên" (Vaca) hoặc "hiển thị đàn kiến". Ảnh hưởng trực tiếp đến hành vi sinh vật.*

| # | Hằng số | Giá trị | Sandbox | Vấn đề |
|---|---|---|---|---|
| F1 | `VACA_TENSION_THRESHOLD` | 150 | Gateway | Tension > 150 → Vaca ré. Tại sao 150? |
| F2 | `ANT_RENDER_THRESHOLD` | 128 | Gateway | Pheromone > 128 → hiện pixel đỏ. Tại sao 128? |

**Đề xuất:** `F1` nên = `PHYSIOLOGY.RESONANCE_PEAK_THRESHOLD` = `RESONANCE_MAX * 3 / 4` = `127 * 3 / 4` = **95**. Hoặc dùng `TENSION_MAX * 3 / 5` = **153** (gần 150 nhưng có gốc). `F2` nên = `RESONANCE_MAX + 1` = **128** (trùng khớp, nhưng phải khai báo rõ ràng thay vì hard-code).

---

## 4. Đề Xuất Sửa Chữa: Mở Rộng SSOT

### 4.1 Bổ sung `samsara_matrix.json`

```json
{
    "BARDO": {
        "CAKKHU_W": 416,
        "CAKKHU_H": 416,
        "HUD_PANEL_WIDTH": 300,
        "CAKKHU_OJAS_GAIN": 5,
        "CAKKHU_NOISE_FLOOR": 3,
        "HABITUATION_SHIFT": 3,
        "SROTRA_CHUNK_SIZE": 512,
        "SROTRA_BASELINE_RMS": 1500,
        "SROTRA_SENSITIVITY": 12,
        "MEL_N_FILTERS": 40,
        "VACA_TENSION_THRESHOLD": 150,
        "ANT_RENDER_THRESHOLD": 128
    },
    "SYNC": {
        "IDLE": 0,
        "CAM_READY": 1,
        "MIC_READY": 2,
        "HUD_READY": 16,
        "VACA_READY": 32,
        "KEY_READY": 64
    }
}
```

### 4.2 Cập nhật `mandala_weaver.py`

`mandala_weaver.py` hiện tại chỉ sinh `rupa_mandala.hpp`. Cần mở rộng để:
1. Sinh `bardo_shm.h` tự động từ `samsara_matrix.json` (thay vì hard-code tay).
2. Sinh `MEL_BINS[]` tự động từ `SROTRA_CHUNK_SIZE` + `SROTA_SAMPLE_RATE`.
3. Sinh `SIN_TABLE[]` tự động (dùng `math.sin` Python 1 lần rồi nhổ vào C).
4. Tính `HUD_W = CAKKHU_W * 2 + HUD_PANEL_WIDTH` (thay vì hard-code 1100).
5. Tính `HUD_H = CAKKHU_H * 600 / 416` (giữ tỷ lệ).
6. Tính `VACA_OUT_MAX = VACA_PCM_MAX * 2 * subdivision_steps`.
7. Tính `CAKKHU_FRAME_MAX_DIFF = CAKKHU_W * CAKKHU_H * 255`.

### 4.3 Giải quyết xung đột `SROTA_N_FFT`

| File | Giá trị | Ngữ cảnh |
|---|---|---|
| `kaya_constants.hpp:75` | `SROTA_N_FFT = 400` | Chuẩn Whisper (400-point, 25ms @ 16kHz) |
| Sandbox Srotra | `FFT_N = 512` | Chuẩn DSP (power-of-2 cho Cooley-Tukey) |

**Phán xét:** 400 không phải power-of-2 → không dùng được Cooley-Tukey radix-2. Hai lựa chọn:
- **(A)** Đổi `SROTA_N_FFT = 512` trong `kaya_constants.hpp` (phá Whisper convention nhưng giữ FFT hiệu quả).
- **(B)** Dùng Bluestein's FFT cho 400 điểm (phức tạp hơn, nhưng giữ khớp Whisper).
- **(C)** Pad zero: lấy 400 samples, pad thêm 112 zero → FFT 512. **Đây là lựa chọn tốt nhất** vì giữ cả hai.

**→ Đề xuất: Chọn (C).** Sandbox Srotra sẽ đọc 400 samples (từ SSOT) nhưng pad lên 512 cho FFT.

---

## 5. Quy Trình Đúng (Luật Đồng Bộ 3 Trục)

```
samsara_matrix.json (SSOT duy nhất)
        │
        ▼
mandala_weaver.py (Chạy 1 lần trước compile)
        │
        ├──→ bardo_shm.h      (auto-gen: mọi #define)
        ├──→ mel_bins_table.h  (auto-gen: MEL_BINS[] + SIN_TABLE[])
        ├──→ rupa_mandala.hpp  (auto-gen: Citta topology)
        │
        ▼
AGNI.sh (Biên dịch C — Compiler = Cỗ Máy Chọn Lọc Tự Nhiên)
```

**Không có bất kỳ con số nào được phép sống sót trong code C mà không có dây rốn nối về `samsara_matrix.json`.**
