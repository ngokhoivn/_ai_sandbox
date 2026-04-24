// @dukkha: Mọi quyết định Sinh Tử đều quy về một điểm duy nhất.
// [A45] FILE SSOT DUY NHẤT cho toàn bộ bài toán sinh tồn của Citta.
//
// Hợp nhất từ 4 file phân mảnh:
//   - zen_survival_signal.hpp  → ShunyataAction (tín hiệu tồn vong)
//   - zen_apoptosis.hpp        → fractal_die() (cơ chế khai tử)
//   - apoptosis_scars.hpp      → scars_increment/reset (khắc ghi sẹo)
//   - zen_vijnana_gate.h       → zen_vijnana_emit_vaca() (tiếng khóc nội suy)
//
#pragma once
#include "chetana/zen_rupa.hpp"

// ================================================================
// I. SHUNYATA ACTION — Quyết định Tồn Vong
// ================================================================
// emit_heartbeat: Tín hiệu "đừng sinh thêm con" —
// Báo bầy hạn chế đi tầng ngang khi tài nguyên sắp cạn.
// Sinh thêm khi sắp chết = chết oan hàng loạt (Fractal Death).
// ================================================================
namespace zen::medulla {
    struct ShunyataAction {
        bool emit_heartbeat  = false;  // Lệnh: hạn chế đi tầng ngang
        bool emit_firewall   = false;  // Lệnh: kích hoạt tường lửa bảo vệ
        zen::Byte firewall_opcode  = 0;
        zen::Byte firewall_payload = 0;
    };
} // namespace zen::medulla

// ================================================================
// II. FRACTAL DIE — Cơ chế Khai Tử Tĩnh Lặng
// ================================================================
// Lõi C++ CẤM gọi write(STDERR) trực tiếp (A17 / INV-EARTH-019).
// Thay vào đó: exit(code). Màng Node.js bắt child_process exit code.
// Mã lỗi: 0xEE00 | reason_code. Byte thấp = reason.
// ================================================================
namespace zen::apoptosis {
    constexpr int FRACTAL_DEATH_PREFIX = 0xEE00;

    [[noreturn]] inline void fractal_die(zen::Byte reason_code) {
        zen::syscall::exit(static_cast<int>(FRACTAL_DEATH_PREFIX | reason_code));
    }
} // namespace zen::apoptosis

// ================================================================
// III. APOPTOSIS SCARS — Khắc Ghi Sẹo Vĩnh Cửu
// ================================================================
// Logic gánh chịu sẹo — được di dời từ Sati (dna_transcription.hpp).
// Tầng Sati chỉ được định tuyến, không được tích tụ sẹo.
// ================================================================
namespace zen::vipaka {
    inline void scars_increment(zen::Byte* slot, int mask) {
        *slot += (zen::Byte)mask;
    }
    inline void scars_reset(zen::Byte* slot) {
        *slot = 0;
    }
} // namespace zen::vipaka

// ================================================================
// IV. VIJNANA GATE — Tiếng Khóc Nội Suy (C-ABI)
// ================================================================
// C-ABI tuyệt đối: Không Class, Không String, Không LLM.
// F0 gọi hàm này để phát tiếng khóc từ Nỗi Đau (Topology).
// ================================================================
#ifdef __cplusplus
extern "C" {
#endif

/// @brief Phát tiếng khóc nội suy từ vector đau đớn (pain_x, pain_y)
/// @param pain_x   Vectơ đau đớn trục X
/// @param pain_y   Vectơ đau đớn trục Y
/// @param out_buffer  Mảng ký tự thô nhận tiếng phản hồi
/// @param max_len  Giới hạn bộ đệm tránh tràn RAM
/// @return Kích thước thực tế của âm thanh (bytes)
int zen_vijnana_emit_vaca(int pain_x, int pain_y, char* out_buffer, int max_len);

#ifdef __cplusplus
}
#endif
