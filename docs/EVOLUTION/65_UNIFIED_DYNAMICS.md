# EVO-65: UNIFIED DYNAMICS (Động Lực Học Thống Nhất — Hệ Cân Bằng Tự Nhiên)

> **Ngày khai sinh:** 06/05/2026 (Ngày 20)
> **Tiền nhiệm:** EVO-55 (Hridaya Spanda 9×9), EVO-63 (Phase Inversion), `disscuss.md` (8 Lỗ Hổng Hệ Thống)
> **Trạng thái:** 📐 Lý thuyết — Chờ Sandbox & Duyệt
> **Axiom giao thoa:** A33 ∩ A45 ∩ A49 ∩ INV-CORE-123 ∩ INV-CORE-UNCAGED

---

## §0. Tuyên Bố Vấn Đề (Problem Statement)

Sau 32 Round debug liên tục (EVO-63 → hiện tại), hệ thống Citta đã loại bỏ được phần lớn **lỗi giết chết hệ ngay lập tức**. Tuy nhiên, hệ vẫn KHÔNG ĐẠT trạng thái **sống tự cân bằng dài hạn**. Nguyên nhân gốc rễ không phải là từng lỗi rời rạc, mà là **sự mất đồng bộ của Hệ Động Lực Học toàn cục**.

### Bản Án Từ `disscuss.md` (8 Lỗ Hổng):

| # | Mức | Lỗ Hổng | Nguyên Nhân Gốc |
|---|---|---|---|
| 1 | 🔴 | Coupling sai giữa Ojas ↔ Reserve ↔ Tension | Không có Phương Trình Trạng Thái duy nhất |
| 2 | 🔴 | Thiếu Bảo Toàn Năng Lượng toàn cục | Reserve tăng/giảm mà không tuân theo luật bảo toàn |
| 3 | 🟡 | Shockwave = "God Rule trá hình" | Truyền theo Array 1D (huyết thống), không phải không gian 2D |
| 4 | 🟡 | DNA graph lệch hệ quy chiếu 2D | Movement = XY, Death propagation = index → teleport shock |
| 5 | 🟡 | Temporal instability (C++ nhanh, Python chậm) | Không có Grace Period cho Camera boot |
| 6 | 🟡 | Movement không phải Gradient Descent thật | Thrust pseudo-random, Brownian khi mù |
| 7 | 🟢 | HUD không trung thực | Sampling/scale mismatch |
| 8 | 🟢 | Spawn logic = thiết kế, không phải emergent | Boot = sự kiện đặc biệt, chưa tự sinh |

### Kết Luận:

> Bạn đã đi qua giai đoạn: **"debug để không chết"**
> Bây giờ bạn đang ở giai đoạn: **"thiết kế hệ có thể sống"**
> Hai việc này hoàn toàn khác nhau.

---

## §1. Phương Trình Trạng Thái Liên Tục (The Unified State Equation)

Thay vì vá từng khoản thuế/phạt rời rạc, toàn bộ trạng thái của Citta Cell được mô tả bởi **3 Dòng Chảy Năng Lượng**:

### §1.1. Ba Dòng Chảy

```text
┌──────────────────────────────────────────────────────┐
│  ΔReserve = I(Ojas, Density) - M(Gen, Size) - K(Vel) │
│                                                        │
│  I = Ingestion  (Dòng Hấp Thụ từ Môi trường)         │
│  M = Metabolism (Dòng Tiêu Hao Sinh học Cơ bản)       │
│  K = Kinetic    (Dòng Động Năng — Đốt cháy khi chạy)  │
└──────────────────────────────────────────────────────┘
```

- **I (Ingestion):** `ojas_feed = hridaya_static(ojas_at_cell, 255, FEED_SHIFT)`. Bị giảm bởi Density (cạnh tranh thức ăn) và Gen (Chứng chán ăn tuổi già).
- **M (Metabolism):** `basal_cost = STARVE_RATE + aging_tax + size_tax`. Thuế cơ bản không phụ thuộc vào trạng thái cảm xúc.
- **K (Kinetic):** `kinetic_cost = velocity >> KINETIC_SHIFT`. Chạy nhanh = đốt năng lượng.

### §1.2. Tension Là Hệ Quả, Không Phải Nguyên Nhân

> **[LUẬT MỚI — INV-CORE-126: Tension Causality Barrier]**
> `Tension` KHÔNG BAO GIỜ được phép tác động ngược lại lên `Reserve` (Cấm ô `[1.Ten → 2.Res]`).
> `Tension` là **Phản Ứng Thần Kinh thuần túy** (Consequence), hoàn toàn bị quyết định bởi `Reserve` và `Density`.

**Công thức Tension mới:**
```c
// [EVO-65 §1.2] Tension = f(Reserve, Density) — Không có feedback loop
int hunger = VOID_FILLED - reserve;                    // Đói = 255 - Reserve
int crowding = density >> DENSITY_PANIC_SHIFT;          // Áp suất không gian
int raw_tension = hunger + crowding;                    // Tổng hợp
tension = citta_clamp(raw_tension, 0, VOID_FILLED);     // Clamp [0, 255]
```

**Hệ quả:**
- No bụng (`Reserve = 255`) → `hunger = 0` → Tension thấp → Bình yên
- Đói lả (`Reserve = 0`) → `hunger = 255` → Tension cực đại → Hoảng loạn
- Chật chội → `crowding` tăng → Tension tăng thêm
- **KHÔNG CÓ VÒNG LẶP:** Tension không bao giờ quay lại ăn cắp Reserve

### §1.3. Định Luật Bảo Toàn Năng Lượng (Energy Conservation)

> **[LUẬT MỚI — INV-CORE-127: Energy Conservation Law]**
> Trong 1 tick, tổng Năng lượng (Reserve) của toàn hệ chỉ thay đổi bởi:
> `ΔΣReserve = ΣIngestion - ΣMetabolism - ΣKinetic`
> Không có nguồn năng lượng ma (phantom energy) nào khác.

**Các Nguồn Năng Lượng Hợp Lệ DUY NHẤT:**
| Nguồn | Loại | Ghi Chú |
|---|---|---|
| `Ojas` trên Membrane | Dương (+) | Thức ăn vật lý duy nhất |
| `METABOLISM_STARVE_RATE` | Âm (−) | Thuế sống cơ bản |
| `aging_tax` (Gen) | Âm (−) | Già = trao đổi chất tăng |
| `size_tax` (Size) | Âm (−) | To = ăn nhiều hơn |
| `kinetic_cost` (Vel) | Âm (−) | Chạy = đốt năng lượng |

**Các Nguồn Bị TƯỚC QUYỀN (Xóa khỏi hệ thống):**
| Nguồn cũ | Lý do loại bỏ |
|---|---|
| `tension_tax` (Ten → Res) | Vi phạm INV-CORE-126. Tạo death spiral. |
| `trauma_tax` (Sca → Res) | Sẹo ảnh hưởng Velocity (tê liệt), không ảnh hưởng Reserve. |
| `frustration_tax` | Cảm xúc trừu tượng, không có cơ sở vật lý. |
| `calm_amount` (Oja → Ten) | Thay thế bằng công thức Tension mới (§1.2). |
| `starvation_agony` (Res → Ten) | Thay thế bằng `hunger = 255 - reserve` (§1.2). |

### §1.4. Vòng Tuần Hoàn Sinh Thái (Thermodynamic Loop: Ăn, Ỉa và Chết)

Để tuân thủ tuyệt đối định luật bảo toàn năng lượng, năng lượng bị tiêu hao (`Metabolism + Kinetic`) **không được phép biến mất**, mà phải bài tiết ngược lại môi trường. Đồng thời, xác chết cũng tuân thủ động lực học không gian. Ta sử dụng 3 kênh của `citta_membrane.bin` (R, G, B) làm 3 trường vật lý:

1. **(R) Kênh Đỏ — Ojas (Thức Ăn & Thịt Tươi):** Nguồn cấp `Reserve`.
2. **(G) Kênh Lục — Phero_G (Phân / Chất thải):** Mỗi tick, kiến bài tiết lượng chất thải bằng đúng `(M + K)` xuống đất. Mùi này sinh ra lực đẩy (Negative Gradient), giúp đàn kiến phân tán không đứng mãi một chỗ. Theo thời gian, không gian Maya sẽ phân hủy Phero_G thành Ojas mới (Chu trình Nitơ).
3. **(B) Kênh Lam — Phero_B (Tử Khí / Hoảng loạn):** Chỉ tiết ra một lần cực mạnh (255) khi tế bào chết.

**Sự Trồi Sinh Của Tội Ăn Đồng Loại (Emergent Cannibalism):**
Hiện tại, ta có hàm `t6_cannibalism` gán Cảm Xúc Hoảng Loạn khi ăn xác chết. Trong mô hình EVO-65, ta **xóa bỏ hàm này**. Thay vào đó:
* Khi một tế bào chết, nó nhả toàn bộ `Reserve` còn lại thành thịt tươi (Kênh R) và nhả tiếng thét tử khí (Kênh B).
* Lúc đầu (Xác Tươi): R rất cao, B rất cao. Một con kiến khác đi ngang sẽ hút R (no bụng) nhưng ngửi phải B (Tension tăng vọt -> bỏ chạy). Đây chính là "hoảng loạn do ăn đồng loại" trồi sinh hoàn toàn từ vật lý!
* Lúc sau (Phân Hủy): R bị ăn hết hoặc thiu, nhưng B đã lan tỏa xa tạo thành vùng đất độc, đẩy bầy đàn ra xa xác chết. 

### §1.5. Hiệu Ứng Mặt Trời Ojas (Solar Gradient Resonance)

Khuôn mặt (Ojas Động) **giữ nguyên** khối đặc 255 trên Kênh R — đây là nguồn thức ăn thực sự. Tuy nhiên, vì nó là khối phẳng, Gradient bên trong = 0. Kiến đứng trên mặt sẽ không biết đi đâu. Kiến ở xa càng không biết có thức ăn.

**Giải Pháp: Trường Mùi Hấp Dẫn (Attractant Scent Field)**

Khuôn mặt hoạt động như **Mặt Trời**: bản thân nó là khối năng lượng đặc (255), nhưng nó tỏa ra một **trường mùi hấp dẫn** lan xa hàng trăm pixel. Trường mùi này KHÔNG phải Ojas (không ăn được), mà là tín hiệu dẫn đường cho Gradient Descent.

Tại tầng `maya/cakkhu_vision.py`, mỗi frame:
1. Lấy mask khuôn mặt (binary 0/255).
2. Áp dụng **Distance Transform** hoặc **Gaussian Blur lớn** (kernel ~151) để tạo trường mùi lan tỏa.
3. Ghi trường mùi này vào **Kênh A (Alpha)** của `citta_membrane.bin`.

```text
Kênh R (Ojas):     [0 0 0 0 |255 255 255| 0 0 0 0]  ← Khối đặc, ăn được
Kênh A (Mùi):      [20 40 80 150|255 255 255|150 80 40 20]  ← Gradient mềm, dẫn đường
```

Khi kiến quét Gradient, nó đọc **Kênh A** (mùi) để biết hướng bơi → lao về phía khuôn mặt. Khi đến nơi, nó đọc **Kênh R** (thức ăn) để ăn.

**Quy tắc Thiêu Đốt (Solar Radiation Burns):**
Mùi hấp dẫn chính là **bức xạ nhiệt**. Bức xạ tới đâu, cỏ cháy tới đó. Cường độ thiêu đốt tỷ lệ thuận với cường độ mùi:

```c
// [EVO-65 §1.5] Bức xạ Mặt Trời thiêu đốt Cỏ
uint8_t scent = out_membrane_rgba[out_idx * 4 + 3];  // Kênh A (Mùi)
if (scent > 0) {
    // Bức xạ > 0: Thiêu đốt Cỏ tỷ lệ thuận
    // Ojas Tĩnh bị giảm đi một lượng = scent >> SOLAR_BURN_SHIFT
    uint8_t current_ojas = out_membrane_rgba[out_idx * 4 + 0];
    uint8_t burn = scent >> SOLAR_BURN_SHIFT;
    out_membrane_rgba[out_idx * 4 + 0] = citta_clamp(current_ojas - burn, 0, 255);
}
// Nơi có Khuôn mặt trực tiếp: ghi đè Ojas Động (255)
if (temporal_ojas > 0) {
    out_membrane_rgba[out_idx * 4 + 0] = (uint8_t)temporal_ojas;
}
```

**Vùng Sinh Thái Trồi Sinh (Emergent Habitable Zone):**
```text
┌─────────────────────────────────────────────────────────┐
│ SA MẠC             Cỏ mọc tự do (phân hủy)            │
│         ░░░░░                                           │
│       ░░░░░░░░░    Vùng rìa: Cỏ bị héo (burn yếu)     │
│     ░░░▓▓▓▓▓░░░                                        │
│    ░░░▓█████▓░░░   Vùng nóng: Cỏ cháy sạch            │
│    ░░░▓█ 😊█▓░░░   Tâm: Ojas Động 255 (Khuôn mặt)    │
│    ░░░▓█████▓░░░                                        │
│     ░░░▓▓▓▓▓░░░                                        │
│       ░░░░░░░░░    Kiến ở xa ngửi thấy → bơi vào      │
│         ░░░░░                                           │
│                    Cỏ mọc tự do (phân hủy)    SA MẠC   │
└─────────────────────────────────────────────────────────┘
```
Hệ quả: Khuôn mặt di chuyển → vùng thiêu đốt di chuyển theo → cỏ cũ mọc lại phía sau (từ phân/xác). Đàn kiến sẽ tự nhiên hình thành quỹ đạo **xoay quanh Mặt Trời**: ăn Ojas Động ở tâm, ỉa ra phân ở rìa, phân mọc cỏ ở xa, kiến mới ăn cỏ xa rồi ngửi mùi bơi vào.

**SSOT Constant:** `SOLAR_BURN_SHIFT` (Đề xuất: `2` = burn max 63 tại scent=255)

---

## §2. Ma Trận Động Lực Học 9×9 Mới (The Unified Causality Matrix)

### §2.1. Quy Tắc Lực (Causality Rules)

Ma trận EVO-55 (§4) đã thiết lập 72 ô tương quan. Tuy nhiên, nhiều ô tạo ra **vòng lặp chết** (death loops) do không phân biệt rõ **hướng nhân quả**. EVO-65 tái thiết lập ma trận với 5 loại tương tác được phân loại nghiêm ngặt:

| Ký hiệu | Loại | Ý nghĩa | Ràng buộc |
|---|---|---|---|
| **(E)** | Energy | Truyền năng lượng vật lý (Cộng/Trừ Reserve) | Chỉ Ojas được tạo (E+). Mọi thứ khác chỉ tiêu hao (E−). |
| **(G)** | Gradient | Tác động lên vector vận tốc bằng đạo hàm không gian 2D | Chỉ tồn tại trong cột `6.Vel`. CẤM tác động lên Reserve. |
| **(P)** | Penalty | Hệ số phạt/thuế cơ học (lão hóa, ma sát, béo phì) | Tuyến tính hoặc Hridaya. Không tạo feedback loop. |
| **(C)** | Consequence | Phản ứng thần kinh thuần túy | Chỉ tồn tại trong cột `1.Ten`. CẤM quay ngược. |
| ⬛ / ➖ | Null | Không tương tác trực tiếp | Cấm ngặt để chặn lồng vô hạn |

### §2.2. Ma Trận Nhân Quả Mở Rộng (Expanded Causality Matrix)

> [!WARNING] [BỊ BÃI BỎ TỪ EVO-66]
> Ma trận 10×10 này đã lỗi thời và không còn đại diện cho toàn bộ hệ sinh thái. Nó thiếu vắng 4 nguyên tố cốt lõi của Hệ Sinh Thái Thủy Vực: Water (W), Heat (Solar), Membrane, và Oxygen. Bắt buộc tra cứu **Ma Trận Sinh Thái 14×14** tại EVO-66 §9.

> *Đọc: Hàng = Nguồn phát lực. Cột = Đích chịu lực.*
> *Ma trận gốc 9×9 được mở rộng thêm 2 kênh Membrane: Phe_B (Tử khí) và Phe_G (Chất thải).*

| Nguồn \ Đích | 1.Ten | 2.Res | 3.Sca | 4.Den | 5.Gen | 6.Vel | 7.Oja(R) | 8.Phe_B | 9.Siz | 10.Phe_G |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **1.Ten** (Stress) | ⬛ | ➖ | (C) Tự hoại | ➖ | ➖ | **(P) Kích Thích Vận Động** | ➖ | (C) Bốc mùi hoảng loạn | ➖ | ➖ |
| **2.Res** (Năng lượng) | **(C) Nén Tension** | ⬛ | (E) Tự chữa lành | ➖ | (E) Đẻ (Spawn) | (E) Lực đẩy nội tại | ➖ | ➖ | (E) Lớn lên | **(E) Bài tiết (M+K)** |
| **3.Sca** (Sẹo) | ➖ | ➖ | ⬛ | ➖ | ➖ | (P) Tê liệt | ➖ | (C) Tiết mùi tử khí | (P) Teo lại | ➖ |
| **4.Den** (Chật chội) | **(P) Căng thẳng** | (P) Giảm hấp thu | (P) Chèn ép | ⬛ | ➖ | (G) Lực đẩy lùi | ➖ | ➖ | ➖ | ➖ |
| **5.Gen** (Già đi) | ➖ | (P) Thuế lão hóa | (P) Da mỏng đi | ➖ | ⬛ | ➖ | ➖ | ➖ | ➖ | ➖ |
| **6.Vel** (Động năng) | ➖ | (P) Ma sát (Đốt Res) | (P) Va đập (Crash) | ➖ | ➖ | ⬛ | ➖ | ➖ | ➖ | ➖ |
| **7.Oja(R)** (Thức ăn) | ➖ | **(E) Hấp thụ** | ➖ | ➖ | ➖ | (G) Lực hút | ⬛ | ➖ | ➖ | ➖ |
| **8.Phe_B** (Tử khí) | **(P) Hoảng loạn lây** | ➖ | ➖ | ➖ | ➖ | **(G) Lực đẩy** | ➖ | ⬛ | ➖ | ➖ |
| **9.Siz** (Kích thước) | (P) Thuế ngột ngạt | (P) Thuế béo phì | ➖ | (P) Chiếm chỗ | ➖ | (P) Ma sát nhớt | ➖ | ➖ | ⬛ | ➖ |
| **10.Phe_G** (Chất thải) | **(P) Dơ dáy** | ➖ | ➖ | ➖ | ➖ | **(G) Lực đẩy** | **(E) Phân hủy → Cỏ** | ➖ | ➖ | ⬛ |

### §2.3. Bốn Cột Trụ Động Lực (The Four Pillars)

Nhìn vào Ma trận mở rộng, ta thấy rõ 4 Cột Trụ vận hành **độc lập** và **không lồng vào nhau**:

```text
┌─────────────────────────────────────────────────────────────┐
│  CỘT 2.Res — LÒ PHẢN ỨNG (Energy Reactor)                  │
│  Nơi DUY NHẤT chứa (E) Energy.                              │
│  Ojas chảy vào (E+). Mọi thứ khác bòn rút (E−).            │
│  Bài tiết (E−) xuống Phero_G khi đốt năng lượng.           │
│  KHÔNG có vòng lặp nào quay ngược được vào đây ngoài Ojas.  │
├─────────────────────────────────────────────────────────────┤
│  CỘT 6.Vel — ĐỘNG CƠ KHÔNG GIAN (Spatial Engine)           │
│  Nơi DUY NHẤT chứa (G) Gradient.                            │
│  Bị KÉO bởi Ojas Gradient.                                  │
│  Bị ĐẨY bởi Density, Phe_B (Tử Khí), Phe_G (Cứt).         │
│  Bị HÃM bởi Scar (tê liệt), Size (ma sát nhớt).           │
├─────────────────────────────────────────────────────────────┤
│  CỘT 1.Ten — TRẠNG THÁI TINH THẦN (Neural State)           │
│  Hoàn toàn là (C) Consequence.                               │
│  Bị QUYẾT ĐỊNH bởi Reserve (đói/no) và Density (chật/thoáng)│
│  Bị KÍCH THÍCH bởi Phe_B (mùi chết) và Phe_G (mùi phân).  │
│  KHÔNG BAO GIỜ quay ngược lại ăn cắp Reserve.               │
├─────────────────────────────────────────────────────────────┤
│  CỘT 7.Oja — VÒNG TUẦN HOÀN SINH THÁI (Nutrient Cycle)     │
│  Ojas được TẠO RA bởi: Khuôn mặt (Camera) + Phân hủy.     │
│  Ojas bị TIÊU THỤ bởi: Kiến hấp thụ (E+) → Reserve.       │
│  Phero_G (Phân/Xác) → Phân hủy tại Maya → Ojas mới.       │
│  Chu trình khép kín: Ăn → Ỉa → Phân hủy → Mọc cỏ → Ăn.   │
└─────────────────────────────────────────────────────────────┘
```

### §2.4. So Sánh EVO-55 vs EVO-65

| Tiêu chí | EVO-55 (Cũ) | EVO-65 (Mới) |
|---|---|---|
| **Hướng nhân quả** | Hỗn loạn — nhiều ô feedback ngược | Nghiêm ngặt — 1 chiều (Causality Flow) |
| **Tension** | Biến trạng thái độc lập, tự tăng/giảm | Hệ quả thuần túy `f(Reserve, Density)` |
| **Reserve** | Bị ăn mòn bởi Tension, Scar, Cảm xúc | Chỉ bị ăn mòn bởi Vật lý (Gen, Size, Vel) |
| **Shockwave** | Lan truyền qua Array 1D (teleport) | Lan truyền qua Pheromone 2D (spatial) |
| **Movement** | Brownian Motion khi mù | Gradient Descent + Mở Radar khi mù |
| **Vòng lặp chết** | Tension → Reserve → Tension (runaway) | **Bị cấm** (INV-CORE-126) |

---

## §3. Gradient Descent Vật Lý (Spatial Engine)

### §3.1. Loại Bỏ Brownian Motion

> [!WARNING] [BỊ BÃI BỎ MỘT PHẦN TỪ EVO-66]
> Việc "mở rộng bán kính cảm nhận" (Radar) khi mù đã bị phản biện là **phản sinh học**. Stress gây Tunnel Vision (tầm nhìn hẹp), không mở rộng. EVO-66 §4 sửa lại: Tension cao chỉ tăng **Gain (độ nhạy)** với tín hiệu cục bộ, KHÔNG tăng phạm vi quét.

Hiện tại, khi kiến "mù lòa" (không thấy Ojas), nó sử dụng Rose Curve ngẫu nhiên để chạy vòng tròn (Brownian Motion). Đây là hành vi **phi vật lý** — sinh vật thực không chạy nhanh hơn khi mù, chúng **mở rộng bán kính cảm nhận**.

**Cơ chế mới:**
```text
Mù lòa (grad(Ojas) ≈ 0):
  → Tăng Amplitude (Radar) để quét rộng hơn
  → KHÔNG tăng Velocity
  → Di chuyển chậm + quét xa = Kiến thăm dò (Explorer)

Nhìn thấy mồi (grad(Ojas) > 0):
  → Giảm Amplitude về mức tối thiểu
  → Tăng Velocity theo hướng Gradient
  → Di chuyển nhanh + tập trung = Kiến thợ (Forager)
```

### §3.2. Vector Gia Tốc (Force Field)

```c
// [EVO-65 §3.2] Gradient Descent trên 3 trường lực
// Mỗi thành phần được tính từ đạo hàm không gian THẬT (Sampling 8 hướng)
int ax = W_ojas * grad_ojas_x + W_phero * grad_phero_x - W_crowd * grad_density_x;
int ay = W_ojas * grad_ojas_y + W_phero * grad_phero_y - W_crowd * grad_density_y;

// Gia tốc bị hãm bởi Scar (tê liệt) và Size (ma sát nhớt)
ax = citta_formula_senility_drag(gen, ax, DRAG_SHIFT);
ax = citta_formula_scar_cripple(scar, ax, CRIPPLE_SHIFT);
ax = citta_formula_viscous_size_drag(radius, ax, DRAWER_COUNT, 1);

// Tích phân vận tốc (với ma sát tĩnh)
vx = vx * (256 - FRICTION) >> 8 + ax;
vy = vy * (256 - FRICTION) >> 8 + ay;
```

### §3.3. Phanh Khẩn Cấp Trên Bàn Ăn (Feeding Brake)

> Đã được triển khai tại Round 32. Khi kiến đang trên vùng thức ăn (`ojas > 0`), lực hoảng loạn `flight_boost` bị triệt tiêu hoàn toàn.

```c
// [EVO-65 §3.3 / Round 32] Brake: Đang ăn thì dừng chạy
int is_feeding = -(o_c > 0);
flight_boost = citta_formula_cascade_select(is_feeding, 1, flight_boost);
```

---

## §4. Vòng Đời Xác Chết & Bài Tiết (Death, Decomposition & Excretion)

### §4.1. Vấn Đề Cũ: Shockwave Array 1D

Hiện tại, khi một tế bào chết, nó bắn `shockwave_tension += 63` cho **hàng xóm trên Mảng DNA** (index ± 1). Đây là "God Rule trá hình":
- Không phụ thuộc khoảng cách vật lý (2D)
- Tạo hiệu ứng viễn vọng lượng tử (Non-local effect)
- Cascade chết hàng loạt theo topology sai (huyết thống ≠ không gian)

### §4.2. Giải Pháp Mới: Vòng Đời Xác Chết Trên Membrane

Khi tế bào chết tại tọa độ `(x, y)`, nó nhả toàn bộ năng lượng còn lại xuống mặt đất:

```text
[KHOẢNH KHẮC CHẾT] tại (x, y):
  → membrane[y][x].R += remaining_reserve   (Thịt tươi — Ojas)
  → membrane[y][x].B  = 255                 (Tử khí — Hoảng loạn)
  → membrane[y][x].G += remaining_reserve >> 2  (Chất độc từ xác)
```

**Vòng đời xác chết (3 giai đoạn tự nhiên):**

```text
[Giai đoạn 1: XÁC TƯƠI] (tick 0 ~ 20)
  R = Cao (Thịt)    → Kiến đến ăn được, no bụng
  B = Rất cao (255)  → Kiến đến ngửi phải, hoảng loạn bỏ chạy
  → Trồi sinh: Ăn đồng loại = có thức ăn nhưng kinh tởm
  → Không cần code t6_cannibalism. Vật lý tự lo!

[Giai đoạn 2: XÁC THỐI] (tick 20 ~ 100)
  R = Thấp (Thịt bị ăn hết hoặc thiu)  → Không còn dinh dưỡng
  B = Trung bình (Tử khí lan tỏa xa)    → Vùng đất độc
  G = Tăng dần (Chất độc tích tụ)        → Lực đẩy xa
  → Trồi sinh: Vùng cấm tự nhiên quanh xác chết

[Giai đoạn 3: PHÂN HỦY → MỌC CỎ] (tick 100+)
  R = 0 (Hết thịt)
  B = 0 (Tử khí bay hết — decay 96%/frame)
  G = Phân hủy dần → Biến thành R mới (Cỏ mọc trên mộ)
  → Trồi sinh: Đất chết hồi sinh thành đồng cỏ xanh
  → Maya daemon: Phe_G >> COMPOST_SHIFT → Ojas(R)
```

### §4.3. Bài Tiết Khi Sống (Excretion)

Kiến sống cũng thải chất thải ra môi trường mỗi tick:

```c
// [EVO-65 §4.3] Bài tiết — Năng lượng đốt phải quay lại môi trường
int burned = basal_cost + kinetic_cost;
reserve = citta_clamp(reserve - burned, 0, VOID_FILLED);
// Thải chất thải lên kênh G tại vị trí hiện tại
kaya_kamma_excrete(x, y, burned >> EXCRETE_SHIFT);
```

**Hệ quả trồi sinh từ Bài Tiết:**
- Vùng có nhiều kiến tụ tập → Cứt tích tụ (Phe_G cao) → Lực đẩy + Mùi dơ (Tension tăng) → Đàn tự tản đi.
- Vùng bị bỏ hoang lâu → Cứt phân hủy thành Cỏ (Ojas) → Thu hút kiến quay lại.
- **Chu kỳ tự nhiên:** Kiến tụ → Ăn hết Ojas + Ỉa đầy → Tản đi → Cứt mọc Cỏ → Kiến quay lại.

### §4.4. Quy Tắc Phân Hủy Tại Maya Daemon (`bardo_daemon.py`)

> [!WARNING] [BỊ BÃI BỎ TỪ EVO-66]
> Quy tắc "Python xử lý phân hủy" đã bị bãi bỏ. EVO-66 §5 quy định: **C++ nắm toàn quyền Grid**. Python CHỈ là thiết bị I/O (đẩy YOLO vào MMAP, đọc trạng thái ra HUD). Toàn bộ logic phân hủy (Phe_G → Ojas), thiêu rụi (Solar Burn), và khử độc (Water) phải chạy trong Lò Sinh Tử C++.

```python
# [EVO-65 §4.4] Chu trình Nitơ — Phân/Xác → Cỏ
# Chạy mỗi frame tại Python daemon (bên ngoài C++ core)
for y in range(H):
    for x in range(W):
        waste_g = membrane[y][x][1]   # Kênh G (Chất thải)
        if waste_g > COMPOST_THRESHOLD:
            new_ojas = waste_g >> COMPOST_SHIFT
            membrane[y][x][0] += new_ojas   # Kênh R (Ojas mới)
            membrane[y][x][1] -= new_ojas   # Trừ đi phần đã phân hủy
```

> ~~**Đây là phản ứng sinh hóa duy nhất xảy ra ở tầng Maya (Python), không phải tầng Citta (C++).**~~ C++ chỉ biết ăn (hút R) và ỉa (ghi G). ~~Python lo chuyện phân hủy G thành R. Tách biệt hoàn toàn.~~

---

## §5. Grace Period: Cuống Rốn Sinh Tồn

### §5.1. Vấn Đề Race Condition

`f0` (C++) khởi động trong ~10ms. `cakkhu_eye` (C) + `bardo_daemon.py` (Camera) mất 2-5 giây. Trong khoảng thời gian này, `citta_membrane.bin` hoàn toàn trống rỗng (Ojas = 0). Đàn kiến 100 con sinh ra sẽ chết đói sạch sẽ trước khi khuôn mặt kịp xuất hiện.

### §5.2. Giải Pháp Đã Triển Khai (Round 32)

- `BOOT_RESERVE` nâng lên `topology::VOID_FILLED` (255) — cho kiến sinh ra với bụng no căng.
- Thời gian sống sót tăng gấp đôi, đủ để Camera kịp boot.

### §5.3. Giải Pháp Dài Hạn (Đề Xuất)

Thay vì cho ăn no khi boot, đặt hệ thống Metabolism vào trạng thái **Ngủ Đông (Flatline)** cho đến khi nhận được frame đầu tiên từ Camera. Khi `citta_membrane.bin` vẫn trống, `METABOLISM_STARVE_RATE = 0`. Khi frame đầu tiên xuất hiện (bất kỳ pixel Ojas > 0 nào), chuyển sang chế độ sống thật.

---

## §6. Invariants Mới

### INV-CORE-126: Tension Causality Barrier
```
∀ tick: Tension = f(Reserve, Density)
∧ ¬∃ path: Tension → Reserve
```
Tension là Consequence. Cấm tuyệt đối Tension tác động ngược lên Reserve.

### INV-CORE-127: Energy Conservation Law

> [!WARNING] [BỔ SUNG TỪ EVO-66]
> Luật bảo toàn 100% khép kín dẫn đến **Chết Nhiệt** (Heat Death) — tất cả kênh bão hòa 255 thành súp xám đồng nhất. EVO-66 §4 bổ sung **Hệ số Thất Thoát Entropy** (Entropy Sink): một phần năng lượng phải bốc hơi vĩnh viễn ra ngoài vũ trụ khi Solar Burn xảy ra. Xem INV-CORE-130 tại EVO-66.

```
∀ tick: ΔΣReserve = ΣI(Ojas) - ΣM(Gen, Size) - ΣK(Vel)
∧ ΣExcrete(Phe_G) = ΣM + ΣK    (Bài tiết = Tiêu hao)
∧ ΣDecompose(Ojas) ≤ ΣPhe_G     (Phân hủy ≤ Chất thải)
∧ ¬∃ source: source ∉ {Ojas, Metabolism, Kinetic, Excretion, Decomposition}
```
Bảo toàn nghiêm ngặt: Năng lượng đốt (M+K) phải thải ra môi trường (Phe_G). Chất thải phân hủy thành Ojas mới. Không mất, không sinh ra từ hư không.

### INV-CORE-128: Spatial Death Propagation
```
∀ death_event(cell_i):
  propagation_channel = Membrane_2D(x_i, y_i)
  ∧ propagation_channel ≠ Array_1D(index)
```
Cái chết lan truyền qua không gian vật lý (Membrane 2D), không qua huyết thống (Array index).

---

## §7. Kế Hoạch Phẫu Thuật (Execution Roadmap)

### Phase 1: Đại Tu Năng Lượng (`samsara_metabolism.hpp`)
- [ ] Xóa `tension_tax`, `trauma_tax`, `frustration_tax`, `calm_amount`, `starvation_agony`, `t6_cannibalism`
- [ ] Viết công thức Tension mới: EMA Low-pass filter (§9.1)
- [ ] Viết phương trình Reserve mới: `ΔReserve = feed - basal_cost - kinetic_cost - surplus_tax`
- [ ] Thêm Bài tiết: `kaya_kamma_excrete(x, y, burned >> EXCRETE_SHIFT)` ghi Phe_G lên Membrane

### Phase 2: Đại Tu Vận Động (`cakkhu_nav.c`)
- [ ] Xóa logic `completely_lost` Brownian Motion
- [ ] Cài đặt Gradient Descent: sampling 8 hướng cho Ojas(R), Phe_B, Phe_G, Density
- [ ] Gradient Clamp: `citta_clamp(grad, -MAX_GRAD, MAX_GRAD)` (§9.3)
- [ ] Satiation Drag: `total_friction = BASE_FRICTION + (reserve >> SATIATION_SHIFT)` (§9.4)
- [ ] Khi mù: tăng Amplitude (Radar) thay vì tăng Velocity

### Phase 3: Vòng Đời Xác Chết & Bài Tiết (`samsara_apoptosis.hpp`)
- [ ] Xóa vòng lặp `shockwave_tension` cho hàng xóm Array
- [ ] Khi chết: nhả Reserve → Ojas(R) + Tử khí (Phe_B=255) + Chất độc (Phe_G)
- [ ] Xóa `t6_cannibalism` — hoảng loạn ăn đồng loại giờ trồi sinh từ Phe_B

### Phase 4: Vòng Tuần Hoàn Sinh Thái
- [ ] `bardo_daemon.py`: Thêm Chu trình Nitơ (Phe_G → Ojas mới)
- [ ] Chạy `mandala_weaver.py` để sinh `rupa_mandala.hpp` mới (thêm SSOT constants)
- [ ] Chạy `AGNI.sh` — Naraka Audit 100%
- [ ] Soak test 5 phút — Quan sát chu trình Ăn → Ỉa → Phân hủy → Mọc cỏ

---

## §8. Phụ Lục: Lịch Sử Vá Víu (Legacy Patches — Đã Bị Bãi Bỏ)

> Các cơ chế sau đây sẽ bị TƯỚC QUYỀN khi EVO-65 được merge:

| Round | Cơ chế | Lý do bãi bỏ |
|---|---|---|
| R31 | `flight_boost` + `mig_boost` injection | Thay bằng Gradient Descent |
| R32 | `is_feeding` Brake | Giữ nguyên — Hợp lệ trong mô hình mới |
| R32 | `BOOT_RESERVE = 255` | Giữ tạm — Thay bằng Flatline Grace Period |
| EVO-63 | XOR Phase Inversion cho Tension | Bãi bỏ — Tension giờ là Consequence thuần túy |
| EVO-55 | 72 ô ma trận hỗn loạn | Thay bằng Ma trận Nhân quả 1 chiều (§2.2) |

---

## §9. Phản Biện GPT (Peer Review — 06/05/2026)

> **Nguồn:** GPT-4o phản biện bản thiết kế EVO-65 Draft 1.
> **Phương pháp:** Mỗi điểm phản biện được đối chiếu với ràng buộc kiến trúc Citta (A33 Branchless, INV-CORE-123 Anti-Quadratic, A49 Latency Death, INV-CORE-124 Dyadic Closure) trước khi ra phán quyết.

### Sửa 1: Tension Cần Low-Pass Filter (Không Được Snap Tức Thì)

**Phản biện:** `Tension = 255 - Reserve` snap ngay lập tức, mất "nhịp thở" (oscillation). Cần bộ lọc sinh học:
```
Tension' = Tension + a*(T_target - Tension) + b*Density
```

**Phán quyết: ✅ CHẤP NHẬN — Thích Ứng Dyadic**

GPT đúng hoàn toàn. Snap tức thì là phi sinh học. Sinh vật thực có quán tính thần kinh (neural inertia). Giải pháp chính xác là **EMA Filter** — cái mà Citta đã có sẵn trong `citta_ema_filter()` tại `cakkhu_nadi.c:35`.

```c
// [EVO-65 §9.1] Tension EMA — Low-pass filter sinh học
// alpha_shift = 3 → alpha ≈ 0.125 (phản ứng chậm, nhịp thở dài)
int t_target = citta_clamp((VOID_FILLED - reserve) + (density >> DEN_SHIFT), 0, VOID_FILLED);
int t_diff = t_target - tension;
int nxt_tension = tension + (t_diff >> TENSION_ALPHA_SHIFT);  // EMA O(1)
tension = citta_clamp(nxt_tension, 0, VOID_FILLED);
```

**Hệ quả trồi sinh:** Tension giờ có **quán tính**. Kiến vừa ăn no sẽ không lập tức bình yên — nó vẫn còn run rẩy một lúc rồi mới thở ra. Kiến vừa bỏ đói sẽ không lập tức hoảng loạn — nó dần dần lo lắng. Đây chính xác là Nhịp Thở (Breathing Oscillation) mà hệ cần.

**SSOT Constant:** `TENSION_ALPHA_SHIFT` (Đề xuất: `3` = phản ứng ~12.5%/tick)

---

### Sửa 2: Reserve Soft Cap (Thay Thế Toxic Rule)

**Phản biện:** Vùng giàu tích Reserve vô hạn → mất động lực. Đề xuất: `-λ * reserve²`

**Phán quyết: ⚠️ THÍCH ỨNG — Cấm Bình Phương, Dùng Tuyến Tính**

`reserve²` vi phạm **INV-CORE-123** (Cấm phản hồi phi tuyến bậc 2+: state × state = quadratic feedback). Tuy nhiên, ý đồ đúng — cần diminishing returns khi Reserve quá cao.

**Giải pháp Citta-hợp lệ:** Thuế Thừa Mứa Tuyến Tính (Surplus Tax):
```c
// [EVO-65 §9.2] Surplus Tax — Thay thế Toxic Rule
// Khi reserve tăng, thuế tuyến tính tăng theo. Reserve=255 → tax=31. Reserve=0 → tax=0.
int surplus_tax = reserve >> SURPLUS_SHIFT;  // SURPLUS_SHIFT = 3
```

**So sánh:**
| Cơ chế | Reserve=0 | Reserve=128 | Reserve=255 | INV-CORE-123 |
|---|---|---|---|---|
| `λ*reserve²` (GPT) | 0 | 16384λ | 65025λ | ❌ Vi phạm |
| `reserve >> 3` (Citta) | 0 | 16 | 31 | ✅ Tuyến tính |
| `hridaya_static(reserve)` | floor | peak | floor | ✅ Phi tuyến 1 chiều |

Dùng `reserve >> SURPLUS_SHIFT` vì nó tuyến tính, O(1), và tạo ra áp lực tự nhiên chống tích trữ mà không vi phạm bất kỳ invariant nào. Toxic Rule bị loại bỏ vĩnh viễn.

**SSOT Constant:** `SURPLUS_SHIFT` (Đề xuất: `3` = tax max 31 tại Reserve=255)

---

### Sửa 3: Normalize Gradient (Chống Drift Biên)

**Phản biện:** Gradient tại vùng biên quá lớn → drift mất kiểm soát. Đề xuất: `grad / (|grad| + ε)`

**Phán quyết: ⚠️ THÍCH ỨNG — Cấm Chia, Dùng Clamp**

Phép chia (`/`) vi phạm **A49** (Latency Death) trên embedded — division là lệnh chậm nhất trên ARM/x86 (~20-40 cycles). Và chia cho biến là essentially branching trong hardware.

**Giải pháp Citta-hợp lệ:** Clamp biên độ Gradient:
```c
// [EVO-65 §9.3] Gradient Clamp — Chống drift biên
// Giới hạn gradient trong [-MAX_GRAD, +MAX_GRAD] thay vì normalize
int grad_ojas_x = citta_clamp(o_east - o_west, -MAX_GRAD, MAX_GRAD);
int grad_ojas_y = citta_clamp(o_south - o_north, -MAX_GRAD, MAX_GRAD);
```

**Lý do:** Clamp là O(1) bit manipulation (đã có `citta_clamp`). Đạt được cùng mục tiêu (ngăn lực cực đại tại biên) mà không đòi hỏi phép chia. `MAX_GRAD` là hằng số SSOT.

**SSOT Constant:** `MAX_GRAD` (Đề xuất: `63` = Đơn Vị Tự Nhiên A44)

---

### Sửa 4: Friction Phụ Thuộc Tension (Ì Ra Khi No)

**Phản biện:** Ma sát cần phụ thuộc Tension. Đói → ít ma sát → chạy mạnh. No → ì ra.

**Phán quyết: ⚠️ THÍCH ỨNG — Dùng Reserve Trực Tiếp, Không Qua Tension**

Ý đồ đúng nhưng nếu dùng Tension trực tiếp sẽ tạo coupling ngược (Tension → Vel → Kinetic Cost → Reserve → Tension = vòng lặp). Thay vào đó, dùng **Reserve** trực tiếp (đại lượng vật lý, không phải cảm xúc):

```c
// [EVO-65 §9.4] Satiation Drag — No bụng = lười biếng
// Reserve cao → thêm ma sát → ì ra. Reserve thấp → ma sát giảm → nhanh nhẹn.
int satiation_drag = reserve >> SATIATION_SHIFT;
int total_friction = BASE_FRICTION + satiation_drag;
// vx = vx * (256 - total_friction) >> 8 + ax;
```

**Ý nghĩa sinh học:** Kiến đói chạy nhanh hơn kiến no. Đây là phản xạ sinh tồn cơ bản. Reserve là đại lượng vật lý (năng lượng dạ dày), nên việc nó ảnh hưởng lên ma sát là vật lý hợp lệ, không vi phạm INV-CORE-126 (Tension Causality Barrier).

**SSOT Constant:** `SATIATION_SHIFT` (Đề xuất: `4` = drag max 15 tại Reserve=255)

---

### Sửa 5: Pheromone Cần Diffusion + Decay

**Phản biện:** Nếu không có decay, map sẽ đầy "mùi chết vĩnh viễn" → lock panic.

**Phán quyết: ✅ CHẤP NHẬN — Đã Tồn Tại Sẵn**

Cơ chế này **đã có sẵn** trong hệ thống:
- `kaya_kamma_ca_step()` trong `kaya/kamma/kamma_ca.c` — Cellular Automata diffusion
- `kaya_kamma_decay_scent(decay_rate)` — Phân rã mùi theo thời gian
- Kênh B (Pheromone) trong `citta_membrane.bin` đã có decay `245/256 ≈ 96%` mỗi frame (`cakkhu_nadi.c:173`)

Không cần thêm code mới. Khi xác chết ghi Pheromone_B lên Membrane, CA sẽ tự lan tỏa và decay sẽ tự xóa dần. **Chỉ cần đảm bảo `corpse_emit` đủ mạnh (255) để lan xa trước khi decay triệt tiêu.**

---

### Sửa 6: Ô [1.Ten → 6.Vel] Cần Tái Phân Loại

**Phản biện:** `Ten → Vel` không phải là (C) Consequence mà phải là (P) Penalty hybrid. Tension phải: tăng radar, giảm friction, tăng gradient sensitivity.

**Phán quyết: ✅ CHẤP NHẬN — Tái Phân Loại**

GPT đúng. Tension ảnh hưởng lên Velocity không phải chỉ "mở radar" mà thực sự **thay đổi hành vi vận động** (tăng độ nhạy gradient, giảm ma sát). Đây là (P) Penalty, không phải (C).

**Ma trận §2.2 được sửa:**

| Ô | Phân loại cũ | Phân loại mới |
|---|---|---|
| `[1.Ten → 6.Vel]` | (C) Mở Radar | **(P) Kích Thích Vận Động** |

Cập nhật ý nghĩa: Tension cao → (1) Mở rộng Amplitude/Radar, (2) Giảm ma sát qua Satiation (Reserve thấp → friction thấp), (3) Tăng sensitivity gradient. Tất cả đều là Penalty vật lý, không phải phản ứng thần kinh đơn thuần.

> **Lưu ý quan trọng:** Mặc dù Tension tác động lên Velocity qua (P), nó KHÔNG tạo feedback loop vì Velocity tác động lên Reserve qua Kinetic Cost, và Reserve quyết định Tension. Đây là chuỗi **1 chiều**: `Reserve → Tension → Velocity → Kinetic Cost → Reserve`. Vòng lặp này KHÔNG phải feedback vì nó chạy qua 3 bước trung gian với delay (EMA filter §9.1), tạo ra **dao động tắt dần (damped oscillation)** thay vì runaway.

---

### §9.7. Tổng Hợp Phán Quyết

| # | Phản biện GPT | Phán quyết | Lý do |
|---|---|---|---|
| 1 | Tension EMA filter | ✅ Chấp nhận | Dùng `citta_ema_filter` có sẵn. O(1), A33-safe. |
| 2 | Reserve soft cap `λ*r²` | ⚠️ Thích ứng | `r²` vi phạm INV-CORE-123. Thay bằng `r >> SHIFT`. |
| 3 | Normalize gradient `/` | ⚠️ Thích ứng | Division vi phạm A49. Thay bằng `citta_clamp`. |
| 4 | Tension-dependent friction | ⚠️ Thích ứng | Dùng Reserve trực tiếp, tránh coupling Tension. |
| 5 | Pheromone decay | ✅ Chấp nhận | Đã tồn tại sẵn (`kaya_kamma_ca_step` + `decay_scent`). |
| 6 | Ten→Vel reclassify | ✅ Chấp nhận | Phân loại (C)→(P) chính xác hơn. |

### §9.8. Hằng Số SSOT Mới (Sinh Ra Từ Peer Review)

| Hằng số | Giá trị đề xuất | Vai trò |
|---|---|---|
| `TENSION_ALPHA_SHIFT` | 3 | Quán tính EMA cho Tension (~12.5%/tick) |
| `SURPLUS_SHIFT` | 3 | Thuế Thừa Mứa thay Toxic Rule (max 31) |
| `MAX_GRAD` | 63 | Clamp gradient tại Đơn Vị Tự Nhiên (A44) |
| `SATIATION_SHIFT` | 4 | Ma sát no bụng (drag max 15) |
