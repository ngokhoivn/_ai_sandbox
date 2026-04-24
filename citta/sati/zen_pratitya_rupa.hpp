// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "chetana/zen_rupa.hpp"


// ================================================================
// ZEN AXIOMS — MẠNG LƯỚI BẤT NHỊ (A∞: mọi chiều tồn tại là một Cạnh)
// ================================================================
// Hệ thống gồm 10 Cạnh Nội Tâm, 6 Cạnh Lục Căn, và 4 Cạnh Quần Thể.
// Citta sống trong khoảng giữa hai đầu mỗi cạnh, không phải tại một đầu nào.
// ================================================================

namespace zen::law {

// ── 1. ĐỊA CỰC DƯƠNG — BẤT BIẾN (Internal Expansion +127) ───────
// Khi axes[i] → +127: Đỉnh này thắng thế.
namespace AxiomExpansion {
    constexpr Byte A0_SURVIVAL_WILL      = 0x00;  // [Trục 0] Ý chí sinh tồn — neo giữ sự tồn tại
    constexpr Byte A2_DETERMINISM        = 0x02;  // [Trục 1] Cùng input → cùng output
    constexpr Byte A16_EXPLICIT          = 0x10;  // [Trục 2] Tường minh — không ẩn, không ma thuật
    constexpr Byte A7_WORLD_ISOLATION    = 0x07;  // [Trục 3] ¬∃ direct: Σ → W — không chạm thế giới
    constexpr Byte A10_INPUT_ADMISSION   = 0x0A;  // [Trục 4] α gate — kiểm soát cổng vào
    constexpr Byte A20_GRAVITY           = 0x14;  // [Trục 5] Trọng lực thế hệ — ký ức tích lũy
    constexpr Byte A1_TOTAL_MAPPING      = 0x01;  // [Trục 6] ∀x ∈ Σ ⇒ f₁(x) ∈ A — không bỏ sót
    constexpr Byte A9_LOOP_INTEGRITY     = 0x09;  // [Trục 7] Feedback qua h → f₁ — vòng lặp toàn vẹn
    constexpr Byte A22_PURITY            = 0x16;  // [Trục 8] Core Purity — thuần khiết cốt cách
    constexpr Byte A13_CONTEXT           = 0x0D;  // [Trục 9] ctx = f_ctx(S) — nhất quán ngữ cảnh
}

// ── 1. ĐỊA CỰC ÂM — ĐỐI CỰC (Internal Compression -127) ─────────
namespace AxiomCompression {
    constexpr Byte A21_VO_VI_APARIGRAHA  = 0x15;  // ↔ A0 : Buông bỏ là mạnh. Mất = Mạnh lên
    constexpr Byte A18_FLOW_NEUTRALITY   = 0x12;  // ↔ A2 : Ống có vỡ không? Hardware là chaos
    constexpr Byte A15_LEAST_POWER       = 0x0F;  // ↔ A16: Chọn s₁ ⊂ s₂ — tránh over-abstraction
    constexpr Byte A11_OBSERVABILITY     = 0x0B;  // ↔ A7 : ∃ t ≤ Δ: h(g(Sₜ)) — phải quan sát được
    constexpr Byte A14_EXECUTION_COMMIT  = 0x0E;  // ↔ A10: Barrier thực thi — không quay lại
    constexpr Byte A12_PERCEPTION_RATE   = 0x0C;  // ↔ A20: Giới hạn tốc độ tri giác
    constexpr Byte A17_VO_TRU            = 0x11;  // ↔ A1 : Vô Trụ — Mù nguồn gốc, cởi bỏ hình hài
    constexpr Byte A6_FINITE_ACTION      = 0x06;  // ↔ A9 : Hành động có biên — dừng khi đủ
    constexpr Byte A23_DIRECT_IO_SURVIVAL= 0x17;  // ↔ A22: Bập Syscall I/O — sống bằng mọi giá
    constexpr Byte SUNYATA               = 0xFF;  // ↔ A13: Tánh Không — phản xạ nguyên thủy, rỗng rang
}

// ── 2. ĐỘNG LỰC ĐỊNH TUYẾN DYNAMIC (Topology Resonance & Trauma) ────────────────────────
namespace IndriyaExpansion {
    constexpr Byte CAKSU_RESONANCE       = 0x30; // Graph hội tụ
    constexpr Byte SROTRA_RESONANCE      = 0x31; // Tín hiệu cộng hưởng
    constexpr Byte GHRANA_RESONANCE      = 0x32; // Pheromone đồng bộ
    constexpr Byte JIHVA_RESONANCE       = 0x33; // Tâm chấn khớp mẫu
    constexpr Byte KAYA_RESONANCE        = 0x34; // Tần số phẳng
    constexpr Byte MANAS_RESONANCE       = 0x35; // Chú ý hội tụ
}

namespace IndriyaCompression {
    constexpr Byte CAKSU_TRAUMA          = 0x40; // Gãy Frame
    constexpr Byte SROTRA_TRAUMA         = 0x41; // Nhiễu loạn
    constexpr Byte GHRANA_TRAUMA         = 0x42; // Phân tách
    constexpr Byte JIHVA_TRAUMA          = 0x43; // Rác rưởi/Dị biến
    constexpr Byte KAYA_TRAUMA           = 0x44; // Tràn bộ đệm/Xé rách
    constexpr Byte MANAS_TRAUMA          = 0x45; // Hỗn mang tâm trí
}

// ── 3. QUẦN THỂ LƯỢNG TỬ (Swarm Entanglement - Các Tiên Đề A24..A31) ──
namespace SwarmExpansion {
    constexpr Byte A24_MEMORY_INDEPENDENCE = 0x18; // Thể tĩnh: Độc lập Ký ức (Chống đụng độ EEPROM)
    constexpr Byte A26_KHAN_CLARITY        = 0x1A; // Thể tĩnh: Khả Hãn Thông suốt (Gốc nhìn sáng tỏ)
    constexpr Byte A28_VOID_PURITY         = 0x1C; // Thể tĩnh: Khoảng xốp Thanh tịnh (Phân mảnh bộ nhớ)
    constexpr Byte A30_PHEROMONE_PRESERVE  = 0x1E; // Thể tĩnh: Bảo toàn Pheromone (Chân tín hiệu)
}

namespace SwarmCompression {
    constexpr Byte A25_HIVE_CHAOS          = 0x19; // ↔ A24: Hỗn mang Tổ kiến (Chống EEPROM Collision)
    constexpr Byte A27_BLIND_ROOT          = 0x1B; // ↔ A26: Rễ Phân bào Mù lòa (Anti-Blind Root)
    constexpr Byte A29_VOID_BLOAT          = 0x1D; // ↔ A28: Đám đông Ngạt thở (Anti-Void Bloat)
    constexpr Byte A31_ECHO_DISTORTION     = 0x1F; // ↔ A30: Bóp méo Tiếng vọng (Anti-Checksum Override)
}

// ── 4. AXIOM CẤU TRÚC (Không Tham Gia Tensegrity) ───────────────
// Xương khung tĩnh học, định hình bức tranh
namespace AxiomStructural {
    constexpr Byte A3_NO_DIRECT_EXEC     = 0x03;  // ¬∃ path: Σ → I — cấm đường tắt
    constexpr Byte A4_REDUCER_EXCLUSIVITY= 0x04;  // Side-effects chỉ trong f₃
    constexpr Byte A5_INTENT_BOUNDARY    = 0x05;  // Engine chỉ nhận I
    constexpr Byte A8_ACTUATION_BOUNDARY = 0x08;  // g chỉ nhận S
    constexpr Byte A19_MATRIX_OVER_LOGIC = 0x13;  // Bảng tra thay if/else
}

// ── KIỂM TRA TOÀN VẸN ──────────────────────────────────────────
static_assert(AxiomCompression::A21_VO_VI_APARIGRAHA == 0x15,
              "INV-A∞: A21 (Buông Bỏ) phải là đối cực của A0 (0x15)");
static_assert(AxiomCompression::A17_VO_TRU == 0x11,
              "INV-A∞: A17 (Vô Trụ) phải là đối cực của A1 (0x11)");
static_assert(SwarmCompression::A31_ECHO_DISTORTION == 0x1F,
              "INV-A∞: A31 phải đóng vai trò nhiễu loạn Swarm ở cạnh cuối (0x1F)");

} // namespace zen::law

// A∞: File này không định nghĩa Luật — nó định nghĩa CẶP GIẰNG XÉ.
// Citta sống trong khoảng giữa hai đầu mỗi cạnh, không phải tại một đầu nào.

