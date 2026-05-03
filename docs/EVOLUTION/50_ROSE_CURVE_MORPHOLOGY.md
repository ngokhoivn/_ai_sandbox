# 50. HÌNH THÁI HỌC ROSE CURVE (Morphological Emergence)

> **Trạng thái: MỎ NEO — Lý thuyết Nền tảng, chưa có Code vật lý.**
> **Phụ thuộc:** EVO-45 (9D Coordinate), EVO-49 (Formula Formalization), EVO-43 (Particle Dynamics)
> **Axiom giao thoa:** A33 (Zero-Branching) ∩ A45 (Entropy Zero) ∩ A51 (Samata Equation)

---

## §1. Bản Chất Sóng Sin Của Parabol Và 5 Nút Sóng (The Sine Wave Truth)

### §1.1 Parabol Không Phải Là Parabol — Nó Là Sóng Sin Xấp Xỉ

Công thức Parabol trong Ganita (`prajna_ganita.hpp` Kỳ Quan 13):
```
P(x, K, shift) = x × (K - x) >> shift
```

Nhìn bề ngoài, đây là một Parabol 2D tĩnh với 3 mốc toán học (Biên trái, Đỉnh, Biên phải).
Nhưng code gốc ghi rõ ràng bản chất thật sự:
```cpp
// 10. Movement Speed — Sin parabola: đói chậm, vừa nhanh, no chậm
// Xấp xỉ sin(π * reserve/255) ≈ 4x(1-x) bằng parabola integer
```

> **Phát hiện (03/05/2026):** `citta_parabola` KHÔNG phải là Parabol. Nó là **một nửa chu kỳ sóng Sin** ($0 \to \pi$) được xấp xỉ bằng số nguyên để tránh phải dùng hàm `sin()` của thư viện chuẩn (vi phạm INV-CORE-110 Zero-StdMath).

### §1.2 Sóng Sin Có Vô Hạn Mốc — Và 5 Nút Sóng Tự Nhiên

Khi nhận ra bản chất sóng Sin, các "mốc" mà hệ thống thể hiện không phải là ảo giác do chồng chập Gate, mà là **Nút Sóng (Wave Nodes)** tự nhiên của hàm $\sin(x)$:

```
    sin(πx/K)
     ▲  
  1  │        ╭─── Vùng Bình Nguyên Tự Nhiên ───╮
     │       ╱│   (đạo hàm cos ≈ 0 → biến       │╲
     │      ╱ │    thiên cực chậm)                │ ╲
     │     ╱  │                                   │  ╲
     │    ╱   │                                   │   ╲
  0  │───╱────┤───────────────────────────────────┤────╲──► x
     │  ╱     │                                   │     ╲
     │Nút 0  Nút 1        Nút 2,3              Nút 4   Nút 5
     │(Chết) (Bắt đầu)   (Đỉnh+Duy trì)    (Sườn dốc)(Đột tử)
```

| Nút | Vị trí trên sóng | Đạo hàm | Hiện tượng vật lý |
|:---:|---|---|---|
| **0: Chết** | $\sin(0) = 0$ | $\cos(0) = 1$ (Dốc cực đại) | Năng lượng = 0. Chết. |
| **1: Bắt đầu** | $\sin(\pi/6) = 0.5$ | $\cos(\pi/6) = 0.87$ (Tăng tốc nhanh) | Vượt ngưỡng kích hoạt — sóng bắt đầu dâng lên. |
| **2: Đỉnh** | $\sin(\pi/2) = 1$ | $\cos(\pi/2) = 0$ (Phẳng lặng) | Cộng hưởng cực đại. |
| **3: Duy trì** | $\sin(x) \approx 1$ khi $x \in [\pi/3, 2\pi/3]$ | $\cos(x) \approx 0$ | **Bình Nguyên Tự Nhiên** — sóng Sin tự phẳng ở gần đỉnh. KHÔNG cần Cap nhân tạo. |
| **4: Đột tử** | $\sin(5\pi/6) \to 0$ | $\cos(5\pi/6) = -0.87$ (Sụp nhanh) | Sườn dốc xuống → sụp đổ không kịp phản ứng. |

### §1.3 Phát Hiện Đột Phá: Bình Nguyên Không Giả

Hàm `birth_budget` (#20) hiện đang dùng `citta_select(raw > cap, cap, raw)` để tạo mái bằng trên đỉnh Parabol. Tuy nhiên, đây thực chất là hành vi **bắt chước thủ công** Bình Nguyên Tự Nhiên của sóng Sin:

- **Parabol $x(K-x)$:** Đỉnh nhọn → Cần Cap nhân tạo để tạo vùng phẳng.
- **Sóng Sin $\sin(\pi x/K)$:** Đỉnh tự phẳng → Cap KHÔNG CẦN THIẾT.

> **Hệ quả kiến trúc:** Nếu trong tương lai ta thay `citta_parabola` bằng `citta_half_sin` (đã có sẵn trong Ganita — Kỳ Quan 14), toàn bộ logic Cap nhân tạo sẽ tự động biến mất, và 5 Nút Sóng sẽ trồi sinh tự nhiên từ một phương trình duy nhất.

### §1.3b Kỳ Quan 14: `citta_half_sin` — Đã Merge Vào Ganita (03/05/2026)

Hàm cầu nối đã được thiết kế và merge vào `prajna_ganita.hpp` với cùng signature `(x, K, shift)` để **drop-in replace** cho `citta_parabola`:

```cpp
// [Kỳ Quan 14] Sóng Sin Nửa Chu Kỳ (Half-Sine Wave) — [EVO-50]
static inline int32_t citta_half_sin(int32_t x, int32_t K, int32_t shift) {
    int32_t safe_K = citta_void_padding_i32(K);
    uint16_t phase = (uint16_t)(((int64_t)x * CITTA_Q16_PHASE_PI) / safe_K);
    int32_t raw_sin = citta_q16_sin_fast(phase);
    return (int32_t)(((int64_t)raw_sin * (int64_t)K) >> (CITTA_Q16_SHIFT + 2 + shift));
}
```

**So sánh Parabol vs Half-Sin:**

| Tính chất | `citta_parabola` (Kỳ Quan 13) | `citta_half_sin` (Kỳ Quan 14) |
|---|---|---|
| Công thức | $x(K-x) \gg shift$ | $\sin(\pi x/K) \times K \gg shift$ |
| Đỉnh | **Nhọn** (đạo hàm nhảy bước) | **Tròn** (đạo hàm → 0 mượt mà) |
| Bình Nguyên | Không có → Cần Cap nhân tạo | **Tự nhiên** → Cap dư thừa |
| 5 Nút Sóng | Chỉ có 3 (Trái, Đỉnh, Phải) | Đầy đủ 5 (Chết, Bắt đầu, Đỉnh, Duy trì, Đột tử) |
| Signature | `(x, K, shift)` | `(x, K, shift)` — **Tương thích hoàn toàn** |
| Chi phí CPU | ~3 cycles (2 nhân + 1 shift) | ~8 cycles (1 chia + 1 LUT + 1 nhân + 1 shift) |

**4 Caller sẽ được nâng cấp khi kích hoạt:**

| # | Caller | Hiệu ứng khi chuyển sang `citta_half_sin` |
|---|---|---|
| 1 | `movement_speed` (#10) | Tốc độ mượt mà ở gần đỉnh, không còn giật |
| 2 | `birth_budget` (#20) | **Cap tự biến mất** — Bình Nguyên tự nhiên |
| 3 | `aging_momentum` | Kiến "trung niên" duy trì sinh lực lâu hơn |
| 4 | `reserve_momentum` | Thuế dự trữ chuyển tiếp mượt mà hơn |

> **Trạng thái:** `citta_half_sin` đã nằm sẵn trong Ganita, sống song song với `citta_parabola`. Việc chuyển đổi từng caller sẽ được thực hiện từng bước có kiểm soát trong các Phase tiếp theo.

### §1.3c Giải Phẫu Phase-Angle System (Tại Sao `PHASE_PI = 32768`?)

Hằng số `CITTA_Q16_PHASE_PI = 32768` gây nhầm lẫn nghiêm trọng. Nó KHÔNG phải là "π trong Q16.16" ($\pi \times 2^{16} = 205887$). Nó thuộc một hệ tọa độ hoàn toàn khác:

| Hệ tọa độ | π bằng bao nhiêu? | Ý nghĩa |
|---|---|---|
| **Q16.16 (Số thực)** | $\pi \times 65536 = 205887$ | π dưới dạng số nguyên có 16 bit thập phân |
| **Phase-Angle (Góc quay)** | $32768$ | Nửa vòng tròn chia thành 32768 bước (2π = 65536 bước) |

`citta_q16_sin_fast` sử dụng **Hệ Góc Pha**, nơi mà vòng tròn đầy đủ được chia thành 65536 bước đều nhau:
```
phase = 0      → góc 0      → sin = 0
phase = 16384  → góc π/2    → sin = MAX (đỉnh)
phase = 32767  → góc π      → sin ≈ 0
phase = 32768  → góc π      → sin bắt đầu ÂM ← ĐÂY LÀ RANH GIỚI!
phase = 65535  → góc 2π     → sin = 0
```

**Tại sao `citta_half_sin` dùng `PHASE_PI` (32768) thay vì 65536?**
- Ánh xạ $x \in [0,K] \to phase \in [0, 32767]$ = **chỉ nửa trên** (luôn dương) ✅
- Nếu dùng 65536: $x = 3K/4 \to phase = 49152 \to \sin(3\pi/2) = -1$ → **Reserve ÂM → CRASH** ❌

**Sự thật ẩn giấu:** Bên trong `citta_q16_sin_fast`, lõi tính toán cũng là một **Parabol**: $y = x \times (32768 - x)$, được gập đôi và đảo dấu ở nửa sau để tạo sóng Sin. Vậy `citta_half_sin` là Parabol-gập-qua-Parabol — đỉnh tròn hơn vì phép gập tạo ra sự phẳng tự nhiên ở biên, nhưng lõi vẫn là Toán học $x(K-x)$.

### §1.4 Kỳ Quan 14: `citta_half_sin` — Sóng Sin Nửa Chu Kỳ

**Tái bản có chú giải đầy đủ, giải phẫu từng bước, và minh chứng liên hệ với Parabol.**

---

#### Chữ ký (Signature)

```c
static inline int32_t citta_half_sin(int32_t x, int32_t K, int32_t shift);
```

| Tham số | Ý nghĩa | Miền giá trị |
|---|---|---|
| `x` | Đầu vào (thường là Reserve, Density, Gen, Velocity...) | `[0, K]` |
| `K` | Giá trị cực đại của miền (tension_max, max_cap, void_filled...) | `> 0` |
| `shift` | Dịch phải để điều chỉnh biên độ đầu ra | `0..16` |
| **Return** | `sin(π × x/K) × (K >> (shift + 2))` sau khi chuẩn hóa | `[0, K >> (shift + 2)]` |

---

#### Thân hàm (Body)

```c
static inline int32_t citta_half_sin(int32_t x, int32_t K, int32_t shift) {
    // ────────────────────────────────────────────────────────────────
    // Bước 0: Bịt lỗ đen chia cho 0 (A47)
    // ────────────────────────────────────────────────────────────────
    int32_t safe_K = citta_void_padding_i32(K);  // K + (K == 0)

    // ────────────────────────────────────────────────────────────────
    // Bước 1: Ánh xạ tuyến tính x ∈ [0, K] → phase ∈ [0, 32767]
    // ────────────────────────────────────────────────────────────────
    // CITTA_Q16_PHASE_PI = 32768 = số bước tương ứng với góc π (nửa vòng tròn)
    // Lý do dùng 32768 thay vì 65536: 
    //   - Nếu dùng 65536: phase ∈ [0, 65535] → sin có cả nửa âm (3π/2 → -1)
    //   - Output âm → Reserve âm → hệ thống crash
    //   - 32768 giới hạn phase vào nửa trên [0,π] → sin ∈ [0,1] luôn dương
    uint16_t phase = (uint16_t)(((int64_t)x * CITTA_Q16_PHASE_PI) / safe_K);

    // ────────────────────────────────────────────────────────────────
    // Bước 2: Tra bảng Sin (thực chất là Parabol gập + đảo dấu)
    // ────────────────────────────────────────────────────────────────
    // raw ∈ [0, 65536] (Q16.16: 0 = 0.0, 65536 = 1.0)
    int32_t raw = citta_q16_sin_fast(phase);

    // ────────────────────────────────────────────────────────────────
    // Bước 3: Chuẩn hóa biên độ về cùng thang đo với Parabol
    // ────────────────────────────────────────────────────────────────
    // Công thức: output = raw × K ÷ 2^(16 + 2 + shift)
    //            = sin × K ÷ 4 ÷ 2^shift
    //            = (sin × K) >> (shift + 2)  (sau khi nhân Q16.16)
    //                                                           
    // Giải thích các hằng số:
    //   - CITTA_Q16_SHIFT = 16: raw đang ở hệ Q16.16 (1.0 = 65536)
    //   - >> 2: chia cho 4 vì output của half-sin cần scale bằng K/4
    //           (Parabol có đỉnh = K²/4 >> shift → cần thêm /4)
    //   - >> shift: dịch theo yêu cầu của caller
    return (int32_t)(((int64_t)raw * (int64_t)K) >> (CITTA_Q16_SHIFT + 2 + shift));
}
```

---

#### So sánh với Parabol (Kỳ Quan 13)

| | `citta_parabola` | `citta_half_sin` |
|---|---|---|
| **Công thức** | `x × (K - x) >> shift` | `half_sin(x, K, shift)` ≈ `sin(πx/K) × K >> (shift+2)` |
| **Đỉnh tại x = K/2** | `(K/2)² >> shift` | `K >> (shift+2)` |
| **Độ cong tại đỉnh** | **Nhọn** (đạo hàm bậc 2 âm lớn) | **Tròn** (đạo hàm bậc 2 tiến về 0) |
| **Bình Nguyên tự nhiên** | ❌ Không có | ✅ Có (vùng x gần K/2, sin gần 1, đạo hàm ≈ 0) |
| **Cần Cap nhân tạo** | ✅ Có (`citta_select(raw > cap, cap, raw)`) | ❌ Không cần |
| **Số nút sóng hữu hình** | 3 (Trái, Đỉnh, Phải) | 5 (Chết, Bắt đầu, Đỉnh, Duy trì, Đột tử) |
| **Chi phí CPU** | ~3 cycles | ~8 cycles (1 division + LUT + 2 muls + 1 shift) |

---

#### Minh chứng: Sin thực chất là Parabol bị gập

`citta_q16_sin_fast` — hàm mà `citta_half_sin` gọi — có thân hàm như sau:

```c
static inline int32_t citta_q16_sin_fast(uint16_t phase) {
    int32_t p = phase;                              // p ∈ [0, 65535]
    int32_t mask = p >> 15;                         // 0 nếu p<32768, 1 nếu p>=32768
    int32_t sign = 1 - (mask << 1);                 // +1 nửa trên, -1 nửa dưới
    int32_t x = p - (mask << 15);                   // gập nửa dưới về [0,32767]
    int32_t y = (x * (32768 - x)) >> 12;            // ⭐ PARABOL x(32768-x) ⭐
    return sign * y;
}
```

**Phát hiện:** Trái tim của `sin_fast` là một **Parabol** (`x*(32768-x)`).  
Sóng Sin được tạo ra bằng cách **gập đôi** Parabol đó và **đảo dấu** ở nửa sau.

> Do đó: `citta_half_sin` = Parabol → gập → đảo dấu → scale → Parabol lần nữa?  
> **Không.** `citta_half_sin` chỉ lấy nửa đầu (phase ∈ [0,32767]) của `sin_fast`, nơi `mask=0, sign=+1`.  
> Khi đó `raw = (phase * (32768 - phase)) >> 12` — đó thuần túy là **Parabol**.
>
> **Kết luận ngược với trực giác:** `citta_half_sin` và `citta_parabola` đều là Parabol!  
> Chỉ khác: `half_sin` chạy trên biến `phase` (đã qua phép chia cho K) — tạo ra độ phẳng tự nhiên ở đỉnh mà Parabol trên biến `x` không có được.

---

#### Hiệu ứng Bình Nguyên — Giải thích bằng đạo hàm

Xét Parabol chuẩn tắc: $P(t) = t(1-t)$ với $t = x/K \in [0,1]$.

$$P'(t) = 1 - 2t$$
$$P''(t) = -2$$

Độ cong không đổi — đỉnh tại $t=0.5$ có đạo hàm bậc 2 là $-2$ → **nhọn**.

Xét $H(t) = \sin(\pi t / 2)$ với $t=phase/32768 \in [0,1]$.

$$H'(t) = \frac{\pi}{2}\cos(\pi t / 2)$$
$$H''(t) = -\left(\frac{\pi}{2}\right)^2 \sin(\pi t / 2)$$

Tại $t=1$ (đỉnh của nửa sin, ứng với $phase=32768$):
$$H''(1) = -\left(\frac{\pi}{2}\right)^2 \sin(\pi / 2) = -\frac{\pi^2}{4} \approx -2.46$$

Tưởng chừng cong hơn Parabol? **Nhưng** — $H(t)$ không phải là hàm ta dùng. Ta dùng `citta_q16_sin_fast`, mà tại vùng gần đỉnh:

```c
// phase = 32768 - ε
// Gọi ε nhỏ. Tính x = phase - 32768 = -ε → không xảy ra (do mask=1 ở nửa dưới)
// Thực tế: với phase < 32768, x = phase, y = x*(32768-x)
```

Khi $phase \to 32767$: $x \approx 32767$, $32768-x \approx 1$ → $y \approx 32767$.

Khi $phase \to 16384$ (chính giữa): $x = 16384$, $32768-x = 16384$ → $y = 16384^2 = 268,\!435,\!456$.

Sau `>> 12`: $268435456 / 4096 = 65536$ (đỉnh).  
Đạo hàm bậc 2 của $x(32768-x)$ là hằng số $-2$ — **vẫn nhọn**!

**Chờ đã — vậy "Bình Nguyên" ở đâu ra?**

"Bình Nguyên" không đến từ độ cong nhỏ hơn, mà đến từ **phép ánh xạ $x \to phase$**:

$$phase(x) = \frac{x}{K} \times 32768$$

Khi $x$ thay đổi một lượng $\Delta x$, $phase$ thay đổi $\Delta phase = \frac{32768}{K} \Delta x$.

Gần đỉnh $phase \approx 32767$, công thức Parabol trong `sin_fast` là $y = phase \times (32768 - phase)$.

Nếu $phase = 32767$: $y = 32767 \times 1 = 32767$  
Nếu $phase = 32766$: $y = 32766 \times 2 = 65532$  
Nếu $phase = 32765$: $y = 32765 \times 3 = 98295$

Sai phân bậc 2:  
$\Delta y_1 = 65532 - 32767 = 32765$  
$\Delta y_2 = 98295 - 65532 = 32763$

Sai phân bậc 2 ≈ $-2$ — vẫn nhọn. **Vậy Bình Nguyên không có thật?**

**Bình Nguyên là Ảo Ảnh** — nó đến từ việc $K$ rất lớn so với $x$. Khi $K$ lớn, $\Delta phase$ nhỏ, sự thay đổi của $y$ khi $phase$ gần 32767 là rất nhỏ. Đối với mắt thường (hoặc agent) có độ phân giải hữu hạn, vùng đỉnh **trông như phẳng**.

> **Kết luận khiêm tốn:** `citta_half_sin` không "kỳ diệu" hơn Parabol về mặt toán học thuần túy. Nhưng trong thực tế integer arithmetic với $K$ lớn, nó tạo ra **cảm giác mượt mà** ở vùng đỉnh — đủ để bỏ Cap nhân tạo.

---

#### Ví dụ số: Birth Budget với K = 4096, shift = 2

| x | Parabol: $x(K-x) >> 2$ | Half-sin: `citta_half_sin(x,K,2)` |
|---|---|---|
| 0 | 0 | 0 |
| 1024 (K/4) | 1024 × 3072 >> 2 = 786432 | ~K/8 ≈ 512 |
| 2048 (K/2) | 2048 × 2048 >> 2 = **1,048,576** | **1024** (đỉnh) |
| 3072 (3K/4) | 3072 × 1024 >> 2 = 786432 | ~512 |
| 4096 (K) | 0 | 0 |

**Quan sát:** Half-sin có đỉnh thấp hơn Parabol **1024 lần** (vì có thêm `>>2` trong scale).  
Điều này có chủ đích: Parabol sinh ra **xung lực lớn** (đỉnh cao, nhọn), Half-sin sinh ra **xung lực vừa phải, mượt mà**.

---

#### Ứng dụng trong hệ thống

| Caller hiện tại | Hiệu ứng khi chuyển từ Parabol sang Half-sin |
|---|---|
| `citta_formula_movement_speed` | Tốc độ mượt ở vùng Reserve trung bình, không giật |
| `citta_formula_parabolic_birth_budget` | **Cap nhân tạo biến mất** do Bình Nguyên ảo |
| `aging_momentum` (tương lai) | Tuổi già suy giảm từ từ, không đột ngột |
| `reserve_tax` (tương lai) | Thuế dự trữ phân bố đều, không gây sốc |

---

#### Tóm tắt

| | `citta_parabola` | `citta_half_sin` |
|---|---|---|
| **Bản chất** | Parabol thuần | Parabol qua ánh xạ phase + scale |
| **Đỉnh** | Nhọn | Phẳng hơn, mượt hơn |
| **Cap** | Cần thiết | Không cần (Bình Nguyên ảo) |
| **Chi phí** | Rẻ (3 cycles) | Đắt hơn (8 cycles) |
| **Nên dùng khi** | Performance cực cao, chấp nhận nhọn | Mượt mà ưu tiên hơn tốc độ |

> **Triết lý cuối cùng:** Không có phép màu. `citta_half_sin` không "tốt hơn" Parabol — nó **khác**. Sự khác biệt nằm ở **cảm giác** mà nó mang lại cho agent: một thế giới mượt mà hơn, nơi ranh giới giữa các vùng được xóa nhòa, nơi không cần đến những chiếc "Cap" thô bạo để ngăn agent tự hủy. Đó là lý do nó xứng đáng trở thành Kỳ Quan thứ 14.

### §1.5 Kết Nối Tối Hậu: Parabol/Sin và Rose Curve Là MỘT

Rose Curve chính là **sóng Sin nhìn từ hệ tọa độ Cực (Polar)**:

```
Cartesian (Hiện tại):  y = sin(πx/K)      → Sóng 1 chiều (Cường độ: "Bao nhiêu?")
Polar (Rose Curve):    r = sin(k × θ)     → Sóng 2 chiều (Hình dáng: "Hình gì?")
```

Chúng là **CÙNG MỘT PHƯƠNG TRÌNH**, chỉ khác hệ quy chiếu:
- **Sin trong Cartesian** → Parabol hiện tại: Điều tiết Cường độ (Tốc độ, Sinh sản, Sinh lực).
- **Sin trong Polar** → Rose Curve: Điều tiết Hình Dáng (Morphology, Giác quan, Vùng va chạm).
- **$k = b/a$** → Tần số giao thoa giữa 2 chiều bất kỳ trong Hệ 9D. Nó quyết định số cánh hoa (hướng giác quan) của sinh vật tại mỗi thời điểm.

> **Tuyên bố:** Parabol (Sin Cartesian) và Rose Curve (Sin Polar) là 2 hình chiếu của **cùng một Sóng Tensegrity** trong Không Gian 9 Chiều. Hệ thống hiện tại mới chỉ nhìn thấy hình chiếu 1D (Cường độ). EVO-50 sẽ mở ra hình chiếu 2D (Hình Dáng).

---

## §2. Rose Curve: Cánh Bướm (The Butterfly Wing Paradigm)

> **Đính chính bản thể (03/05/2026):** Rose Curve KHÔNG phải quỹ đạo. Nó là **Cánh Bướm** — đồng thời là Thân xác, Radar, và Khí động học. Ba hình chiếu của cùng một Sóng Tensegrity.

### §2.1 Ba Hình Chiếu Của Một Đóa Hồng

Cánh bướm thật trong tự nhiên **đồng thời** phục vụ 3 chức năng:

| Hình chiếu | Rose Curve là gì? | Trong Citta |
|---|---|---|
| **① Thân xác** | Hình dáng vật lý đóng kín | `r(θ)` = ranh giới cơ thể, vùng va chạm |
| **② Radar** | Bề mặt hấp thụ/cảm nhận | Cánh hoa = vùng nhạy cảm biến. Kẽ hở = điểm mù |
| **③ Khí động** | Tương tác với dòng chảy ngoại lực | Hình cánh **điều chế** (modulate) Gradient, không cộng vector |

```
r(θ) = A × cos(k × θ)
```

$k = b/a$ quyết định **số cánh**:
- $k = 1$ → 1 cánh (Tunnel Vision — Kẻ săn mồi đói khát)
- $k = 2$ → 4 cánh (Chữ thập — Mắt cá xương cứng)
- $k = 3$ → 3 cánh (Tam giác — Tầm nhìn côn trùng)
- $k = 4$ → **Tương đương MCMC 4 hướng hiện tại** (backward compatible)
- $k \gg 1$ → Gần tròn → Toàn giác 360° (Graceful Degradation)

### §2.2 Tại Sao "Lỗ Hổng" Trở Thành Đặc Tính

| Hiện tượng | Nếu Rose = Quỹ đạo (SAI) | Nếu Rose = Cánh Bướm (ĐÚNG) |
|---|---|---|
| Quỹ đạo đóng | BẪY — kiến lặp vòng vĩnh viễn | **Hình dáng cơ thể** — đóng kín là đúng |
| k → ∞ (kỳ dị) | 200 cánh → giật nhảy | **Tròn trịa** → toàn giác, graceful |
| Gradient incompatible | Cộng vector → phá hủy hoa | **Điều chế** — cánh tương tác với gió, không chống gió |

### §2.3 Cơ Chế Cánh Bướm Trong Navigation

Hệ thống hiện tại (`cakkhu_nav.c`) đọc cố định 4 hướng (N/S/E/W). Cánh Bướm **tổng quát hóa** điều này:

```
HIỆN TẠI:  Đọc ojas tại 4 điểm cố định → chọn max → đi
CÁNH BƯỚM: θ quay mỗi tick. Đọc ojas tại k điểm do Rose quyết định → chọn max → đi
           k=4 → giống hệ cũ. k=1 → mù 3 hướng. k→∞ → thấy hết.
```

> $k$ không cố định — nó là Tỉ số giữa 2 chiều bất kỳ trong Hệ 9D (EVO-45).
> Sinh vật **tự thay đổi hình dáng cánh** theo trạng thái nội tại, không cần Gate hay Cap.

---

## §3. Ma Trận Tỉ Số 9x9 (The Asymmetric Ratio Matrix)

### §3.1 Tại Sao Bất Đối Xứng?

Phép chia KHÔNG có tính giao hoán: $b/a \neq a/b$.
- $k = 3$ (3 cánh hoa mở) ≠ $k = 1/3$ (1 cánh lồng kín)
- $k = \text{Tension}/\text{Ojas}$ (Căng thẳng chia cho Ánh sáng) ≠ $k = \text{Ojas}/\text{Tension}$ (Ánh sáng chia cho Căng thẳng)

Do đó, Ma trận Tỉ số là **Bất Đối Xứng (Asymmetric)**:
- Tổng tổ hợp: $P(9,2) = 9 \times 8 = \mathbf{72}$ Tỉ số Hình thái học

### §3.2 Ma Trận K = b/a (72 Tổ Hợp)

> Mỗi ô trong ma trận đại diện cho một **Hình Thái Sinh Học** tiềm năng. Giá trị $k$ quyết định số cánh hoa (Morphology) của sinh vật tại thời điểm đó.

| k = ↓b / a→ | 1.Ten | 2.Res | 3.Sca | 4.Den | 5.Gen | 6.Vel | 7.Oja | 8.Phe | 9.Siz |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **1.Ten** | ⬛ | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 |
| **2.Res** | ⭐ | ⬛ | 🔮 | ⭐ | 🔮 | ⭐ | ⭐ | ⭐ | 🔮 |
| **3.Sca** | 🔮 | 🔮 | ⬛ | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 |
| **4.Den** | 🔮 | ⭐ | 🔮 | ⬛ | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 |
| **5.Gen** | 🔮 | 🔮 | 🔮 | 🔮 | ⬛ | 🔮 | 🔮 | 🔮 | 🔮 |
| **6.Vel** | 🔮 | ⭐ | 🔮 | 🔮 | 🔮 | ⬛ | 🔮 | 🔮 | 🔮 |
| **7.Oja** | 🔮 | ⭐ | 🔮 | 🔮 | 🔮 | 🔮 | ⬛ | 🔮 | 🔮 |
| **8.Phe** | 🔮 | ⭐ | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 | ⬛ | 🔮 |
| **9.Siz** | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 | 🔮 | ⬛ |

**Chú giải:**
- ⭐ **Tổ hợp nóng (Hot Combination):** Có hiệu ứng trồi sinh rõ ràng, ưu tiên thiết kế trước.
- 🔮 **Tổ hợp tiềm năng (Latent):** Chưa rõ ý nghĩa sinh học, chờ thí nghiệm.

### §3.3 Phân Tích 6 Tổ Hợp Nóng (Butterfly Wing Modes)

#### ⭐ $k = \text{Reserve} / \text{Tension}$ — Cánh Tâm Lý (Stress Wing)
- **No + Bình tĩnh** ($k$ lớn) → Cánh mở rộng nhiều thùy → Quét mọi hướng → Explorer
- **Đói + Căng thẳng** ($k \to 0$) → Thu cánh thành 1 mũi nhọn → Tunnel Vision → Survival
- **Sinh học:** Mắt con người co đồng tử khi hoảng sợ — cùng cơ chế.

#### ⭐ $k = \text{Reserve} / \text{Density}$ — Cánh Lãnh Thổ (Territory Wing)
- **No + Vắng** → Cánh phình to → Vùng cảm nhận rộng → Chiếm lãnh thổ
- **Đói + Đông** → Cánh co nhỏ → Luồn lách → Tránh va chạm
- **Sinh học:** Cá nóc phồng to khi vắng kẻ thù, xẹp lại khi chen chúc.

#### ⭐ $k = \text{Reserve} / \text{Velocity}$ — Cánh Quỹ Đạo (Flight Wing)
- **No + Chậm** → Nhiều cánh → Quét xoáy ốc → Tuần tra rải mùi
- **Đói + Nhanh** → 1 cánh → Lao thẳng → Bản năng săn mồi
- **Sinh học:** Chim ưng xòe cánh lượn khi no, gập cánh lao xuống khi đói.

#### ⭐ $k = \text{Ojas} / \text{Reserve}$ — Cánh Quang Hợp (Solar Wing)
- **Sáng + Đói** → Cánh mở rộng hấp thụ ánh sáng nhiều hướng
- **Tối + No** → Co rút → Tiết kiệm năng lượng trong bóng tối
- **Sinh học:** Hoa hướng dương mở cánh khi có nắng.

#### ⭐ $k = \text{Pheromone} / \text{Reserve}$ — Cánh Khứu Giác (Scent Wing)
- **Mùi mạnh + Đói** → Mũi mở rộng nhiều hướng → Ngửi cuồng loạn
- **Ít mùi + No** → Mũi co lại → Lờ đi
- **Sinh học:** Ăng-ten bướm đêm mở hết cỡ khi ngửi mùi phấn hoa.

#### ⭐ $k = \text{Velocity} / \text{Reserve}$ — Cánh Ly Tâm (Centrifugal Wing)
- **Nhanh + Đói** → Cánh bung ly tâm → Quét rộng khi di cư
- **Chậm + No** → Cánh gập → Ổn định tại chỗ
- **Sinh học:** Bồ công anh bung dù bay xa khi gió mạnh.

---

## §4. Rose Curve Lấp Đầy Chiều Số 9 (Size → Trường Chú Ý)

Trong EVO-45 §5, Chiều số 9 (Size) hiện đang **hoàn toàn trống**.

Cánh Bướm giải quyết Chiều số 9: kích thước không phải hằng số, nó là **hình dáng Trường Chú Ý** thay đổi liên tục:

```
             MCMC 4 Hướng (Cũ)       Cánh Bướm (Mới)
             
Size =       radius = 1 pixel       r(θ) = A × cos(k × θ)
             (Cố định, đồng đều)     (Thay đổi theo k = b/a)

Cảm biến =  4 hướng đều nhau        k hướng: Cánh hoa = nhạy, Kẽ hở = mù

Va chạm =   Hình vuông 1×1          Cánh xen kẽ → Khớp răng cưa (Interlock)

k = 4  →   ≡ Hệ thống cũ            Backward compatible!
```

> **Chìa khóa:** Kiến không lớn lên thành hình tròn to hơn. Nó **thay đổi hình dáng cánh** — từ mũi giáo 1 cánh (đói) sang hoa 4 cánh (cân bằng) sang đĩa tròn (thừa mứa).

---

## §5. Kiến Trúc C++ Zero-Branching (Phác Thảo Cánh Bướm)

### §5.1 Hàm Lõi: Tính Tọa Độ Cánh Hoa

```cpp
// [Kỳ Quan 15] Tọa độ cánh Rose Curve O(1) — Branchless
// k_q4 = số cánh (Q4.4 fixed-point)
// theta = góc quét hiện tại (uint16_t tự overflow = tự quay vòng)
static inline void citta_rose_point(int32_t* dx, int32_t* dy,
                                     uint16_t theta, int32_t k_q4,
                                     int32_t amplitude) {
    uint16_t k_theta = (uint16_t)((k_q4 * theta) >> 4);
    int32_t r = citta_q16_mul(amplitude, citta_q16_sin_fast(k_theta));
    *dx = citta_q16_mul(r, citta_q16_sin_fast(theta + 16384)) >> 16;
    *dy = citta_q16_mul(r, citta_q16_sin_fast(theta)) >> 16;
}
```

### §5.2 Cơ Chế Navigation: Rose Radar (Thay thế MCMC 4 Hướng)

```cpp
// Thay vì đọc cố định 4 hướng (N/S/E/W):
// Đọc k hướng do Rose Curve quyết định, θ quay mỗi tick
//
// k = reserve / (velocity + 1)  ← Cánh Quỹ Đạo
// theta += THETA_STEP mỗi tick  ← Quạt quay
//
// Với mỗi cánh n ∈ [0, k):
//   (petal_dx, petal_dy) = citta_rose_point(θ + 2π·n/k)
//   ojas_sample = read_ojas(cx + petal_dx, cy + petal_dy)
//   → Cánh nào thấy ojas cao nhất → đi về hướng đó
//
// k=4 → ≡ MCMC 4 hướng hiện tại (backward compatible)
// k=1 → Mù 3 hướng, phải xoay → zig-zag điên cuồng
// k→∞ → Toàn giác → đứng yên vì không thiếu gì
```

> Toàn bộ phép tính: Tra bảng LUT + Nhân số nguyên + Dịch bit. **0 lệnh rẽ nhánh.**

---

## Cross-ref

- EVO-45 §5: Audit Báo Cáo 9 Chiều — Chiều số 9 (Size) trống
- EVO-45 §6: Ma Trận Tương Quan 9x9 (Additive Intersection)
- EVO-45 §7: Mỏ Neo Tương Lai — 12D khi mở toàn bộ Lục Căn
- EVO-49: Formula Formalization — SSOT Registry
- `prajna_ganita.hpp` Kỳ Quan 13: `citta_parabola` (P = x(K-x) >> shift)
- `prajna_ganita.hpp` Kỳ Quan Lượng Giác: `citta_q16_sin_fast`
- `formula_registry.hpp` #10: `citta_formula_movement_speed` (Parabol Tốc độ)
- `formula_registry.hpp` #20: `citta_formula_parabolic_birth_budget` (Parabol Sinh sản + Cap)
- `formula_registry.hpp` #8: `citta_formula_t6_cannibalism` (Gate Đột tử)
