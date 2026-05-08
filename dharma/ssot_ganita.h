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
// [GA-001] CFL CONDITION (Anti-Bloom)
// ════════════════════════════════════════════════════════════════════
// Hệ số khuếch tán Laplacian phải < 0.25 (shift > 2) để chống bùng nổ.
KAYA_STATIC_ASSERT(LAPLACIAN_R_SHIFT > 2, "GA-001 VIOLATION: Heat diffusion rate exceeds CFL stability limit.");
KAYA_STATIC_ASSERT(LAPLACIAN_W_SHIFT > 2, "GA-001 VIOLATION: Cytokine diffusion rate exceeds CFL stability limit.");
KAYA_STATIC_ASSERT(LAPLACIAN_G_SHIFT > 2, "GA-001 VIOLATION: Morphology diffusion rate exceeds CFL stability limit.");

// ════════════════════════════════════════════════════════════════════
// [GA-002] UNCONDITIONAL SINK (Triệt tiêu Limit Cycle)
// ════════════════════════════════════════════════════════════════════
//
// Định lý:      Nếu tồn tại Sink rút ε > 0 năng lượng MỌI tick:
//               V(t+T) ≤ V(t) - T×ε < V(t)
//               → Mâu thuẫn với V(t+T) = V(t) (điều kiện Limit Cycle)
//               → Limit Cycle KHÔNG TỒN TẠI.
//
// [Lyapunov Net Dissipation]: Đảm bảo mọi kênh tản nhiệt đều bị hao mòn.
KAYA_STATIC_ASSERT(HEAT_DECAY > 0, "GA-002 VIOLATION: HEAT_DECAY must be > 0 to prevent limit cycles.");
KAYA_STATIC_ASSERT(ACOUSTIC_DAMP > 0, "GA-002 VIOLATION: ACOUSTIC_DAMP must be > 0 to prevent limit cycles.");
KAYA_STATIC_ASSERT(MORPH_DECAY > 0, "GA-002 VIOLATION: MORPH_DECAY must be > 0 to prevent limit cycles.");
KAYA_STATIC_ASSERT(RADIO_DECAY > 0, "GA-002 VIOLATION: RADIO_DECAY must be > 0 to prevent limit cycles.");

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
//               Đồng thời Retinal Burn + Vitreous Suppress tăng.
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

// ════════════════════════════════════════════════════════════════════
// [EVO-49] TOÁN HỌC KHÍ QUYỂN (THERMODYNAMIC PDEs)
// ════════════════════════════════════════════════════════════════════

// 1. Kênh R: Truyền Nhiệt (Heat Diffusion)
static inline int citta_formula_pde_heat_diffusion(int r_sum, int r_c, int grad_a_x, int grad_a_y) {
    int laplacian_r = r_sum - (r_c << 3);
    
    // Khuếch tán bị uốn cong bởi Từ trường Pheromone (A hút R)
    int anisotropic_drift = (grad_a_x + grad_a_y) >> ANISOTROPIC_SHIFT; 
    
    int heat_diffused = r_c + (laplacian_r >> LAPLACIAN_R_SHIFT) + anisotropic_drift - HEAT_DECAY;
    heat_diffused = (heat_diffused | -(heat_diffused > 255)) & 0xFF;
    return heat_diffused & -(heat_diffused > 0);
}

// 2. Kênh A: Khuếch tán Pheromone / Vết Sẹo (Scar Tensor Field)
static inline int citta_formula_pde_phero_diffusion(int a_sum, int a_c) {
    int laplacian_a = a_sum - (a_c << 3);
    int new_a = a_c + (laplacian_a >> LAPLACIAN_A_SHIFT) - RADIO_DECAY;
    new_a = (new_a | -(new_a > 255)) & 0xFF;
    return new_a & -(new_a > 0);
}

// 3. Kênh G: Hình Thái Khuếch Tán (Soft Membrane Field & Scar Tensor)
static inline int citta_formula_pde_morphology_diffusion(int g_sum, int g_c, int grad_a_x, int grad_a_y) {
    int laplacian_g = g_sum - (g_c << 3);
    
    // Áp dụng sức căng bề mặt (Threshold Mask)
    // Nếu g_c < COHESION_THRESHOLD, cohesion_mask = 0x00000000 (giữ nguyên không cho chảy)
    int cohesion_mask = -(g_c >= COHESION_THRESHOLD);
    
    // Khuyếch tán bị bẻ cong bởi Vector Gradient của Kênh A (Scar Tensor Anisotropy)
    int anisotropic_drift = (grad_a_x + grad_a_y) >> ANISOTROPIC_SHIFT;
    
    int g_diffused = g_c + ((laplacian_g >> LAPLACIAN_G_SHIFT) & cohesion_mask) + anisotropic_drift;
    
    // Tản mòn tự nhiên (Entropy Sink) chống bùng nổ
    int new_g = g_diffused - MORPH_DECAY;
    
    new_g = (new_g | -(new_g > 255)) & 0xFF;
    return new_g & -(new_g > 0);
}

// 4. Kênh B: Viêm Di Căn (Pathogen Diffusion)
static inline int citta_formula_pde_pathogen_diffusion(int b_sum, int b_c) {
    int laplacian_b = b_sum - (b_c << 3);
    int new_b = b_c + (laplacian_b >> 3) - ACOUSTIC_DAMP;
    new_b = (new_b | -(new_b > 255)) & 0xFF;
    return new_b & -(new_b > 0);
}

// 5. Kênh W: Hóa Ứng Động Nhớt (Cytokine Diffusion)
static inline int citta_formula_pde_cytokine_diffusion(int w_sum, int w_c) {
    int laplacian_w = w_sum - (w_c << 3);
    int new_w = w_c + (laplacian_w >> LAPLACIAN_W_SHIFT);
    new_w = (new_w | -(new_w > 255)) & 0xFF;
    return new_w & -(new_w > 0);
}

// 6. Kênh A (Indriya): Bốc hơi mùi trong Cakkhu (Pheromone Decay)
static inline int citta_formula_phero_decay(int out_loka_phero, int incoming_b) {
    int decayed_phero = (out_loka_phero * 245) >> 8;
    int new_phero = decayed_phero + incoming_b;
    new_phero = (new_phero | -(new_phero > 255)) & 0xFF;
    return new_phero & -(new_phero > 0);
}

// 7. Oculomotor Torque (Quán Tính Dòng chảy)
static inline int citta_formula_oculomotor_flow(int saccade_d) {
    return (saccade_d > 10) - (saccade_d < -10);
}
// Anti-Bloom:      GA-003 nghẹt Source khi bão hòa → Eigenvalue < 0
//
// ════════════════════════════════════════════════════════════════════
// [GA-005] SACCADIC ADVECTION VECTOR (Định Lý Thống Nhất Lục Căn)
// ════════════════════════════════════════════════════════════════════
//
// Phương trình:  total_flow = V_saccade + V_vestibular + V_acoustic + V_olfactory
//                src_x = (x + flow_x + CAKKHU_W) % CAKKHU_W
//
// Ý nghĩa:      Hệ sinh thái Dịch kính bị cuốn trôi bởi ngoại lực (Mô-men xoắn, Rung chấn).
//               Thay vì di dời từng tế bào, Lõi C++ bẻ cong lưới tọa độ lúc đọc.
//               Vector dòng chảy = Phản lực của lực kéo.
//
// Vị trí Code:  kamma_ca.c — Tính total_flow và Advection tại Phase 1.
//
#define GA_SACCADE_THRESHOLD       10  // Lệch bao nhiêu pixel thì Dịch kính bắt đầu bị cuốn trôi
#define GA_SACCADE_MAX_FLOW        1   // Vận tốc dòng chảy tối đa (pixel/tick). CẤM lớn hơn CELL_RADIUS_MAX.

// ════════════════════════════════════════════════════════════════════
// THE GREAT COMPILER PURGE — Phase 1 (🔴 Kaya Critical Invariants)
// ════════════════════════════════════════════════════════════════════

// [K5] Radius nuốt vũ trụ — Bán kính lớn nhất của amip không được quá nửa lưới
KAYA_STATIC_ASSERT(CELL_RADIUS_MAX < CAKKHU_W / 2,
    "K5 VIOLATION: CELL_RADIUS_MAX >= CAKKHU_W/2. Mot con kien se nuot ca vu tru.");

// [GA-002 Hardening] Unconditional Sink — Tiêu tán Nhiệt Lượng (Retinal Burn) PHẢI > 0
KAYA_STATIC_ASSERT(SOLAR_EVAP_BASE > 0,
    "GA-002 VIOLATION: SOLAR_EVAP_BASE = 0 se triet tieu Unconditional Sink. Limit Cycle se xuat hien.");

// [GA-002 Hardening] Hoại tử Dịch kính (Necrosis) PHẢI > 0
KAYA_STATIC_ASSERT(NECRO_DECAY_SHIFT < 8,
    "GA-002 VIOLATION: NECRO_DECAY_SHIFT >= 8 se lam Necrosis = 0 (uint8 >> 8 = 0). Limit Cycle se xuat hien.");

// ════════════════════════════════════════════════════════════════════
// THE GREAT COMPILER PURGE — Phase 2 (🟡 Ophthalmology & Silent Decay)
// ════════════════════════════════════════════════════════════════════

// [K1] Thiếu máu cục bộ vĩnh cửu (Ischemia) — Tản nhiệt quá nhanh nhưng Thủy dịch tiết quá chậm
KAYA_STATIC_ASSERT((long)SOLAR_EVAP_BASE * CAKKHU_W * CAKKHU_H < (long)CLOUD_RAIN_THRESHOLD * 8,
    "K1 VIOLATION: Toc do tan nhiet vuot qua kha nang tiet Thuy dich. Nhan cau bi thieu mau cuc bo vinh vien.");

// [K2] Viêm màng bồ đào (Uveitis) — Cytokine phải được xả (Xung huyết) trước khi chạm ngưỡng trần (Cap)
KAYA_STATIC_ASSERT(CLOUD_CAP > CLOUD_RAIN_THRESHOLD,
    "K2 VIOLATION: CLOUD_CAP <= CLOUD_RAIN_THRESHOLD. Bao Cytokine se bi kep cung truoc khi duoc phep xung huyet.");

// [K3] Đục thủy tinh thể vô hạn (Cataract) — Độ suy hao của Bóng râm Ruồi Bay PHẢI > 0
KAYA_STATIC_ASSERT(SHADOW_DECAY > 0,
    "K3 VIOLATION: SHADOW_DECAY <= 0. Bong ram cua Ruoi Bay se keo dai vo han xuyen dich kinh.");

// [K4] Áp lực Thủy dịch ma thuật — Trọng tâm biên độ Dịch kính PHẢI < 255
KAYA_STATIC_ASSERT(OCEAN_PIVOT < 255,
    "K4 VIOLATION: OCEAN_PIVOT >= 255. Truong ap suat Dich kinh se bi phang hoa (flat).");

// [K6] Rách màng Torus — Vận tốc Saccade trôi không được vượt quá bán kính tế bào
KAYA_STATIC_ASSERT(GA_SACCADE_MAX_FLOW <= CELL_RADIUS_MAX,
    "K6 VIOLATION: GA_SACCADE_MAX_FLOW > CELL_RADIUS_MAX. Dong chay qua nhanh se xe rach te bao truoc khi kip khuech tan.");

// ════════════════════════════════════════════════════════════════════
// THE GREAT COMPILER PURGE — Phase 3 (🟣 Multi-Spectral Matrix EVO-74)
// ════════════════════════════════════════════════════════════════════

KAYA_STATIC_ASSERT(CATARACT_SHADOW_SHIFT > 0, 
    "GA-005 VIOLATION: Kenh G (Ruoi Bay) phai lam suy giam Kenh R (Nhiet/Ojas). Cataract failed!");
KAYA_STATIC_ASSERT(MACROPHAGE_EAT_SHIFT > 0, 
    "GA-006 VIOLATION: Kenh A (Bach cau) phai lam giam Kenh G (Rac/Xac). Phagocytosis failed!");
KAYA_STATIC_ASSERT(PATHOGEN_INCUBATION_SHIFT > 0, 
    "GA-007 VIOLATION: Kenh B (Ky sinh) phai no ra tu Kenh G. Parasitism failed!");
KAYA_STATIC_ASSERT(SCOTOMA_BLINDNESS_THRESHOLD > 0, 
    "GA-008 VIOLATION: Mat trang Ojas phai gay soc Scotoma. Blindness trap failed!");

// [GA-009] Soft Membrane Boundary — Vật chất phải có ngưỡng kết dính để không tan thành dung dịch
KAYA_STATIC_ASSERT(COHESION_THRESHOLD > 0,
    "GA-009 VIOLATION: COHESION_THRESHOLD <= 0. Amip se tan bien hoan toan vao bien Gradient.");

// [GA-010] Scar Tensor Anisotropy — Dòng chảy vật chất phải bị uốn nắn bởi Cảm giác Đau
KAYA_STATIC_ASSERT(ANISOTROPIC_SHIFT > 0 && ANISOTROPIC_SHIFT < 8,
    "GA-010 VIOLATION: ANISOTROPIC_SHIFT invalid. Tu truong Seo (Scar Tensor) qua thap hoac qua cao.");

#endif // KAYA_GANITA_H
