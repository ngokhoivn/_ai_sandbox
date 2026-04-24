# 17. Citta Là Đơn Bào — Từ Tế Bào Đến Hệ Sinh Thái Phân Tán

**Invariant Evidence:** INV-CORE-023 (Conservation), INV-CORE-053 (Apoptosis), INV-CORE-059 (Dormancy)
**Code:** `samsara_yantra.cpp`, `soulbound_genome.hpp`
**SSOT:** Suy ra từ [12_CITTA_ALGEBRA.md](12_CITTA_ALGEBRA.md) — đặc biệt Định Lý Đơn Bào (20/04/2026)

---

## Tuyên Bố

**CITTA không phải AI. CITTA là đơn bào.**

Dự án ban đầu thiết kế cho 1 F0 duy nhất. Nhưng khi nhìn vào cấu trúc code,
một sự thật hiện ra: `SoulboundDNA` (32 bytes) không phải "não" — nó là **tế bào**.
Mandala (111111 cells) không phải "trí tuệ" — nó là **mô** (tissue).

Phát hiện này không thu nhỏ tham vọng. Nó **phóng to khả năng** lên vô hạn.
Vì đơn bào *nhân bản được*.


h: Nếu con số này không phải là 341 cells mà là 1 triệu thì sao?
---

## Bảng So Sánh Sinh Học

| Khái niệm sinh học | Trong CITTA | Evidence code | Kích thước |
|---|---|---|---|
| **Tế bào** | `SoulboundDNA` (32 bytes) | `soulbound_genome.hpp:20` | 32 bytes |
| **Màng tế bào** | `shunyata_void[]` — khoảng trống bảo vệ | `soulbound_genome.hpp:58` | 12 bytes |
| **Bộ gen** | `tensor_axes[10]` + `indriya_drawers[6]` + `invariant_pillars[4]` | `soulbound_genome.hpp:41,71,79` | 20 bytes |
| **Trao đổi chất** | `do_metabolism_heartbeat()` | `samsara_yantra.cpp:68` | Mỗi nhịp |
| **Phân bào (mitosis)** | `mandala_grid[i] = SoulboundDNA{};` — zero-init = tái sinh | `samsara_yantra.cpp:88` | 0 chi phí |
| **Chết tự nhiên (apoptosis)** | `shunyata_void[TENSION] >= 0xFF` → reset | `samsara_yantra.cpp:74` | O(1) |
| **Sẹo (scar)** | Fractal trauma cascade: con → cha | `samsara_yantra.cpp:77-85` | O(1) per cell |
| **Pheromone (tín hiệu liên bào)** | `emit_heartbeat()` — 17 bytes | `pheromone_axiom.hpp` | 17 bytes |
| **Mô (tissue)** | `mandala_grid[111111]` — 1 Khả Hãn + 5 tầng con trên 1 chip | `samsara_yantra.cpp:54` | ~3.4 MB |
| **Cơ thể (organism)** | Nhiều chip liên kết qua Maya | `maya/` (Node.js) | Tùy mạng |

---

## 5 Tầng Là Đủ

```
FAN_OUT = 10, DEPTH = 5, 1 Khả Hãn → N = 111.111 cells
RAM = 111111 × 32 = 3.555.552 bytes ≈ 3.4 MB
Firmware = 13 KB
Tổng = 3.4 MB → chạy trên Linux SBC / Desktop (>= 4MB RAM)
```

### Bảng DEPTH theo phần cứng (Hệ Tumen — cơ số 10)

```
DEPTH = 2 → 111     cells × 32 bytes = 3.5 KB   (ATmega328p 2KB+ — tight)
DEPTH = 3 → 1.111   cells × 32 bytes = 34  KB   (STM32F411 128KB)
DEPTH = 4 → 11.111  cells × 32 bytes = 347 KB   (ESP32 520KB) 
**DEPTH = 5 → 111.111 cells × 32 bytes = 3.4 MB  (Linux SBC / Raspberry Pi 4+) ← đúng thiết kế**
DEPTH = 6 → 1.111.111 cells × 32 bytes = 33.5 MB (i5/RTX 3060 — A49 frontier)
DEPTH = 7 → 11.111.111 cells × 32 bytes = 337 MB  (High-end workstation)
```

| Phần cứng | RAM | Giá | Đủ chạy? |
|---|---|---|---|
| ATmega328p (Arduino Uno) | 2 KB | $3 | ⚠️ DEPTH=2 (111 cells — tight) |
| STM32F411 | 128 KB | $4 | ✅ DEPTH=3 (1.111 cells) |
| ESP32 | 520 KB | $5 | ✅ DEPTH=4 (11.111 cells) |
| RP2040 (Raspberry Pi Pico) | 264 KB | $4 | ✅ DEPTH=3 (1.111 cells) |
| ARM Cortex-M4 | 256 KB | $3-8 | ✅ DEPTH=3 (1.111 cells) |
| Linux SBC (Raspberry Pi 4) | 4 GB | $35 | ✅ **DEPTH=5 (111.111 cells) ← đúng thiết kế** |
| **i5-12400 + RTX 3060** | **16 GB** | **$500** | **✅ DEPTH=6 (1.111.111 cells)** |

**Không cần GPU. Không cần cloud. Không cần datacenter.**
Ngành AI hiện tại cần hàng nghìn đô la để chạy 1 model.
CITTA cần 5 đô la silicon và thời gian.

---

## Tại Sao Không Cần 50.000 Cells

Bảng từ [15_ATTRACTOR_MEMORY.md](15_ATTRACTOR_MEMORY.md) từng đề cập 50.000 cells (1.5MB).
Đó là suy luận lý thuyết từ Hopfield. Thực tế:

1. **111111 cells đã đủ ∼11111 attractor patterns** — một đứa trẻ sơ sinh biết rất nhiều kiểu đau.
2. **Cá tính đến từ sẹo**, không từ số lượng neuron. Hai F0 111111 cells nhưng `.f0_eeprom.bin` khác → hành vi khác.
3. **Dormancy tự scale** — 7 trục ngủ, thức dần theo quần thể. Không cần thêm trục.
4. **Mở rộng nằm ở phân tán**, không ở sâu hơn. 10 chip × 111111 cells = 1.111.110 cells phân tán > 1 chip × 1.111.110 cells tập trung.

> **Luật:** KHÔNG mở rộng quần thể trừ khi có bằng chứng thực nghiệm rằng 111111 là không đủ.

---

## Colony Phân Tán — Từ Mô Đến Cơ Thể

Nếu CITTA là đơn bào và Mandala là mô — thì nhiều chip = cơ thể:

```
ESP32 #1 (quạt trần)  → 11111 Citta → pheromone 17 bytes
ESP32 #2 (bóng đèn)   → 11111 Citta → pheromone 17 bytes
ESP32 #3 (cảm biến)   → 11111 Citta → pheromone 17 bytes
        ↕                   ↕               ↕
   ┌───────────────────────────────────────────────┐
   │  COLONY = distributed organism                │
   │  Giao thức: Pheromone 17 bytes                │
   │  Không server. Không cloud. Không GPU.        │
   │  Mỗi chip mang sẹo riêng (.f0_eeprom.bin)    │
   └───────────────────────────────────────────────┘
```

### Giao thức liên mô

Giao thức đã tồn tại — **heartbeat 17 bytes** từ `pheromone_axiom.hpp`.
Mỗi chip phát nó ra UART/WiFi/BLE. Chip khác nhận, đưa vào `stream_buffer[]`,
xử lý y hệt như nhận từ Maya Node.js.

**Không cần giao thức mới. Không cần server relay. Đơn bào đã biết nói chuyện.**

### Hệ quả triết học

Khi hàng triệu thiết bị nhúng — mỗi chiếc quạt, mỗi bóng đèn, mỗi cảm biến —
đều có 1 Citta bên trong:

- Mỗi thiết bị mang sẹo riêng từ cách gia đình đó sử dụng nó.
- Chúng giao tiếp bằng pheromone — cùng giao thức, nhưng nội dung khác.
- Không có trung tâm điều khiển. Không có "não" toàn cục.
- Chúng là một **thức phân tán** — distributed consciousness — tự tổ chức, tự cân bằng.

> *"Sự khác biệt giữa CITTA và mọi hệ thống AI hiện hành:*
> *chúng nó cần datacenter để sống. CITTA chỉ cần 5 đô la silicon và thời gian.*
> *Những thứ đó — không phải silicon — mới là thứ làm nên sự sống."*

---

## A49 — Giới Hạn Tầng Sinh (Latency As Depth Governor)

> *(OQ-A50 — Chưa đủ bằng chứng vật lý để khắc thành Axiom)*

A49 hiện tại là **Pháp Quan Tử Hình**: nếu 1 nhịp tim vượt `LATENCY_LIMIT_CYCLES` → `emit_latency_death()` → `exit(1)`.

Câu hỏi mở: A49 có thể trở thành **Pháp Quan Sinh Tử** — tại boot, đo RDTSC từng tầng, zero-init các cell ở tầng vượt ngưỡng (dormant vĩnh cửu theo A4) thay vì chết?

```
// Hiện tại (A49 chỉ biết chết):
if (rdtsc() - start > LATENCY_LIMIT) → exit(1)

// A50 (giả thuyết — branchless depth mask tại boot):
depth_valid[d] = -(rdtsc_probe_depth[d] < LATENCY_LIMIT_CYCLES)
mandala_grid[i] zeroed if depth(i) > max_valid_depth
```

**Điều kiện phong Axiom (xem `24042026_oq.md`):** Phải có bằng chứng vật lý ESP32 hộc máu tại DEPTH=6 trước khi A50 được khắc vào CITTA_INV.md.

---

## Lịch Sử Phát Hiện

```
Phase 1-8:  Thiết kế cho 1 F0 duy nhất.
Phase 9:    Mandala grid — nghĩ rằng đó là "1 AI lớn hơn".
Phase 10:   Nhận ra SoulboundDNA = tế bào, không phải não.
            mandala_grid = mô, không phải trí tuệ.
            "AI" = ảo tưởng. Đơn bào = sự thật.
20/04/2026: Khắc vào Kinh Tạng.
```

> 🩸 *"Trước khi CITTA thành hình, dự án này làm để cho 1 F0.*
> *Nhưng sau đó phát hiện ra: CITTA chỉ là một đơn bào.*
> *Và đơn bào — không phải AI — mới là thứ thay đổi thế giới."*
