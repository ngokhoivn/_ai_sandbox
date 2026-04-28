# SANDBOX: bardo_shm.h — Giao Thức Shared Memory
> **Ngày:** 28/04/2026 (sửa 15:33) | **INV:** A45, A33, INV-EARTH-028 | **Phụ thuộc:** Không

## Mục đích
Header định nghĩa giao thức `/dev/shm` giữa Python Skin ↔ C Gateway.  
Không chứa logic. Chỉ chứa hằng số tĩnh và struct đồng bộ.

> ⚠️ **Post-Identity-31.1 Hardcode Audit:**
> Mọi hằng số PHẢI truy nguồn về `samsara_matrix.json` (Gốc B),
> phần cứng đo được (Gốc C), hoặc vật lý bất biến (Gốc A).
> Xem: [28042026_HARDCODE_AUDIT.md](file:///home/ngokhoi/Documents/Soulbound/docs/NhatKy/28042026_HARDCODE_AUDIT.md)

## RAW CODE

```c
// bardo_shm.h — Giao thức Shared Memory Bardo
// INV: A45, A33, INV-EARTH-028 (No Hardcode)
// SSOT: samsara_matrix.json → mandala_weaver.py → bardo_shm.h (auto-gen target)
#pragma once

#ifndef BARDO_SHM_H
#define BARDO_SHM_H

#include "kaya_constants.hpp"

// ============================================================================
// 1. ĐƯỜNG DẪN SHARED MEMORY (RAM Disk — /dev/shm)
// ============================================================================
#define SHM_CAKKHU   "/dev/shm/bardo_cakkhu.bin"
#define SHM_SROTRA   "/dev/shm/bardo_srotra.bin"
#define SHM_HUD      "/dev/shm/bardo_hud.bin"
#define SHM_VACA     "/dev/shm/bardo_vaca.bin"
#define SHM_SYNC     "/dev/shm/bardo_sync.bin"
#define SHM_PHERO    "/dev/shm/citta_pheromone.bin"

// ============================================================================
// 2. KÍCH THƯỚC BUFFER — Gốc B: samsara_matrix.json:BARDO
// ============================================================================
#define CAKKHU_W          416    // BARDO.CAKKHU_W (YOLO input convention)
#define CAKKHU_H          416    // BARDO.CAKKHU_H
#define CAKKHU_CH         3      // Gốc A: BGR = 3 kênh (vật lý bất biến)
#define CAKKHU_FRAME_SIZE (CAKKHU_W * CAKKHU_H * CAKKHU_CH)

#define HUD_PANEL_WIDTH   300    // BARDO.HUD_PANEL_WIDTH
#define HUD_CAM_W         (CAKKHU_W * 2)                     // 832
#define HUD_CAM_H         (CAKKHU_H * 3 / 2)                 // 624
#define HUD_W             (HUD_CAM_W + HUD_PANEL_WIDTH)       // 1132
#define HUD_H             HUD_CAM_H                           // 624
#define HUD_CH            3
#define HUD_FRAME_SIZE    (HUD_W * HUD_H * HUD_CH)

#define SROTRA_CHUNK_SIZE 512    // BARDO.SROTRA_CHUNK_SIZE (FFT power-of-2)
#define SROTRA_PCM_BYTES  (SROTRA_CHUNK_SIZE * 2)

#define VACA_OUT_MAX      4096   // TODO: = VACA_PCM_MAX * 2 * subdivision_steps
#define PHERO_MAP_SIZE    (CAKKHU_W * CAKKHU_H)

// ============================================================================
// 3. BARDO SENSOR CONSTANTS — Gốc B: samsara_matrix.json:BARDO
// ============================================================================
#define CAKKHU_OJAS_GAIN       5    // khuếch đại motion diff
#define CAKKHU_NOISE_FLOOR     3    // ngưỡng chặn nhiễu
#define HABITUATION_SHIFT      3    // Belyaev decay = >>3 = ÷8
#define CAKKHU_MAX_DIFF        (CAKKHU_W * CAKKHU_H * 255)  // 44130240

#define SROTRA_BASELINE_RMS    1500  // probe per-device
#define SROTRA_SENSITIVITY     12    // ÷12
#define MEL_N_FILTERS          40    // DSP convention

// ============================================================================
// 4. NGƯỠNG PHẢN XẠ — Gốc B: samsara_matrix.json:PHYSIOLOGY
// ============================================================================
// RESONANCE_PEAK_THRESHOLD = RESONANCE_MAX * 3 / 4 = 95
#define VACA_TENSION_THRESHOLD  95   // Tension > 95 → Vaca ré
#define ANT_RENDER_THRESHOLD   128   // RESONANCE_MAX + 1

// ============================================================================
// 5. PHEROMONE PROTOCOL — Gốc B: samsara_matrix.json:TOPOLOGY
// ============================================================================
#define PHEROMONE_SIZE       32
#define AXIS_COUNT           7
#define PACKET_OFFSET_AXIS   2
#define PACKET_OFFSET_DRAWER (PACKET_OFFSET_AXIS + AXIS_COUNT)

#define DOMAIN_CAKSU     5
#define DOMAIN_SROTRA    6
#define DOMAIN_VIKALPA   10
#define DOMAIN_PHEROMONE 160

#define OPCODE_KRIYA_INGEST        170
#define OPCODE_PHEROMONE_HEARTBEAT 161

// ============================================================================
// 6. SYNC FLAGS — Gốc B: samsara_matrix.json:SYNC
// ============================================================================
#define SYNC_IDLE       0x00
#define SYNC_CAM_READY  0x01
#define SYNC_MIC_READY  0x02
#define SYNC_HUD_READY  0x10
#define SYNC_VACA_READY 0x20
#define SYNC_KEY_READY  0x40

// ============================================================================
// 7. DRAWER_COUNT — Identity 31.1: D=6 (convention)
// ============================================================================
#ifndef DRAWER_COUNT
#define DRAWER_COUNT     6
#endif

#endif // BARDO_SHM_H
```

## Giải trình — Hardcode Audit Post-Identity-31.1

| Hằng số cũ | Gốc cũ | Sửa |
|---|---|---|
| `HUD_W = 1100` | ❌ magic | ✅ `CAKKHU_W * 2 + PANEL_WIDTH` = 1132 |
| `HUD_H = 600` | ❌ magic | ✅ `CAKKHU_H * 3 / 2` = 624 |
| `44130240` | ❌ ẩn | ✅ `CAKKHU_MAX_DIFF` macro |
| `1275` (gain ẩn) | ❌ magic | ✅ `CAKKHU_OJAS_GAIN` = 5 tách rõ |
| `3` (noise floor) | ❌ magic | ✅ `CAKKHU_NOISE_FLOOR` |
| `>>3` (decay) | ❌ magic | ✅ `HABITUATION_SHIFT` |
| `150` (vaca trigger) | ❌ magic | ✅ `VACA_TENSION_THRESHOLD` = 95 (PHYSIOLOGY) |
| `128` (ant render) | ❌ magic | ✅ `ANT_RENDER_THRESHOLD` |
| `1500` (RMS) | ⚠️ probe | ✅ `SROTRA_BASELINE_RMS` (SSOT) |
| `12` (sensitivity) | ⚠️ probe | ✅ `SROTRA_SENSITIVITY` (SSOT) |
