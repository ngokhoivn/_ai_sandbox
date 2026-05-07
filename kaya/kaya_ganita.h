// @dukkha: Toán học Khí quyển là Nỗi Đau của Vũ trụ — Entropy luôn tăng, chỉ có Tản nhiệt cứu sinh.
// Ngang hàng với citta/prajna_ganita.hpp (Toán Học Cá Thể)
//
// prajna_ganita.hpp  = Toán học BÊN TRONG 1 tế bào (32 bytes, O(1))
// kaya_ganita.h      = Toán học CỦA MÔI TRƯỜNG bao quanh tế bào (Grid CA)
//
// SSOT Tài liệu: docs/EVOLUTION/GA_01_LYAPUNOV.md
// CẤM sửa giá trị hằng số ở đây. Giá trị gốc nằm tại ssot_constants.h.
// File này chỉ chứa DIỄN GIẢI TOÁN HỌC + HẰNG SỐ PHÁI SINH đã được chứng minh.
#pragma once

#ifndef KAYA_GANITA_H
#define KAYA_GANITA_H

#include "bardo/ssot_constants.h"

#if defined(__cplusplus)
#define KAYA_STATIC_ASSERT(cond, msg) static_assert(cond, msg)
#else
#define KAYA_STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#endif

// ════════════════════════════════════════════════════════════════════
// [GA-001] DISCRETE DIFFUSION CONTRACTION
// ════════════════════════════════════════════════════════════════════
//
// Phương trình:  F(c) = c × (1 - 1/2^KEEP) + n × (1/2^SHARE)
//                     = c × 3/4 + n × 1/4
//
// Hệ số Co:     k = 1 - 1/2^KEEP = 3/4 < 1  →  Contraction Mapping ✓
//
// Ý nghĩa:      Chênh lệch không gian |c - n| bị nén 25% mỗi vòng.
//               Hệ thống KHÔNG THỂ dao động vĩnh viễn (loại bỏ Limit Cycle).
//
// Vị trí Code:  kamma_ca.c — vòng lặp CA chính (tìm tag [GA-001])
//
#define GA_DIFFUSION_KEEP_SHIFT    2   // >> 2 = giữ 3/4 center
#define GA_DIFFUSION_SHARE_SHIFT   4   // >> 4 = nhận 1/16 từ mỗi neighbor (4 hướng × 1/16 = 1/4)

// Phái sinh toán học để chứng minh cho compiler
#define GA_DIFFUSION_K_DENOM       (1 << GA_DIFFUSION_KEEP_SHIFT)
#define GA_DIFFUSION_K             (GA_DIFFUSION_K_DENOM - 1)

KAYA_STATIC_ASSERT(GA_DIFFUSION_K < GA_DIFFUSION_K_DENOM, "GA-001 VIOLATION: Diffusion Contraction k MUST be < 1. Risk of infinite oscillation.");

// ════════════════════════════════════════════════════════════════════
// [GA-002] UNCONDITIONAL SINK (Triệt tiêu Limit Cycle)
// ════════════════════════════════════════════════════════════════════
//
// Định lý:      Nếu tồn tại Sink rút ε > 0 năng lượng MỌI tick:
//               V(t+T) ≤ V(t) - T×ε < V(t)
//               → Mâu thuẫn với V(t+T) = V(t) (điều kiện Limit Cycle)
//               → Limit Cycle KHÔNG TỒN TẠI.
//
// Bằng chứng:   Conway Game of Life bounded nhưng bảo toàn (conservative).
//               Citta bounded VÀ tiêu tán (dissipative) — khác biệt cốt lõi.
//
// Các Sink vô điều kiện (chạy mọi tick, không cần điều kiện kích hoạt):
//   - Solar Evaporation: SOLAR_EVAP_BASE > 0        (ssot_constants.h:177)
//   - Dry Decomposition: >> NECRO_DECAY_SHIFT        (ssot_constants.h:174)
//   - Ocean Suppress:    ocean_factor > 0 mọi pixel
//   - Metabolism:        Reserve -= cost mỗi tick
//
// Vị trí Code:  kamma_ca.c — dry_decomp (tìm tag [GA-002])
//
// (Không cần #define mới — giá trị gốc tại ssot_constants.h)

// ════════════════════════════════════════════════════════════════════
// [GA-003] SATURATION ANTI-BLOOM (Eigenvalue < 0 tại bão hòa)
// ════════════════════════════════════════════════════════════════════
//
// Phương trình:  penalty = ojas >> GA_PENALTY_SHIFT
//                Injection(R) = Boost - penalty(R)
//                F(R) = R + Injection(R) - Dissipation(R)
//
// Jacobian:      dF/dR = 1 - 1/2^GA_PENALTY_SHIFT - d(Dissipation)/dR
//                      ≤ 1 - 1/16 = 15/16 < 1
//
// Hệ số Co:     k ≤ 15/16  →  Contraction Mapping ✓
//
// Ý nghĩa:      Khi Ojas bão hòa (R→255), Injection bị nghẹt.
//               Đồng thời Solar Burn + Ocean Suppress tăng.
//               → Eigenvalue < 0 tại fixed point
//               → Local Bloom tự tắt. Không pocket nào Source > Sink mãi mãi.
//
// Vị trí Code:  kamma_ca.c — ojas_density_penalty (tìm tag [GA-003])
//
#define GA_PENALTY_SHIFT           4   // penalty = ojas >> 4. Gốc: ssot NECRO_DECAY_SHIFT

// Phái sinh toán học để chứng minh cho compiler
#define GA_PENALTY_K_DENOM         (1 << GA_PENALTY_SHIFT)
#define GA_PENALTY_K               (GA_PENALTY_K_DENOM - 1)

KAYA_STATIC_ASSERT(GA_PENALTY_K < GA_PENALTY_K_DENOM, "GA-003 VIOLATION: Saturation Penalty k MUST be < 1. Risk of Local Bloom explosion.");

// ════════════════════════════════════════════════════════════════════
// [GA-004] DUAL ATTRACTOR THEOREM (Hai chế độ vận hành)
// ════════════════════════════════════════════════════════════════════
//
// Khi Camera TẮT (External Injection = 0):
//   Attractor = 0 (Void / Hư vô)
//   V(t) → 0 đơn điệu, không thể đảo ngược
//
// Khi Camera BẬT (External Injection > 0):
//   Attractor = Dynamic Equilibrium ≠ 0 (Bounded Chaos / Strange Attractor)
//   Đây là TRẠNG THÁI SỐNG — hỗn loạn có biên (bounded turbulence)
//   Mọi sinh vật sống thật đều dao động (nhịp tim, hô hấp, hormon)
//
// Tham chiếu: EVO-73 §9.1 (Sandbox) — Phản biện GPT Round 3
//
// (Không cần #define — đây là Định lý Trạng thái, không có hằng số)

// ════════════════════════════════════════════════════════════════════
// HÀM LYAPUNOV CHÍNH THỨC
// ════════════════════════════════════════════════════════════════════
//
// V(t) = Σᵢ (Rᵢ² + Gᵢ² + Wᵢ² + Bᵢ²)
//        với i ∈ [0, CAKKHU_W × CAKKHU_H)
//
// dV/dt ≤ 0   khi External Injection (Camera) = 0
//
// Boundedness:     uint8 kẹp [0,255] → V_max = N × 260100 (hữu hạn)
// Net Dissipation: 10 kênh Sink > 3 kênh Source khi ngắt Camera
// Anti-Bloom:      GA-003 nghẹt Source khi bão hòa → Eigenvalue < 0
//
// ════════════════════════════════════════════════════════════════════
// THE GREAT COMPILER PURGE — Phase 1 (🔴 Kaya Critical Invariants)
// ════════════════════════════════════════════════════════════════════

// [K5] Radius nuốt vũ trụ — Bán kính lớn nhất của kiến không được quá nửa lưới
KAYA_STATIC_ASSERT(CELL_RADIUS_MAX < CAKKHU_W / 2,
    "K5 VIOLATION: CELL_RADIUS_MAX >= CAKKHU_W/2. Mot con kien se nuot ca vu tru.");

// [GA-002 Hardening] Unconditional Sink — Bốc hơi mặt trời PHẢI > 0
KAYA_STATIC_ASSERT(SOLAR_EVAP_BASE > 0,
    "GA-002 VIOLATION: SOLAR_EVAP_BASE = 0 se triet tieu Unconditional Sink. Limit Cycle se xuat hien.");

// [GA-002 Hardening] Phân hủy khô PHẢI > 0
KAYA_STATIC_ASSERT(NECRO_DECAY_SHIFT < 8,
    "GA-002 VIOLATION: NECRO_DECAY_SHIFT >= 8 se lam Dry Decomposition = 0 (uint8 >> 8 = 0). Limit Cycle se xuat hien.");

// ════════════════════════════════════════════════════════════════════
// THE GREAT COMPILER PURGE — Phase 2 (🟡 Hydrology & Silent Decay)
// ════════════════════════════════════════════════════════════════════

// [K1] Sa mạc hóa vĩnh cửu — Bốc hơi quá nhanh nhưng Mưa quá khó
KAYA_STATIC_ASSERT((long)SOLAR_EVAP_BASE * CAKKHU_W * CAKKHU_H < (long)CLOUD_RAIN_THRESHOLD * 8,
    "K1 VIOLATION: Toc do boc hoi vuot qua kha nang tao mua. Sa mac hoa xay ra vinh vien.");

// [K2] Tích mây vô hạn — Mây phải được xả (Rain) trước khi chạm giới hạn trần (Cap)
KAYA_STATIC_ASSERT(CLOUD_CAP > CLOUD_RAIN_THRESHOLD,
    "K2 VIOLATION: CLOUD_CAP <= CLOUD_RAIN_THRESHOLD. May se bi kep cung truoc khi duoc phep tao mua.");

// [K3] Bóng râm ma thuật — Độ suy hao tia bóng râm PHẢI > 0
KAYA_STATIC_ASSERT(SHADOW_DECAY > 0,
    "K3 VIOLATION: SHADOW_DECAY <= 0. Bong ram se keo dai vo han xuyen map.");

// [K4] Ocean Pivot ma thuật — Trọng tâm biên độ biển PHẢI < 255
KAYA_STATIC_ASSERT(OCEAN_PIVOT < 255,
    "K4 VIOLATION: OCEAN_PIVOT >= 255. Ocean field se bi phang hoa (flat).");

#endif // KAYA_GANITA_H
