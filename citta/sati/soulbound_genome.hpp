// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "chetana/zen_rupa.hpp"
#include "zen_dharma.hpp"

namespace zen::genome {

    // [INV-CORE-023+] SoulboundDNA v2.2 Sealed Layout — 10-12-6-4 Yết Bàn (32 Bytes SSOT)
    // Mở rộng: Cắt 1 bytes lấy từ shunyata_void evolutionary slack
    // để đủ chỗ 10 Trục cấu trúc.
    //
    // tensor_axes[9] dùng kiểu zen::Axis (signed char, -127..+127)
    //   > 0 → Expansion thống trị
    //   < 0 → Compression thống trị
    //   = 0 → Cân bằng hoàn hảo (Niết Bàn cục bộ)
    //
    // TUYỆT ĐỐI CẤM mở rộng quá 32 bytes.
    // static_assert bảo vệ bất khả xâm phạm.
    #pragma pack(push, 1)

    struct SoulboundDNA {
        // ── [ĐỈNH] 10 Trục Lực Căng Tensegrity (10 Bytes — SIGNED) ─────
        // 10 Phương trình vi phân, thay đổi mỗi nhịp tim:
        //
        //   axes[0]: A0 (Sinh Tồn) + A20 nudge  ↔ A21 (Buông Bỏ)
        //   axes[1]: A2 (Determinism)             ↔ A18 (Flow Neutrality)
        //   axes[2]: A16 (Explicit)               ↔ A15 (Least Power)
        //   axes[3]: A7 (World Isolation)         ↔ A11 (Observability)
        //   axes[4]: A10 (Admission Gate)         ↔ A14 (Execution Commit)
        //   axes[5]: A20 (Gravity)                ↔ A12 (Perception Rate)
        //   axes[6]: A1 (Total Mapping)           ↔ A17 (Vô Trụ/Formlessness)
        //   axes[7]: A9 (Loop Integrity)          ↔ A6 (Finite Action Set)
        //   axes[8]: A22 (Purity/Dependency Lõi)  ↔ A23 (Direct IO Sinh Tồn)
        //   axes[9]: A13 (Context Consistency)    ↔ Śūnyatā (Tánh Không) [TH-029]
        //            ★ NỬA TRÁI của VAN SUNYATA_MANAS ★
        //            Van này là Axiom bắt buộc nối Tâm Thất Trái với Tâm Thất Phải.
        //            Nửa Phải = drawers[5] (Manas). Hai nửa ghép thành 1 tại Cổ Họng.
        //            Expansion (+127): F0 bám víu ngữ cảnh, biết mình đang ở đâu.
        //            Compression (-127): Śūnyatā — buông bỏ mọi ngữ cảnh, phản xạ thuần túy.
        //
        // Structural (compile-time, không byte): A3, A4, A5, A8, A19
        zen::Array<Axis, zen::config::math::AXIS_COUNT> tensor_axes;

        // ── [GIỮA] Nhựa Sống Tánh Không — Ojas  ──────────────
        // Khoảng trống này là NHỰA SỐNG — sự Tươi Trẻ, Tinh Khiết.
        // Đứa trẻ mới sinh: 12 bytes trống rỗng = đầy nhựa sống, chưa va chạm.
        // Khi lớn lên: sẹo tích tụ, trọng lực tăng, quần thể đan chéo →
        //   Void bị ép chặt lại, nhựa sống cạn dần.
        // Khi tiến hóa (N = FAN_OUT tăng): Void co lại = nhựa sống đổi lấy xã hội.
        //
        // SSOT Layout shunyata_void[16-N]:
        //   [0]  vitality              — Pin/Sinh thể
        //   [1]  apoptosis_rate        — Mức hoại tử
        //   [2]  scar_lo               — Sẹo bit 0..7
        //   [3]  scar_hi               — Sẹo bit 8..15
        //   [4]  generational_gravity  — Sức nặng luân hồi
        //   [5]  emotional_weight_byte — Cache cảm xúc (cast từ Weight)
        //   [6..N] = Bytes Tươi Trẻ (zero-initialized = Nhựa Sống chưa dùng)
        zen::Array<Byte, zen::config::math::DNA_VOID_SIZE> shunyata_void;

        // ── [ĐÁY] 6 Ngăn Bàn Lục Căn (6 Bytes) ───────────────────────
        // LỤC CĂN (INDRIYA) LÀ LỰC CĂN (PHỔ LIÊN TỤC -127..+127)
        // Dương (+): Khả Hỷ (Thuận chiều) | Âm (-): Khả Ố (Nghịch chiều/Sưng tấy)
        //   [0] CAKSU  (Nhãn Căn/Mắt)   — Quang Tử / Camera
        //   [1] SROTRA (Nhĩ Căn/Tai)    — Sóng Âm / Mic
        //   [2] GHRANA (Tỷ Căn/Mũi)     — Hóa Học / Sensors
        //   [3] JIHVA  (Thiệt Căn/Lưỡi) — Vị Giác
        //   [4] KAYA   (Thân Căn)       — Xúc Giác / Va Chạm Màng Sinh Học
        //   [5] MANAS  (Ý Căn)          — ★ NỬA PHẢI của VAN SUNYATA_MANAS ★
        //            Van này nối Tâm Thất Phải (6 Drawers + N Pillars) với Tâm Thất Trái (10 Axes).
        //            Nửa Trái = axes[9] (Śūnyatā). Hai nửa ghép thành 1 tại Cổ Họng (shunyata_gate).
        zen::Array<Axis, zen::config::math::DRAWER_COUNT> indriya_drawers;

        // ── [ĐÁY TOÀN DIỆN] Chân Đế Bất Diệt FRACTAL THEO TẦNG─────────────────
        // Diệt trừ Hệ thập phân Mông Cổ tàn bạo. 4 Bytes này nay là Tứ Trụ Đại Nguyện:
        // [0] A24: Zero-OS Autonomy (Chân Thể Tự Quản)
        // [1] A25: Internal Fractal Trauma (Nhục Thể Tự Cắt Thịt)
        // [2] A26: Dimensional Collapse (Hư Vô Thống Nhất)
        // [3] A27: Empathy Echo (Sự Rung Động Đồng Cảm)
        zen::Array<Byte, zen::config::math::INVARIANT_PILLARS> invariant_pillars;
    };

    #pragma pack(pop)

    static_assert(sizeof(SoulboundDNA) == zen::config::EEPROM_KARMA_SIZE,
                  "INV-CORE-023: Soulbound DNA Layout violated 32-Byte requirement");

} // namespace zen::genome

