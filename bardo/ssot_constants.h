// ssot_constants.h — Nguồn Sự Thật Duy Nhất cho toàn bộ hệ thống
// AUTO-GENERATED bởi mandala_weaver.py từ samsara_matrix.json
// CẤM sửa tay. CẤM typedef. CẤM struct. Chỉ #define.
#pragma once

#ifndef SSOT_CONSTANTS_H
#define SSOT_CONSTANTS_H

// ===== DOMAIN (samsara_matrix.json:DOMAIN) =====
#define DOMAIN_NUCLEUS                1
#define DOMAIN_ALAYA                  2
#define DOMAIN_VIJNANA                3
#define DOMAIN_GHRANA                 4
#define DOMAIN_CAKSU                  5
#define DOMAIN_SROTRA                 6
#define DOMAIN_KAYA                   7
#define DOMAIN_PHYSIOLOGY             8
#define DOMAIN_VEDANA                 8
#define DOMAIN_SENSE_PATTERN          9
#define DOMAIN_MANAS                  9
#define DOMAIN_VIKALPA                10
#define DOMAIN_PHEROMONE              160

// ===== OPCODE (samsara_matrix.json:OPCODE) =====
#define OPCODE_KRIYA_INGEST           170
#define OPCODE_PHEROMONE_HEARTBEAT    161
#define OPCODE_PHEROMONE_WARNING      162
#define OPCODE_PHEROMONE_REBOUND      163
#define OPCODE_SYSTEM_ACK             172
#define OPCODE_WARN_BUFFER_FULL       253
#define OPCODE_WARN_ORPHAN_HANDLER    254

// ===== TOPOLOGY (samsara_matrix.json:TOPOLOGY) =====
#define PHEROMONE_SIZE                32
#define EEPROM_CELL_SIZE              40
#define INVARIANT_PILLARS             4
#define PILLAR_OFFSET                 25
#define CHECKSUM_OFFSET               31
#define AXIS_COUNT                    7
#define DRAWER_COUNT                  6
#define PACKET_OFFSET_AXIS            2

// ===== PHYSIOLOGY (samsara_matrix.json:PHYSIOLOGY) =====
#define RESONANCE_MAX                 127
#define TRAUMA_MIN                    -127
#define TENSION_MAX                   255
#define GRAVITY_SHIFT                 4  // Convention: >> 4 = ÷16
#define DEATH_APOPTOSIS_MAX           254  // 254 = TENSION_MAX - 1
#define INSTINCT_COUNT                3  // Convention Gốc C: 3 trục bản năng (0,5,6)

// ===== BARDO (samsara_matrix.json:BARDO) =====
#define CAKKHU_W                      416
#define CAKKHU_H                      416
#define CAKKHU_CH                     3
#define HUD_W                         800
#define HUD_H                         600
#define CAKKHU_STRUCT_SIZE            8
#define HUD_PANEL_WIDTH               300
#define CAKKHU_OJAS_GAIN              5
#define CAKKHU_NOISE_FLOOR            3
#define HABITUATION_SHIFT             3
#define SROTRA_CHUNK_SIZE             512
#define SROTRA_BASELINE_RMS           1500
#define SROTRA_SENSITIVITY            12
#define MEL_N_FILTERS                 40
#define CROWDING_PENALTY_ALPHA        2  // Gốc C (probe): hệ số đàn áp mật độ kiến
#define PHEROMONE_BLUR_KERNEL         31
#define BRIGHTNESS_ATTENUATION_SHIFT  2
#define SROTRA_MEL_SHIFT              20
#define VACA_SUBDIVISION_STEPS        16

// ===== SYNC (samsara_matrix.json:SYNC) =====
#define SYNC_IDLE                     0
#define SYNC_CAM_READY                1
#define SYNC_MIC_READY                2
#define SYNC_HUD_READY                16
#define SYNC_VACA_READY               32
#define SYNC_KEY_READY                64


// ===== MATH (vật lý bất biến — Gốc A) =====
#define KARMA_Q16_ONE              65536
#define KARMA_Q16_HALF             32768
#define KARMA_PI                   205887
#define KARMA_TWO_PI               411775

// ===== BARDO THRESHOLD (derived from PHYSIOLOGY) =====
#define VACA_TENSION_THRESHOLD     95   // RESONANCE_MAX * 3 / 4
#define ANT_RENDER_THRESHOLD       128  // RESONANCE_MAX + 1

// ===== SROTRA FFT (Whisper=400 samples, FFT buffer=512 padded) =====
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

// ===== PHEROMONE PROTOCOL =====
#define PACKET_OFFSET_DRAWER       (PACKET_OFFSET_AXIS + AXIS_COUNT)
#define DOMAIN_PHEROMONE           160
#define OPCODE_PHEROMONE_HEARTBEAT 161

#endif // SSOT_CONSTANTS_H
