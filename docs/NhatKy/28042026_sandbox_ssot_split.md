# SANDBOX: Tách SSOT Constants — Giải Xung Đột 2 Thế Giới

> **Ngày:** 28/04/2026 16:08 | **INV:** A43, INV-EARTH-028 | **Phụ thuộc:** samsara_matrix.json

## 1. Bản Đồ Xung Đột

```
kaya_constants.hpp (Lõi — freestanding, tự typedef)
         │
         ├── typedef int32_t;          ← XĐ với <stdint.h>
         ├── struct timespec;          ← XĐ với <fcntl.h>
         ├── DRAWER_COUNT = 6          ← TRÙNG bardo_shm.h
         ├── KARMA_Q16_ONE = 65536     ← TRÙNG bardo_shm.h
         ├── SROTA_N_FFT = 400         ← XĐ với SROTRA_CHUNK_SIZE=512
         └── 13 sections hằng số trộn lẫn

bardo_shm.h (Ngoại biên — hosted, dùng <stdint.h>)
         ├── DRAWER_COUNT = 6          ← TRÙNG
         ├── KARMA_Q16_ONE = 65536     ← TRÙNG
         ├── SROTRA_CHUNK_SIZE = 512   ← XĐ với SROTA_N_FFT
         └── Bardo-specific constants
```

**Hai nguồn sự thật** cho cùng hằng số → Vi phạm INV-EARTH-028.

## 2. Giải Pháp: Tách 3 Lớp

```
samsara_matrix.json ← SSOT duy nhất
         │
    mandala_weaver.py sinh:
         │
         ├──→ bardo/ssot_constants.h ← [NEW] Chỉ #define, KHÔNG typedef
         │         DRAWER_COUNT, AXIS_COUNT, PHEROMONE_SIZE,
         │         KARMA_Q16_ONE, DOMAIN_*, OPCODE_*, BARDO_*, SYNC_*
         │
         ├──→ kaya_constants.hpp     ← [MODIFY] include ssot_constants.h + typedef
         │         typedef int32_t; struct timespec; KARMA_MAX_*
         │         (hằng số SSOT bỏ, chỉ giữ typedef + engine-specific)
         │
         └──→ bardo_shm.h           ← [MODIFY] include ssot_constants.h + <stdint.h>
                   (hằng số SSOT bỏ, chỉ giữ SHM paths + macros tính toán)
```

**Quy tắc:**
- `ssot_constants.h` = **thuần #define** — 0 typedef, 0 struct, 0 logic
- Cả freestanding (Citta) lẫn hosted (Bardo) đều include được
- Hằng số chỉ xuất hiện 1 lần duy nhất trong `ssot_constants.h`

## 3. RAW DIFF — ssot_constants.h [NEW]

```c
// ssot_constants.h — Nguồn Sự Thật Duy Nhất cho toàn bộ hệ thống
// AUTO-GENERATED bởi mandala_weaver.py từ samsara_matrix.json
// CẤM sửa tay. CẤM typedef. CẤM struct. Chỉ #define.
#pragma once

#ifndef SSOT_CONSTANTS_H
#define SSOT_CONSTANTS_H

// ===== TOPOLOGY (samsara_matrix.json:TOPOLOGY) =====
#define DRAWER_COUNT         6
#define AXIS_COUNT           7
#define PHEROMONE_SIZE       32
#define INVARIANT_PILLARS    4
#define PILLAR_OFFSET        25
#define CHECKSUM_OFFSET      31
#define PACKET_OFFSET_AXIS   2
#define PACKET_OFFSET_DRAWER (PACKET_OFFSET_AXIS + AXIS_COUNT)

// ===== DOMAIN (samsara_matrix.json:DOMAIN) =====
#define DOMAIN_NUCLEUS       1
#define DOMAIN_ALAYA         2
#define DOMAIN_VIJNANA       3
#define DOMAIN_GHRANA        4
#define DOMAIN_CAKSU         5
#define DOMAIN_SROTRA        6
#define DOMAIN_KAYA          7
#define DOMAIN_PHYSIOLOGY    8
#define DOMAIN_VEDANA        8
#define DOMAIN_SENSE_PATTERN 9
#define DOMAIN_MANAS         9
#define DOMAIN_VIKALPA       10
#define DOMAIN_PHEROMONE     160

// ===== OPCODE (samsara_matrix.json:OPCODE) =====
#define OPCODE_KRIYA_INGEST        170
#define OPCODE_PHEROMONE_HEARTBEAT 161
#define OPCODE_PHEROMONE_WARNING   162
#define OPCODE_PHEROMONE_REBOUND   163
#define OPCODE_SYSTEM_ACK          172
#define OPCODE_WARN_BUFFER_FULL    253
#define OPCODE_WARN_ORPHAN_HANDLER 254

// ===== PHYSIOLOGY (samsara_matrix.json:PHYSIOLOGY — integer literals only) =====
#define RESONANCE_MAX              127
#define TRAUMA_MIN                 (-127)
#define TENSION_MAX                255
#define GRAVITY_SHIFT              4
#define DEATH_APOPTOSIS_MAX        254

// ===== MATH (vật lý bất biến — Gốc A) =====
#define KARMA_Q16_ONE              65536
#define KARMA_Q16_HALF             32768
#define KARMA_PI                   205887
#define KARMA_TWO_PI               411775

// ===== BARDO SENSOR (samsara_matrix.json:BARDO) =====
#define CAKKHU_W                   416
#define CAKKHU_H                   416
#define CAKKHU_CH                  3
#define HUD_PANEL_WIDTH            300
#define CAKKHU_OJAS_GAIN           5
#define CAKKHU_NOISE_FLOOR         3
#define HABITUATION_SHIFT          3
#define SROTRA_CHUNK_SIZE          512
#define SROTRA_BASELINE_RMS        1500
#define SROTRA_SENSITIVITY         12
#define MEL_N_FILTERS              40

// ===== BARDO THRESHOLD (derived from PHYSIOLOGY) =====
#define VACA_TENSION_THRESHOLD     95   // RESONANCE_MAX * 3 / 4
#define ANT_RENDER_THRESHOLD       128  // RESONANCE_MAX + 1

// ===== SYNC FLAGS (samsara_matrix.json:SYNC) =====
#define SYNC_IDLE                  0x00
#define SYNC_CAM_READY             0x01
#define SYNC_MIC_READY             0x02
#define SYNC_HUD_READY             0x10
#define SYNC_VACA_READY            0x20
#define SYNC_KEY_READY             0x40

// ===== SROTRA FFT (giải quyết xung đột SROTA_N_FFT vs SROTRA_CHUNK_SIZE) =====
// Whisper convention: lấy 400 samples → pad zero lên 512 cho FFT Cooley-Tukey
#define SROTA_N_FFT                400
#define SROTA_SAMPLE_RATE          16000
#define SROTA_HOP_LENGTH           160

// ===== MOTOR & VACA =====
#define MAX_MOTORS                 4
#define PROTOCOL_SPEED             80
#define VACA_CTRL_MAX              16
#define VACA_PCM_MAX               128

// ===== RUNNER =====
#define DEPTH_MAX                  7
#define N_SAMPLE                   10000
#define BUDGET_NS_TOTAL            33000000ULL

#endif // SSOT_CONSTANTS_H
```

## 4. RAW DIFF — kaya_constants.hpp [MODIFY]

```diff
- // AXIOM 22: CORE PURITY...
- typedef signed char int8_t;
- ...
- #define DRAWER_COUNT 6
- #define KARMA_Q16_ONE 65536
- ...toàn bộ hằng số trùng...
+ #include "ssot_constants.h"
+
+ // AXIOM 22: CORE PURITY (freestanding types — Citta Core only)
+ typedef signed char int8_t;
+ ...giữ nguyên typedef block...
+
+ // Engine-specific constants (KHÔNG có trong SSOT)
+ #define KARMA_MAX_DIMS           4
+ #define KARMA_MAX_PARAMS         2048
+ ...chỉ giữ constants KHÔNG có trong ssot...
```

## 5. RAW DIFF — bardo_shm.h [MODIFY]

```diff
- #include <stdint.h>
- #ifndef KARMA_Q16_ONE
- #define KARMA_Q16_ONE 65536
- #endif
- #define DRAWER_COUNT 6
- #define CAKKHU_W 416
- ...toàn bộ hằng số trùng...
+ #include <stdint.h>
+ #include "ssot_constants.h"
+
+ // Bardo-specific: SHM paths + computed macros
+ #define SHM_CAKKHU "/dev/shm/bardo_cakkhu.bin"
+ ...
+ #define CAKKHU_FRAME_SIZE (CAKKHU_W * CAKKHU_H * CAKKHU_CH)
+ #define HUD_CAM_W (CAKKHU_W * 2)
+ ...chỉ giữ macros tính toán + SHM paths...
```

## 6. Giải Trình Xung Đột FFT

| Khái niệm | Giá trị | Ý nghĩa |
|---|---|---|
| `SROTA_N_FFT` | 400 | Whisper convention: 25ms window @ 16kHz |
| `SROTRA_CHUNK_SIZE` | 512 | FFT radix-2: power-of-2 cho Cooley-Tukey |

**Không xung đột** — hai khái niệm khác nhau:
- `SROTA_N_FFT` = số samples thật lấy từ mic
- `SROTRA_CHUNK_SIZE` = kích thước FFT buffer (pad zero)
- Cả 2 cùng tồn tại trong `ssot_constants.h`, code Srotra sẽ: lấy 400 samples → pad 112 zero → FFT 512

## 7. Verification Plan
1. Tạo `ssot_constants.h`
2. Sửa `kaya_constants.hpp` — bỏ hằng số trùng, include ssot
3. Sửa `bardo_shm.h` — bỏ hằng số trùng, include ssot
4. Compile toàn bộ: `bardo/*.c`, `bardo/runner.c`, `bardo/vaca.cpp`
5. Naraka audit: 0 violations
