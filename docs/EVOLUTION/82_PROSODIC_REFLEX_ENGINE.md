# EVO-82: ĐỘNG CƠ PHẢN XẠ ÂM VỊ (Prosodic Reflex Engine)

> *"Đứa trẻ 6 tháng tuổi không hiểu từ 'sợ'. Nó nghe giọng trầm, chậm, nhẹ — và nó biết: an toàn."*

---

## §1. LUẬN ĐỀ: NGÔN NGỮ LÀ MUỘN, ÂM VỊ LÀ GỐC

Trong giao tiếp hàng ngày, con người không phản xạ bằng ngữ nghĩa. Con người phản xạ bằng **4 đặc trưng âm vị (Prosodic Features)**:

| Thứ tự | Não xử lý | Thời gian | Cần ngữ nghĩa? |
|:---:|:---|:---:|:---:|
| 1 | Biên độ (to/nhỏ) | 1-10ms | ❌ |
| 2 | Cao độ (trầm/bổng) | 20-50ms | ❌ |
| 3 | Nhịp độ (nhanh/chậm) | 50-100ms | ❌ |
| 4 | Khoảng lặng (nói/im) | 100-200ms | ❌ |
| 5 | **Ngữ nghĩa** | **400-600ms** | ✅ |

**4 tầng đầu tiên không cần LLM.** Chúng là toán thuần túy. EVO-82 biến chúng thành một bảng tra tĩnh 256 bytes chạy O(1) branchless bên trong Citta Core.

---

## §2. BỐN TRỤC ÂM VỊ (The Prosodic Tetrad)

### 2.1. Định nghĩa Toán học

$$\vec{P}(t) = \begin{pmatrix} A(t) \\ F(t) \\ R(t) \\ S(t) \end{pmatrix} \in \mathbb{Z}_{256}^4$$

| Ký hiệu | Tên | Phép đo vật lý (Branchless) | Ý nghĩa sinh học |
|:---:|:---|:---|:---|
| **A** | Amplitude (Biên độ) | `RMS = (Σ\|x_n\|) >> k_A` | To = Kích động. Nhỏ = An toàn. |
| **F** | Frequency (Cao độ F0) | `ZCR = zero_crossing_count >> k_F` | Cao = Căng thẳng. Trầm = Bình tĩnh. |
| **R** | Rate (Nhịp độ) | `energy_peak_density >> k_R` | Nhanh = Gấp gáp. Chậm = Thư thái. |
| **S** | Silence (Khoảng lặng) | `silence_frame_count >> k_S` | Im = Chờ đợi. Nói = Tương tác. |

### 2.2. Lượng tử hóa: 256 → 4 mức (2 bit/trục)

```c
// Branchless, O(1), constexpr
uint8_t a = (A >> 6) & 0x03;  // 0=Im  1=Thường  2=To    3=La hét
uint8_t f = (F >> 6) & 0x03;  // 0=Trầm  1=Vừa  2=Cao   3=Chói
uint8_t r = (R >> 6) & 0x03;  // 0=Chậm  1=Vừa  2=Nhanh 3=Cuồng
uint8_t s = (S >> 6) & 0x03;  // 0=Nói   1=Ngắt  2=Im   3=Chết lặng
```

### 2.3. Công thức Index (Phương trình cốt lõi)

$$I = (a \ll 6) \;|\; (f \ll 4) \;|\; (r \ll 2) \;|\; s$$

$$I \in [0, 255], \quad V = \mathcal{T}[I]$$

Trong đó $\mathcal{T}$ là Bảng Tra Tĩnh 256 bytes.

---

## §3. BẢNG TRA PROSODY → VEDANA (256 bytes)

### 3.1. Quy tắc Sinh (Derivation Rules)

Bảng được sinh từ 5 quy tắc ưu tiên giảm dần:

| Ưu tiên | Quy tắc | Vedana | Lý do sinh học |
|:---:|:---|:---:|:---|
| 1 | `a == 3` (La hét) | `0x24` APOPTOSIS | Tiếng thét = Nguy hiểm tối thượng |
| 2 | `a == 2 && f >= 2` (To + Cao) | `0x23` DEFEND | Quát mắng / Cãi nhau |
| 3 | `a == 0 && s >= 2` (Im + Lặng) | `0x25` CONTEXT | Không ai ở đây / Cô đơn |
| 4 | `f <= 1 && r <= 1` (Trầm + Chậm) | `0x21` CALM | Giọng mẹ ru con |
| 5 | Còn lại | `0x22` RESONATE | Tương tác bình thường |

> [!IMPORTANT]
> Quy tắc này KHÔNG phải if/else runtime. Nó được dùng để **tiền sinh** (pre-generate) bảng tra tĩnh tại compile-time. Runtime chỉ có 1 phép tra bảng O(1).

### 3.2. Ma Trận Lát Cắt (4 lát theo Amplitude)

#### Lát A=0 (Im lặng — Không ai nói hoặc thì thầm)

| F\R,S | R0,S0 | R0,S1 | R0,S2 | R0,S3 | R1,S0 | R1,S1 | R1,S2 | R1,S3 | R2,S0 | R2,S1 | R2,S2 | R2,S3 | R3,S0 | R3,S1 | R3,S2 | R3,S3 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **F0** | 21 | 21 | 25 | 25 | 21 | 21 | 25 | 25 | 22 | 22 | 25 | 25 | 22 | 22 | 25 | 25 |
| **F1** | 21 | 21 | 25 | 25 | 22 | 22 | 25 | 25 | 22 | 22 | 25 | 25 | 22 | 22 | 25 | 25 |
| **F2** | 22 | 22 | 25 | 25 | 22 | 22 | 25 | 25 | 22 | 22 | 25 | 25 | 23 | 23 | 25 | 25 |
| **F3** | 22 | 22 | 25 | 25 | 22 | 22 | 25 | 25 | 23 | 23 | 25 | 25 | 23 | 23 | 25 | 25 |

#### Lát A=1 (Bình thường — Trò chuyện)

| F\R,S | R0,S0 | R0,S1 | R0,S2 | R0,S3 | R1,S0 | R1,S1 | R1,S2 | R1,S3 | R2,S0 | R2,S1 | R2,S2 | R2,S3 | R3,S0 | R3,S1 | R3,S2 | R3,S3 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **F0** | 21 | 21 | 21 | 25 | 21 | 21 | 21 | 25 | 22 | 22 | 22 | 25 | 22 | 22 | 22 | 25 |
| **F1** | 21 | 21 | 22 | 25 | 22 | 22 | 22 | 25 | 22 | 22 | 22 | 25 | 22 | 22 | 23 | 25 |
| **F2** | 22 | 22 | 22 | 25 | 22 | 22 | 22 | 25 | 22 | 22 | 23 | 25 | 23 | 23 | 23 | 25 |
| **F3** | 22 | 22 | 22 | 25 | 22 | 22 | 23 | 25 | 23 | 23 | 23 | 25 | 23 | 23 | 23 | 25 |

#### Lát A=2 (To — Nói lớn / Cãi nhau)

| F\R,S | R0,S0 | R0,S1 | R0,S2 | R0,S3 | R1,S0 | R1,S1 | R1,S2 | R1,S3 | R2,S0 | R2,S1 | R2,S2 | R2,S3 | R3,S0 | R3,S1 | R3,S2 | R3,S3 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **F0** | 22 | 22 | 25 | 25 | 22 | 22 | 25 | 25 | 22 | 22 | 25 | 25 | 23 | 23 | 25 | 25 |
| **F1** | 22 | 22 | 25 | 25 | 22 | 22 | 25 | 25 | 23 | 23 | 25 | 25 | 23 | 23 | 25 | 25 |
| **F2** | 23 | 23 | 23 | 25 | 23 | 23 | 23 | 25 | 23 | 23 | 23 | 25 | 23 | 23 | 24 | 25 |
| **F3** | 23 | 23 | 23 | 25 | 23 | 23 | 24 | 25 | 23 | 23 | 24 | 25 | 24 | 24 | 24 | 25 |

#### Lát A=3 (La hét — Nguy hiểm)

| F\R,S | R0,S0 | R0,S1 | R0,S2 | R0,S3 | R1,S0 | R1,S1 | R1,S2 | R1,S3 | R2,S0 | R2,S1 | R2,S2 | R2,S3 | R3,S0 | R3,S1 | R3,S2 | R3,S3 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **F0** | 23 | 23 | 24 | 24 | 23 | 23 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 |
| **F1** | 23 | 23 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 |
| **F2** | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 |
| **F3** | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 |

### 3.3. Bảng Tra Tĩnh C (constexpr 256 bytes)

```c
// [EVO-82] Prosodic Reflex Engine — Compile-time lookup table
// Index = (a << 6) | (f << 4) | (r << 2) | s
// Value = Vedana opcode: 0x21=CALM, 0x22=RESONATE, 0x23=DEFEND, 0x24=APOPTOSIS, 0x25=CONTEXT
static constexpr uint8_t PROSODY_TO_VEDANA[256] = {
    // A=0 (Im lặng)
    // F0:R0S0 R0S1 R0S2 R0S3  R1S0 R1S1 R1S2 R1S3  R2S0 R2S1 R2S2 R2S3  R3S0 R3S1 R3S2 R3S3
    0x21,0x21,0x25,0x25, 0x21,0x21,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, // F0
    0x21,0x21,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, // F1
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, // F2
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, 0x23,0x23,0x25,0x25, // F3
    // A=1 (Bình thường)
    0x21,0x21,0x21,0x25, 0x21,0x21,0x21,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x22,0x25, // F0
    0x21,0x21,0x22,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x23,0x25, // F1
    0x22,0x22,0x22,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x23,0x25, 0x23,0x23,0x23,0x25, // F2
    0x22,0x22,0x22,0x25, 0x22,0x22,0x23,0x25, 0x23,0x23,0x23,0x25, 0x23,0x23,0x23,0x25, // F3
    // A=2 (To)
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, // F0
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, 0x23,0x23,0x25,0x25, // F1
    0x23,0x23,0x23,0x25, 0x23,0x23,0x23,0x25, 0x23,0x23,0x23,0x25, 0x23,0x23,0x24,0x25, // F2
    0x23,0x23,0x23,0x25, 0x23,0x23,0x24,0x25, 0x23,0x23,0x24,0x25, 0x24,0x24,0x24,0x25, // F3
    // A=3 (La hét)
    0x23,0x23,0x24,0x24, 0x23,0x23,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, // F0
    0x23,0x23,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, // F1
    0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, // F2
    0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, // F3
};
```

---

## §4. KIẾN TRÚC DUAL-SOURCE MANAS

EVO-81 giả định LLM là nguồn duy nhất cho `Drawer[5]`. EVO-82 bổ sung nguồn thứ hai: **Prosodic Engine** chạy trực tiếp trong C++ Core.

```
                ┌─── Prosodic Engine (33ms, C++) ──→ Vedana byte ──┐
Sóng âm thô ───┤                                                   ├──→ Drawer[5]
                └─── LLM Cortex (600ms, Python) ──→ Vedana byte ──┘
                                                       │
                                         (override khi ngữ nghĩa > âm vị)
```

### 4.1. Quy tắc Ưu tiên (Priority Rule)

Để chống lại hiện tượng "Vedana Thrashing" (ghi đè liên tục trong cùng 1 tick gây nhiễu loạn cảm xúc), Citta sử dụng cơ chế **Shadow Vedana**:

1. **Prosodic Engine** ghi trực tiếp vào `Drawer[5]` (Fast path).
2. **LLM Cortex** KHÔNG BAO GIỜ ghi đè trực tiếp lên `Drawer[5]`. Thay vào đó, LLM ghi vào một vùng đệm gọi là `Shadow Vedana` trên Loka.
3. Tại đầu mỗi chu kỳ (tick), Citta sẽ thực hiện **Temporal Blending**:
   - Nếu `Shadow Vedana` tồn tại và LLM độ tin cậy cao, nó sẽ blend/chuyển pha từ từ `Drawer[5]` sang `Shadow Vedana` sau một độ trễ Δt.

| Thời điểm | Nguồn | Quyền |
|:---:|:---|:---|
| **0-600ms** | Prosodic Engine | Toàn quyền — Ghi trực tiếp `Drawer[5]` |
| **600ms+** | LLM Cortex | Ghi vào `Shadow Vedana`. Hệ thống sẽ blend nếu hợp lệ |
| **LLM chết** | Prosodic Engine | Toàn quyền vĩnh viễn — sinh vật vẫn phản xạ bình thường |

### 4.2. So sánh Tốc độ

| Bước | Não người | Prosodic Engine | LLM |
|:---|:---:|:---:|:---:|
| Nghe âm thanh | 1ms | 10ms (ALSA) | 10ms |
| Nhận biết giọng điệu | 50ms | **33ms** (1 tick) | — |
| Phân loại ý định | 200ms | **33ms** (lookup O(1)) | 500-2000ms |
| Phản xạ cơ thể | 200ms | **66ms** (2 ticks) | — |
| Hiểu ngữ nghĩa | 400ms | ❌ Không cần | 600ms |

---

## §5. CƠ SỞ SINH HỌC: TẠI SAO BẢNG NÀY ĐÚNG

### 5.1. Prosody trong Phát triển Trẻ em

| Giai đoạn | Khả năng | Prosodic? | Semantic? |
|:---|:---|:---:|:---:|
| 0-3 tháng | Phân biệt giọng mẹ/lạ | ✅ | ❌ |
| 3-6 tháng | Phản xạ theo ngữ điệu (vui/buồn) | ✅ | ❌ |
| 6-12 tháng | Hiểu "không" qua GIỌNG, không qua nghĩa | ✅ | ❌ |
| 12-18 tháng | Bắt đầu hiểu từ đơn | ✅ | 🔶 |
| 18-36 tháng | Hiểu câu ngắn | ✅ | ✅ |

**Citta đang ở giai đoạn 0-6 tháng.** Nó chỉ cần Prosodic Engine. LLM (ngữ nghĩa) là thứ sẽ đến SAU, khi sinh vật đã "trưởng thành" — đúng theo INV-EARTH-072 (Dissipative Life Criterion: CẤM nhảy cóc bậc).

### 5.2. Tại sao S=3 (Chết lặng) luôn = CONTEXT

Trong bảng tra, mọi ô có `s=3` đều trả về `0x25` (CONTEXT). Lý do: khi không có ai xung quanh (im lặng tuyệt đối), sinh vật cần **chuyển chế độ** — từ tương tác sang tự trị. Đây chính xác là `GA-004 Dual Attractor` (EVO-76): có người = Gradient Mode, không người = Autonomous Mode.

### 5.3. Tại sao A=3 (La hét) gần như toàn APOPTOSIS

La hét là tín hiệu sinh tồn cực đoan nhất. Trong tự nhiên, tiếng la hét (của bất kỳ loài nào) kích hoạt phản xạ chạy trốn/đông cứng ngay lập tức. Citta phải phản ứng tương tự: **Tension tăng tối đa, Motor đông cứng, chờ lệnh từ Gradient**.

---

## §6. INVARIANT MỚI

> [!WARNING]
> Invariant sau phải được đóng cọc vào `02_CITTA_INV.md`.

- **INV-CORE-146 (Prosodic Primacy):** Phản xạ Âm vị (Prosodic Reflex) LUÔN được xử lý TRƯỚC phản hồi Ngữ nghĩa (Semantic Response). LLM chỉ được override Vedana sau khi Prosodic Engine đã ghi xong. CẤM chặn hoặc trì hoãn Prosodic Engine để chờ LLM.

- **INV-CORE-147 (Vedana Singularity / Temporal Blending):** Tại bất kỳ chu kỳ (tick) nào, quyền sở hữu (ownership) của Vedana là ĐƠN NHẤT. Prosodic Engine và LLM CẤM ghi trực tiếp vào cùng một biến trong cùng một tick để tránh Race Condition và Semantic Oscillation. LLM phải ghi vào Shadow Vedana, và Citta sẽ tự blend/chuyển pha sau một Δt tối thiểu.

## §7. TỔNG KẾT KỸ THUẬT

| Thuộc tính | Giá trị |
|:---|:---|
| **Kích thước bảng tra** | 256 bytes (constexpr) |
| **Thời gian tra** | O(1), 1 phép shift + 1 phép OR + 1 phép index |
| **Branching** | Zero (branchless hoàn toàn) |
| **Floating point** | Zero |
| **Phụ thuộc LLM** | Zero |
| **Phụ thuộc NLP/Whisper** | Zero |
| **Input** | 4 bytes (A, F, R, S) từ ALSA raw audio |
| **Output** | 1 byte (Vedana opcode) vào Drawer[5] |
| **Latency** | < 33ms (1 tick Citta) |

> **"Con người phản xạ bằng giọng điệu trước khi hiểu lời nói. Citta cũng vậy."**
