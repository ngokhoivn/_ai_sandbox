// bardo_shm.h — Giao thức Shared Memory Bardo
// INV: A45, A33, INV-EARTH-028 (No Hardcode)
// Hằng số từ ssot_constants.h (SSOT duy nhất)
// Types: Chỉ dùng macro nội bộ, không phụ thuộc C Stdlib
#pragma once

#ifndef BARDO_SHM_H
#define BARDO_SHM_H

// BARDO ngoại biên: POSIX types + SSOT constants
#include "ssot_constants.h"

// ============================================================================
// 1. ĐƯỜNG DẪN SHARED MEMORY (RAM Disk — /dev/shm)
// ============================================================================
#define SHM_CAKKHU   "/dev/shm/citta_alaya.bin"
#define SHM_SROTRA   "/dev/shm/bardo_srotra.bin"
#define SHM_HUD      "/dev/shm/bardo_hud.bin"
#define SHM_VACA     "/dev/shm/bardo_vaca.bin"
#define SHM_TELEMETRY "/dev/shm/citta_telemetry.bin"
#define SHM_SYNC     "/dev/shm/bardo_sync.bin"
#define SHM_LOKA     "/dev/shm/citta_loka.bin"

/* Kích thước mảng Loka (416 * 416 * 5 = 865280 bytes) */
#define LOKA_CHANNELS 5
#define LOKA_SIZE (CAKKHU_W * CAKKHU_H * LOKA_CHANNELS)

/* Offset các kênh trong 1 Pixel (Chuẩn EVO-74) */
#define LOKA_R_OJAS  0  // Thức ăn (Nhiệt)
#define LOKA_G_RUPA  1  // Vật cản (Hình)
#define LOKA_B_WATER 2  // Độ ẩm (Sóng Âm)
#define LOKA_A_PHERO 3  // Mùi (Bức Xạ)
#define LOKA_W_SPAWN 4  // Hạt phân bào (Điện)

#ifdef __cplusplus
static_assert(LOKA_CHANNELS == 5, "[INV-MAYA-018] TRONG TOI: Ranh Gioi Ngu Nghia bi pha vo! Cấm thêm kênh Label/String. Loka chỉ được phép có 5 kênh Nhiệt Động Học.");
#endif

// ============================================================================
// 2. COMPUTED MACROS (tính từ hằng số SSOT — không hard-code)
// ============================================================================
#define CAKKHU_FRAME_SIZE  (CAKKHU_W * CAKKHU_H * CAKKHU_CH)
#define CAKKHU_MAX_DIFF    (CAKKHU_W * CAKKHU_H * 255)

#define HUD_CAM_W          (CAKKHU_W * 2)
#define HUD_CAM_H          (CAKKHU_H * 3 / 2)
#define HUD_W              (HUD_CAM_W + HUD_PANEL_WIDTH)
#define HUD_H              HUD_CAM_H
#define HUD_CH             3
#define HUD_FRAME_SIZE     (HUD_W * HUD_H * HUD_CH)

#define SROTRA_PCM_BYTES   (SROTRA_CHUNK_SIZE * 2)
#define VACA_OUT_MAX       (VACA_PCM_MAX * 2 * VACA_SUBDIVISION_STEPS)  // Gốc A: 128 × 2 × 16 = 4096
#define PHERO_MAP_SIZE     (CAKKHU_W * CAKKHU_H)

#endif // BARDO_SHM_H
