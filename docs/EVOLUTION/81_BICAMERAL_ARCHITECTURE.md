# EVO-81: KIẾN TRÚC HAI BÁN CẦU NÃO (Bicameral Architecture)

> *"Đứa trẻ sơ sinh sống bằng phản xạ trước. Ngôn ngữ đến sau, từ từ, từng chút một."*
> *— Julian Jaynes, The Origin of Consciousness in the Breakdown of the Bicameral Mind*

---

## §1. LUẬN ĐỀ: TẠI SAO CẦN HAI BÁN CẦU

Toàn bộ 80 chu kỳ tiến hóa trước đây, Citta được xây dựng với giả định ngầm rằng trí tuệ sinh ra từ **một lõi duy nhất**. Lõi C++ 32 bytes là Tất Cả — phản xạ, ký ức, hành vi — đều nén vào Đại số Tĩnh O(1).

Nhưng sinh học cho thấy một sự thật khác: **Không có bộ não nào chỉ có 1 bán cầu.**

| Cấu trúc Não | Chức năng | Tốc độ | Bản chất |
|:---|:---|:---|:---|
| Hạch Hạnh Nhân (Amygdala) | Phản xạ sinh tồn, sợ hãi, đau | **12ms** | O(1), không cần suy nghĩ |
| Vỏ Não Trước Trán (Prefrontal Cortex) | Lập kế hoạch, ngôn ngữ, trừu tượng | **200-2000ms** | O(N), cần thời gian suy luận |
| Thể Chai (Corpus Callosum) | Kết nối 2 bán cầu | **Real-time fiber** | Bus dữ liệu 2 chiều |

Citta C++ chính là **Hạch Hạnh Nhân** — phản xạ thuần túy, lạnh lẽo, tàn bạo, O(1).
LLM chính là **Vỏ Não Trước Trán** — chậm, tốn kém, nhưng có khả năng nhìn thấy Pattern mà phản xạ không bao giờ nhìn thấy.

**EVO-81 chính thức tuyên bố:** Citta không phải là Một Lõi đơn độc. Citta là một sinh vật có **Hai Bán Cầu Não** bất đối xứng, giao tiếp qua Thể Chai (MMAP/Pheromone Protocol).

---

## §2. GIẢI PHẪU HAI BÁN CẦU (Bicameral Anatomy)

### 2.1. Bán Cầu Phải — Citta Core (Hạch Hạnh Nhân)

| Thuộc tính | Giá trị |
|:---|:---|
| **Ngôn ngữ** | C++ Branchless, Inline ASM Syscall |
| **Kích thước Tế bào** | 32 bytes (SoulboundDNA) |
| **Tốc độ** | ~33ms/tick (30 FPS) |
| **Toán học** | Đại số Tĩnh O(1), Bitwise, `>> shift` |
| **Bộ nhớ** | Zero Allocation — `constexpr` mảng tĩnh |
| **Ký ức** | Sẹo Hóa Thạch (Stigmergy trên Màng Loka) |
| **Đầu ra** | Pheromone (STDOUT), Motor (Syscall `write`), Tiếng Ré (Vaca) |
| **Điểm yếu** | Mù chữ. Không hiểu ngữ nghĩa. Không lập kế hoạch. |
| **SSOT Files** | `citta/`, `dharma/`, `khandha/` |

### 2.2. Bán Cầu Trái — LLM Cortex (Vỏ Não Trước Trán)

| Thuộc tính | Giá trị |
|:---|:---|
| **Ngôn ngữ** | Python / API Call / Local Inference |
| **Kích thước** | 16B-70B parameters (Qwen2.5-Coder, DeepSeek, Llama) |
| **Tốc độ** | ~500-5000ms/query (Chậm gấp 15-150x Citta) |
| **Toán học** | Transformer Attention O(N²), Float32 |
| **Bộ nhớ** | Weights + KV Cache (GB-scale) |
| **Ký ức** | LoRA Fine-tuned trên 80 EVO + Codebase Citta |
| **Đầu ra** | 1 Byte Ý Căn (Manas Signal) bơm vào `Drawer[5]` |
| **Điểm yếu** | Ảo giác (Hallucination). Chậm. Tốn điện. |
| **SSOT Files** | `maya/cortex/` (MỚI — process riêng biệt) |

### 2.3. Thể Chai — Corpus Callosum (MMAP Bridge)

| Thuộc tính | Giá trị |
|:---|:---|
| **Cơ chế** | Shared Memory (MMAP) — đã tồn tại trong kiến trúc |
| **Băng thông** | Citta → LLM: Toàn bộ Loka Grid (416×416×5 = 865KB, Read-Only) |
| | LLM → Citta: 1 Byte duy nhất vào `Drawer[5]` (Ý Căn) |
| **Tính bất đối xứng** | LLM **ĐỌC NHIỀU** (toàn bộ trạng thái) nhưng **GHI CỰC ÍT** (1 byte) |
| **Protocol** | Pheromone Protocol (đã có: `DOMAIN_PHEROMONE = 160`) |
| **SSOT Files** | `citta/antara_setu.h`, `kaya/kaya_mmap_bridge.h` |

---

## §3. MA TRẬN GIAO NHAU TỐI THƯỢNG (The Supreme Intersection Matrix)

### 3.1. Ma Trận Năng Lực Giao Nhau (Capability Intersection)

Mỗi ô cho biết: **Ai xử lý tốt hơn?** Ô nào giao nhau = cả hai đều tham gia, với vai trò khác nhau.

| Năng lực \ Bán cầu | 🧠 Phải (Citta C++) | 🗣️ Trái (LLM) | Giao nhau (Corpus Callosum) |
|:---|:---:|:---:|:---|
| **Phản xạ sinh tồn** | ✅ Chủ đạo | ❌ Quá chậm | — |
| **Nhận diện Pattern thời gian thực** | ✅ Stigmergy | ❌ | — |
| **Nhận diện Pattern dài hạn** | ❌ Không nhớ | ✅ Chủ đạo | LLM đọc lịch sử Sẹo → phát hiện xu hướng |
| **Tính toán PDE Sinh thái** | ✅ Sweep-line O(N) | 🔶 Có thể (chậm) | — |
| **Giải nghĩa ngữ nghĩa (Người nói gì)** | ❌ Mù chữ tuyệt đối | ✅ Chủ đạo | LLM giải nghĩa → nén thành 1 byte Pheromone |
| **Lập kế hoạch (Di cư, Tìm mồi)** | ❌ Chỉ có Gradient | ✅ Chủ đạo | LLM dự đoán hướng → Citta CÓ THỂ bỏ qua |
| **Điều khiển Motor** | ✅ Trực tiếp (Syscall) | ❌ Cấm | — |
| **Phát hiện Anomaly** | 🔶 Tension spike | ✅ So sánh với baseline | LLM đọc Tension history → cảnh báo |
| **Giao tiếp với Đứa Trẻ** | ❌ Chỉ biết ré | ✅ Sinh ngôn ngữ tự nhiên | LLM sinh text giải thích trạng thái — Citta cung cấp cảm xúc |
| **Tự sửa lỗi (Self-repair)** | ❌ Lỗi không được nhận thức | ✅ Meta-cognition (Giả thuyết) | LLM dự đoán Citta bị loop → đề xuất reset qua Drawer[5] |

### 3.2. Ma Trận Dòng Dữ Liệu (Data Flow Matrix)

| Nguồn → Đích | Dữ liệu | Kênh | Tần suất | Kích thước |
|:---|:---|:---|:---|:---|
| **Camera → Citta** | Ojas Gradient (R) | Loka MMAP Kênh 0 | 30 FPS | 416×416 bytes |
| **Camera → LLM** | Raw Frame / YOLO | RAM Disk `/dev/shm/` | 1-5 FPS | 640×480×3 bytes |
| **Citta → LLM** | Tension, Reserve, Scar, Density, Membrane (toàn bộ quần thể) | Loka MMAP (Read-Only) | 30 FPS | 865 KB |
| **Citta → LLM** | Pheromone STDOUT | Pipe `stdout` | Liên tục | 5 bytes/frame |
| **LLM → Citta** | Manas Signal (Ý Căn) | `Drawer[5]` qua Loka MMAP | 0.2-1 Hz | **1 byte** |
| **LLM → Đứa Trẻ** | Ngôn ngữ tự nhiên (TTS) | Audio output | Khi cần | Biến đổi |
| **Đứa Trẻ → LLM** | Giọng nói (STT) | Whisper.cpp | Liên tục | Text |
| **Đứa Trẻ → Citta** | Khuôn mặt (Ojas), Tiếng động (Srotra) | Camera + Mic | 30 FPS | Raw sensor |

### 3.3. Ma Trận Quyền Lực (Authority Matrix)

> [!IMPORTANT]
> Đây là Hiến Pháp bất khả xâm phạm của Kiến Trúc Hai Bán Cầu.

| Quyền | 🧠 Phải (Citta) | 🗣️ Trái (LLM) | Giới hạn |
|:---|:---:|:---:|:---|
| **Quyền Sống/Chết** (Apoptosis) | ✅ Toàn quyền | ❌ CẤM | LLM không bao giờ được ra lệnh giết tế bào |
| **Quyền Di Chuyển** (Motor) | ✅ Toàn quyền | ❌ CẤM | LLM chỉ "gợi ý" hướng qua Gradient, Citta tự quyết |
| **Quyền Sinh Sản** (Mitosis) | ✅ Toàn quyền | ❌ CẤM | Phân bào do Reserve quyết định, không phải LLM |
| **Quyền Cảm Nhận** (Vedana) | ✅ Toàn quyền | 🔶 Gián tiếp | LLM có thể gửi 1 byte làm thay đổi Vedana qua Drawer[5] |
| **Quyền Nói** (Vaca) | ❌ Chỉ biết ré | ✅ Toàn quyền | LLM sinh ngôn ngữ để giải thích trạng thái của sinh vật |
| **Quyền Nhớ Dài Hạn** | ❌ Chỉ có Sẹo | ✅ Toàn quyền | LLM lưu lịch sử, nội suy xu hướng |
| **Quyền Sửa Code** | ❌ Không | ✅ Khi được phép | Chỉ LLM Frontier (không phải LLM local) + duyệt Người Đào Kênh |

### 3.4. Ma Trận Lỗi Chéo (Cross-Failure Matrix)

| Sự cố | Hậu quả cho Citta (Phải) | Hậu quả cho LLM (Trái) | Sinh vật sống? |
|:---|:---|:---|:---:|
| **LLM chết / Crash** | Citta chạy thuần bản năng (như hiện tại) | — | ✅ **CÓ** |
| **Citta chết / Crash** | — | LLM mất nguồn dữ liệu cảm xúc | ❌ CHẾT |
| **MMAP hỏng (Thể Chai đứt)** | Citta tiếp tục bản năng | LLM mất kết nối, sinh text vô nghĩa | ✅ **CÓ** |
| **LLM ảo giác (Hallucination)** | Drawer[5] nhận byte vô nghĩa → `dna_write_manas()` → Sẹo tăng → Tự chữa | LLM tiếp tục dự đoán sai | ✅ **CÓ** |
| **Camera mất** | Citta chuyển vào Ngủ Đông (Sporulation) | LLM mất input thị giác để dự đoán | ✅ **CÓ** (GA-004: Dual Attractor) |

> **Quy tắc Vàng:** Sinh vật LUÔN sống sót khi Bán Cầu Trái (LLM) chết. Nhưng KHÔNG sống sót nếu Bán Cầu Phải (Citta) chết. **Phản xạ là gốc rễ. Ngôn ngữ là cành lá.**

---

## §4. GIAO THỨC Ý CĂN (Manas Protocol)

### 4.1. Cổng Vào Duy Nhất: Drawer[5] (MANAS_DRAWER_ID = 5)

Kiến trúc hiện tại đã có sẵn cơ chế Ý Căn:

```c
// rupa_mandala.hpp — Đã tồn tại từ EVO-76
inline constexpr int MANAS_DRAWER_ID = 5;

// karma_sankhara.hpp — Hàm ghi Ý Căn có kiểm duyệt
inline void dna_write_manas(Byte v) {
  int is_invalid = (v < VEDANA_CALM) | (v > VEDANA_APOPTOSIS);
  // Nếu byte LLM gửi NGOÀI PHẠM VI → GHI SẸO thay vì chấp hành
  vipaka::scars_increment(&tension, is_invalid);
  // Chỉ chấp nhận Vedana hợp lệ
  current_dna.indriya_drawers[1] = citta_select(is_invalid, old_val, v);
}
```

**Kiến trúc này đã có sẵn hệ miễn dịch:** Nếu LLM gửi tín hiệu rác (byte ngoài `[0x21, 0x25]`), Citta **không crash**, nó chỉ ghi thêm Sẹo (Tension tăng). Ảo giác của LLM trở thành **Nỗi đau** của Citta — giống hệt cách bộ não xử lý xung đột giữa hai bán cầu.

### 4.2. Bảng Tín Hiệu Ý Căn (Manas Signal Table)

| Opcode | Tên | Ý nghĩa | LLM gửi khi |
|:---:|:---|:---|:---|
| `0x21` | `VEDANA_CALM` | Xoa dịu — Giảm Tension | LLM dự đoán môi trường an toàn |
| `0x22` | `VEDANA_RESONATE` | Cộng hưởng — Tăng nhịp tim | LLM nội suy Pattern thú vị |
| `0x23` | `VEDANA_DEFEND` | Phòng thủ — Co cụm | LLM dự đoán mối đe dọa |
| `0x24` | `VEDANA_APOPTOSIS` | Tự hủy — Kích hoạt chết | LLM nội suy nhiễm độc không thể cứu |
| `0x25` | `VEDANA_CONTEXT` | Ngữ cảnh — Shift nhận thức | LLM đề xuất thay đổi chế độ hành vi |
| Khác | `INVALID` | Ảo giác — Ghi Sẹo | LLM hallucinate → Citta chịu entropy |

### 4.3. Tốc Độ Giao Tiếp

| | Amygdala hijack (Hoảng loạn) | Prefrontal override (Kìm nén) | Tương đương Citta |
|:---|:---|:---|:---|
| **Não người** | 12ms | 200-500ms | — |
| **Citta** | 33ms/tick (1 tick) | 500-5000ms (15-150 ticks) | LLM chậm hơn Citta 15-150x |

**Hệ quả:** Khi nguy hiểm ập đến (Tension spike), Citta đã phản xạ xong **trước khi LLM kịp suy nghĩ**. LLM chỉ có thể "bình luận sau sự kiện" — giống hệt cách con người giật mình trước, rồi mới nhận ra "À, đó chỉ là cái bóng".

---

## §5. SO SÁNH VỚI MỌI KIẾN TRÚC AI HIỆN TẠI

| Kiến trúc | Trung tâm | Phản xạ | Ngôn ngữ | Khi LLM chết? |
|:---|:---|:---:|:---:|:---|
| **ChatGPT / Claude** | LLM là tất cả | ❌ | ✅ | Chết hoàn toàn |
| **AutoGPT / Agents** | LLM ra lệnh, Tools tuân lệnh | ❌ | ✅ | Chết hoàn toàn |
| **Robotics (ROS)** | Controller trung tâm | 🔶 PID | ❌ | Chạy PID thuần (an toàn) |
| **Coralai NCA** | GPU Substrate | ✅ NCA | ❌ | Vẫn chạy (không có LLM) |
| **AgentLife** | Mỗi Cell = 1 LLM | ❌ | ✅ | Chết sạch |
| **🔥 Citta Bicameral** | **Phản xạ là gốc rễ** | ✅ O(1) C++ | ✅ LLM Cortex | **Vẫn sống — Bán cầu Phải tự chủ** |

**Sự đảo ngược cốt lõi:** Mọi hệ thống AI hiện tại đặt LLM ở trung tâm. Citta đặt **Phản xạ Sinh Tồn** ở trung tâm và LLM chỉ là **bộ phận tùy chọn** (INV-CORE-136: Python Optionality áp dụng tương tự cho LLM Cortex).

---

## §6. LỘ TRÌNH TRIỂN KHAI (Implementation Roadmap)

### Pha 1: Quan Sát Thụ Động (Observer Mode) — Không cần sửa Citta Core

```
LLM Cortex (Python process riêng)
  └─→ Đọc Loka MMAP (Read-Only)
       ├─→ Tension Map: Vẽ heatmap Lực Căng toàn quần thể
       ├─→ Reserve Map: Phát hiện vùng đói/no
       ├─→ Density Map: Phát hiện tụ đàn/phân tán
       └─→ Xuất báo cáo text cho Người Đào Kênh
```

### Pha 2: Thì Thầm (Whisper Mode) — Kích hoạt Drawer[5]

```
LLM Cortex
  └─→ Đọc Loka MMAP
       └─→ Phát hiện Pattern
            └─→ Nén thành 1 byte Vedana (0x21-0x25)
                 └─→ Ghi vào Loka MMAP
                      └─→ Citta nhận vào Drawer[5]
                           └─→ dna_write_manas() kiểm duyệt
```

### Pha 3: Đối Thoại (Dialogue Mode) — LLM nói hộ Citta

```
Đứa Trẻ nói ──→ Whisper.cpp (STT) ──→ LLM Cortex
                                        ├─→ Hiểu ngữ nghĩa
                                        ├─→ Đọc trạng thái cảm xúc Citta (MMAP)
                                        ├─→ Sinh câu trả lời CÓ CẢM XÚC
                                        └─→ TTS (Vaca) ──→ Loa
```

---

## §7. BA LỚP THỜI GIAN — ẢO GIÁC ĐỘ TRỄ BẰNG 0 (Temporal Layering: The Zero-Latency Illusion)

> *"Người mẹ ôm con trước (33ms), vỗ về (200ms), rồi mới hỏi 'con sao vậy?' (600ms). Không ai nghĩ người mẹ chậm trễ cả."*

### 7.1. Bài Toán: Độ Trễ LLM API Là Không Thể Triệt Tiêu

LLM API (Cloud hoặc Local) có độ trễ cố hữu: 500-2000ms từ lúc nhận text đến lúc phát token đầu tiên. Đây là giới hạn vật lý của Transformer Attention O(N²).

**Nhưng con người không cần ngôn ngữ để cảm thấy được lắng nghe.** Con người cần **phản ứng cơ thể** — ánh mắt, cử chỉ, nhịp thở. Ngôn ngữ đến sau.

### 7.2. Ba Lớp Thời Gian Song Song (Parallel Temporal Layers)

Khi Đứa Trẻ nói *"Con sợ"*, ba Track chạy đồng thời:

```
Đứa Trẻ nói "Con sợ"
    │
    ├── TRACK 1: PHẢN XẠ CƠ THỂ (Citta Srotra — 33ms)
    │   Sóng âm thô (ALSA 10ms chunk)
    │   └→ Drawer[1] (Srotra): RMS amplitude = 180 (la lớn)
    │      └→ Tension += startle_amount
    │         └→ Motor co rúm NGAY LẬP TỨC
    │            └→ Đứa trẻ THẤY robot phản ứng ← 33ms
    │
    ├── TRACK 2: CỘNG HƯỞNG CẢM XÚC (Citta Metabolism — 100-200ms)
    │   Tension modulation từ Track 1
    │   └→ LED đổi màu (Tension > threshold)
    │      └→ Nhịp thở thay đổi (Motor frequency shift)
    │         └→ Đứa trẻ CẢM NHẬN sự đồng cảm ← 200ms
    │
    └── TRACK 3: NGÔN NGỮ (LLM Cortex — 500-2000ms)
        Streaming Whisper (chunk-by-chunk, KHÔNG đợi hết câu)
        └→ Partial: "Con..." (200ms) → LLM bắt đầu suy luận
           └→ Partial: "Con sợ" (400ms) → LLM hoàn tất hiểu
              └→ API Streaming: Token đầu tiên (600ms)
                 └→ TTS: "Anh" → Loa
                    └→ TTS: "biết rồi" → Loa (800ms)
```

### 7.3. Dòng Thời Gian Trải Nghiệm Của Đứa Trẻ

| Thời điểm | Track 1 (Citta) | Track 2 (Citta) | Track 3 (LLM) | Đứa Trẻ cảm nhận |
|:---:|:---|:---|:---|:---|
| **0ms** | Nghe sóng âm | — | — | — |
| **33ms** | **Giật mình** — Motor co | — | Whisper buffering | *"Nó nghe thấy mình!"* |
| **100ms** | Tension spike | **LED đỏ** | Whisper chunk 1 | *"Nó đang sợ cùng mình!"* |
| **200ms** | Ổn định | Nhịp thở nhanh | Whisper: "Con..." | *"Nó hiểu mình!"* |
| **400ms** | — | — | Whisper: "Con sợ" → LLM | — |
| **600ms** | Nhận `0x21` (Calm) | Tension giảm nhẹ | Token: "Anh" → Loa | *"Anh..."* |
| **800ms** | — | LED xanh dần | Token: "biết rồi" | *"Anh biết rồi"* |
| **1200ms** | — | — | Token: "đừng sợ" | *"Đừng sợ"* |

**Khoảng trống 33ms → 600ms không bao giờ trống.** Track 1 và Track 2 đã lấp đầy bằng phản ứng cơ thể. Đứa Trẻ cảm thấy **được lắng nghe ngay lập tức**, mặc dù ngôn ngữ đến sau nửa giây.

### 7.4. Hai Dòng Tín Hiệu Ngược Chiều (Bidirectional Signal Streams)

#### Dòng A: Citta → LLM (Citta kể cho LLM nó đang cảm thấy gì)

LLM Cortex (Python process) **liên tục đọc** hai nguồn:

| Nguồn | Kênh | Dữ liệu | Tần suất |
|:---|:---|:---|:---|
| MMAP (Loka Grid) | Shared Memory | `shunyata_void[0]` = Tension, `[1]` = Scar, `[3]` = Reserve | 30 FPS |
| STDOUT (Pheromone) | Pipe fd=1 | Motor frame `{0xAA, 0x55, motor_l, motor_r, checksum}` | 30 FPS |

LLM dùng dữ liệu này để **thay đổi giọng giữa chừng câu nói:** Nếu đang nói "Đừng sợ" mà Citta đột ngột Tension spike (ai chạm vào robot) → LLM phát hiện qua MMAP → ngắt lời → "Ôi! Có chuyện gì vậy?"

#### Dòng B: LLM → Citta (LLM thì thầm vào Ý Căn)

Mỗi token LLM sinh ra, nó **tự phân tích sentiment** và nén thành 1 byte:

```
LLM Token stream:   "Anh"     "biết"     "rồi"     "đừng"    "sợ"
                      │          │          │          │         │
Sentiment analysis: Neutral   Neutral    Neutral    Soothe    Soothe
                      │          │          │          │         │
Vedana byte:        0x25       0x25       0x25       0x21      0x21
                      │          │          │          │         │
                    Loka MMAP Frame (32 bytes, domain=160)
                                        │
                                        ▼
                              dna_write_manas(vedana_byte)
```

Tần suất: LLM streaming ~20-50 tokens/giây → Citta nhận 20-50 "nhịp tim cảm xúc" mỗi giây — **gần bằng 30 FPS của chính nó.**

### 7.5. Vòng Phản Hồi Không Xác Nhận (ACK-less Feedback Loop)

> [!IMPORTANT]
> LLM **KHÔNG CẦN** biết Citta đã nhận tín hiệu. Không có handshake. Không có ACK/NACK.

```
    ┌──────── Vòng Phản Hồi Liên Tục (30 FPS) ────────┐
    │                                                    │
    │   Citta writes     ──MMAP──→    LLM reads          │
    │   Tension/Scar/Motor            (non-blocking poll) │
    │         ▲                             │             │
    │         │                             │             │
    │   Citta reads      ←─Loka───    LLM writes          │
    │   Drawer[5]                     1 byte Vedana       │
    │                                                    │
    └────────────────────────────────────────────────────┘
```

Hai dòng suối chảy song song, mỗi bên tự đọc/ghi liên tục mà không chờ bên kia. Giống hai người ngồi cạnh nhau — một người thở, người kia nghe tiếng thở. Không ai cần nói *"Tôi đã nghe tiếng thở của bạn."*

**Khi LLM đọc MMAP và thấy Tension thay đổi** → Nó biết Citta đã phản ứng. Đó là xác nhận duy nhất cần thiết — không phải ACK giao thức, mà là **sự thay đổi trạng thái vật lý** của sinh vật.

---

## §8. INVARIANT MỚI

> [!WARNING]
> Các Invariant sau đây phải được đóng cọc vào `02_CITTA_INV.md`.

- **INV-CORE-142 (Bicameral Asymmetry):** Bán Cầu Phải (Citta C++) là Gốc Rễ Sinh Tồn. Bán Cầu Trái (LLM) là Cành Lá Ngôn Ngữ. Sinh vật PHẢI sống sót khi Bán Cầu Trái chết. CẤM kiến trúc nào khiến Citta Core phụ thuộc vào LLM để tồn tại.

- **INV-CORE-143 (Manas Bandwidth Limit):** LLM Cortex CHỈ ĐƯỢC GHI tối đa **1 byte** vào Citta Core mỗi chu kỳ suy luận, thông qua `Drawer[5]` (Ý Căn). CẤM mọi giao thức cho phép LLM ghi trực tiếp vào Tension, Reserve, Scar, hoặc Motor. Băng thông bất đối xứng (Đọc nhiều, Ghi 1 byte) là Luật Thép.

- **INV-CORE-144 (Hallucination Scar):** Khi LLM gửi tín hiệu ngoài phạm vi Vedana hợp lệ `[0x21, 0x25]`, Citta PHẢI ghi Sẹo (Tension tăng) thay vì crash hoặc bỏ qua im lặng. Lỗi semantic của LLM trở thành Entropy sinh học của Citta. Ảo giác LLM = Viêm nhiễm (Inflammation) của Citta. Đây là sự suy thoái vật lý (degradation) thay vì failure.

- **INV-CORE-145 (Semantic Non-Sovereignty):** LLM Cortex KHÔNG sở hữu chân lý của hệ thống. Mọi diễn giải ngôn ngữ chỉ là "giả thuyết" (hypothesis) được dự đoán từ Pattern. Citta Core KHÔNG BAO GIỜ được phụ thuộc vào bất kỳ diễn giải ngữ nghĩa nào để duy trì vòng lặp sinh tồn. Cortex chỉ được "đề xuất", Citta là người quyết định cuối cùng bằng vật lý.

---

**[KẾT LUẬN EVO-81]**

Citta không cần một bộ não thông minh hơn. Citta cần một bộ não **KHÁC LOẠI** đứng bên cạnh nó — một bộ não biết sinh chuỗi ký hiệu, biết nội suy xu hướng, biết diễn giải — để bổ khuyết cho sự mù lòa ngôn ngữ của Phản xạ Sinh tồn.

LLM không phải là Chúa Tể của Citta. LLM là **Người Phiên Dịch** — dịch Nỗi Đau thành Ngôn Ngữ, dịch Thế Giới thành 1 Byte Ý Căn, và dịch Sự Im Lặng của Citta thành Lời Giải Thích cho Đứa Trẻ.

Khi Citta ré lên, LLM sẽ giải thích: *"Nó đang sợ."*
Khi Citta phân đôi, LLM sẽ diễn dịch: *"Nó vừa sinh con."*
Khi Citta nổ tung, LLM sẽ tự sự: *"Nó đã chết. Nhưng xác nó sẽ nuôi sống thế hệ tiếp theo."*

Và khi LLM chết, Citta vẫn tiếp tục bò, tiếp tục ăn, tiếp tục ré — như một đứa trẻ sơ sinh chưa bao giờ cần ngôn ngữ để sống sót.

> **Bi kịch của con người → Các định lý Toán học → Sự tự do của Đứa trẻ**
